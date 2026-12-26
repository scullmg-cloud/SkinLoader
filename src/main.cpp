// Paint Locker (the files are still named SkinLoader)
//
// At game load, reads each pack folder in Data\SFSE\Plugins\SkinLoaderSkins and
// adds its skins to the weapon and spacesuit workbenches, using the empty slots in
// SkinLoader.esm and the two DLC slot files.
//
// Each slot is a ready-made skin for one gun, or for one piece of a spacesuit,
// hidden by a recipe condition on a global. To show a skin, the plugin writes its name and textures into a slot and
// sets that global to 1. It only ever writes to the slot files' own records.

#include "BGSAVMData.h"
#include "Packs.h"

namespace
{
	// These must match the slot files.
	constexpr int              kSlotsPerGun = 20;
	constexpr std::uint32_t    kRecordsPerSlot = 16;  // FormIDs from one slot to the next
	constexpr std::uint32_t    kSwitch = 1;
	constexpr std::uint32_t    kObjectMod = 2;
	constexpr std::uint32_t    kFirstGroup = 5;  // one per entry in SL::kChannels, in the same order
	constexpr std::string_view kEmptyName = "Empty skin slot";

	constexpr std::uint32_t kIntensity = 64;

	// BGSMod::Attachment::Mod. CommonLibSF doesn't describe it yet; the name's
	// place was read from the game's memory with the Skin Probe test plugin.
	struct ObjectMod : public RE::TESForm
	{
		std::uintptr_t      fullNameVtbl;  // 38
		RE::BSFixedStringCS fullName;      // 40
	};
	static_assert(offsetof(ObjectMod, fullName) == 0x40);

	void Warn(const std::string& a_text) { REX::WARN("{}", a_text); }

	std::filesystem::path DataDir() { return std::filesystem::current_path() / "Data"; }

	RE::TESForm* Find(RE::TESFormID a_id, RE::FormType a_type)
	{
		auto* form = RE::TESForm::LookupByID(a_id);
		if (!form || form->GetFormType() != a_type) {
			REX::ERROR("{:08X} is missing or isn't the expected record type. Are the Skin Loader .esm files the right version?", a_id);
			return nullptr;
		}
		return form;
	}

	// A slot's texture list, checked so that a changed memory layout after a
	// game update stops the plugin instead of corrupting the game.
	FTL::BGSAVMData* FindGroup(RE::TESFormID a_id, const std::string& a_editorID)
	{
		auto* group = static_cast<FTL::BGSAVMData*>(Find(a_id, RE::FormType::kAVMD));
		if (!group) {
			return nullptr;
		}
		if (std::string_view(group->editorName) != a_editorID) {
			REX::ERROR("{}: found under another name. The plugin and the Skin Loader .esm files are probably from different versions; slot left empty.", a_editorID);
			return nullptr;
		}
		// Only the low half of the type field is the type.
		if (static_cast<std::uint32_t>(group->type) != 1 ||
			!group->entriesBegin || group->entriesEnd != group->entriesBegin + 1) {
			REX::ERROR("{}: doesn't look as expected in memory. The game's layout may have changed; slot left empty.", a_editorID);
			return nullptr;
		}
		return group;
	}

	bool FillSlot(const SL::Skin& a_skin, RE::TESFormID a_firstSlot, const SL::Entries& a_entries)
	{
		const auto base = a_firstSlot + static_cast<std::uint32_t>(a_skin.slot) * kRecordsPerSlot;
		const auto* keyword = Find(base, RE::FormType::kKYWD);
		auto*       toggle = static_cast<RE::TESGlobal*>(Find(base + kSwitch, RE::FormType::kGLOB));
		auto*       mod = static_cast<ObjectMod*>(Find(base + kObjectMod, RE::FormType::kOMOD));
		if (!keyword || !toggle || !mod) {
			return false;
		}
		const std::string link(std::string_view(static_cast<const RE::BGSKeyword*>(keyword)->formEditorID));
		if (std::string_view(mod->fullName) != kEmptyName || toggle->value != 0.0f) {
			REX::ERROR("{}: isn't empty, or the game's layout has changed; '{}' skipped", link, a_skin.name);
			return false;
		}

		// Check and prepare everything before the first write.
		std::array<FTL::BGSAVMData*, SL::kChannels.size()> groups{};
		std::array<FTL::AVMEntry*, SL::kChannels.size()>   lists{};
		for (std::size_t i = 0; i < groups.size(); ++i) {
			groups[i] = FindGroup(base + kFirstGroup + static_cast<std::uint32_t>(i), link + "_" + SL::kChannels[i]);
			if (!groups[i]) {
				return false;
			}
		}
		for (std::size_t i = 0; i < groups.size(); ++i) {
			const auto& entries = a_entries[i];
			if (entries.empty()) {
				continue;
			}
			const auto size = entries.size() * sizeof(FTL::AVMEntry);
			lists[i] = static_cast<FTL::AVMEntry*>(RE::malloc(size));
			if (!lists[i]) {
				REX::ERROR("Out of memory while filling {}", link);
				return false;
			}
			std::memset(lists[i], 0, size);
			for (std::size_t n = 0; n < entries.size(); ++n) {
				std::construct_at(std::addressof(lists[i][n].name), entries[n].part);
				std::construct_at(std::addressof(lists[i][n].texturePath), entries[n].texture);
				lists[i][n].intensity = kIntensity;
			}
		}

		for (std::size_t i = 0; i < groups.size(); ++i) {
			if (lists[i]) {
				// The one-entry list from the ESM is left alone rather than freed.
				groups[i]->entriesBegin = lists[i];
				groups[i]->entriesEnd = lists[i] + a_entries[i].size();
				groups[i]->entriesCapEnd = groups[i]->entriesEnd;
			}
		}
		mod->fullName = a_skin.name.c_str();
		toggle->value = 1.0f;
		return true;
	}

	// Shows a slot whose skin is gone, under a name that says so. The game locks a
	// gun's skin slot while the skin fitted to it has no working recipe, so without
	// this a gun wearing a removed skin could never be changed again.
	bool ShowRemoved(const SL::SlotFile::Row& a_row, RE::TESFormID a_firstSlot)
	{
		const auto base = a_firstSlot + static_cast<std::uint32_t>(a_row.slot) * kRecordsPerSlot;
		auto*      toggle = static_cast<RE::TESGlobal*>(Find(base + kSwitch, RE::FormType::kGLOB));
		auto*      mod = static_cast<ObjectMod*>(Find(base + kObjectMod, RE::FormType::kOMOD));
		if (!toggle || !mod) {
			return false;
		}
		if (std::string_view(mod->fullName) != kEmptyName || toggle->value != 0.0f) {
			REX::ERROR("{} slot {:02}: isn't empty, or the game's layout has changed; left alone", a_row.gun, a_row.slot);
			return false;
		}
		mod->fullName = ("Removed: " + a_row.name).c_str();
		toggle->value = 1.0f;
		return true;
	}

	struct Gun
	{
		RE::TESFormID         firstSlot;
		std::vector<SL::Part> parts;
	};

	using Outfits = std::map<std::string, std::vector<std::string>>;

	// Adds the guns or suit pieces that have slots, by lower-case name.
	void ReadGuns(const std::filesystem::path& a_folder, std::map<std::string, Gun>& a_guns, Outfits& a_outfits)
	{
		std::error_code ec;
		for (std::filesystem::directory_iterator it(a_folder, ec), end; !ec && it != end; it.increment(ec)) {
			if (!SL::SameText(it->path().extension().string(), ".txt")) {
				continue;
			}
			const auto name = SL::FileName(it->path().stem());
			auto       file = SL::ReadGunFile(it->path(), Warn);
			if (file.slots.empty() || file.parts.empty()) {
				REX::WARN("{}: its part list is from an older version or damaged, ignored", name);
				continue;
			}
			const auto  editorID = file.slots + "_00";
			const auto* keyword = RE::TESForm::LookupByEditorID(RE::BSFixedString(editorID.c_str()));
			if (!keyword) {
				REX::INFO("{}: no slots loaded for it (normal if its DLC slot file isn't installed)", name);
				continue;
			}
			a_guns.emplace(SL::Lower(name), Gun{ keyword->GetFormID(), std::move(file.parts) });
			if (!file.outfit.empty()) {
				a_outfits[SL::Lower(file.outfit)].push_back(name);
			}
		}
		for (auto& [outfit, pieces] : a_outfits) {
			std::sort(pieces.begin(), pieces.end());
		}
	}

	std::size_t CountEntries(const SL::Entries& a_entries)
	{
		std::size_t count = 0;
		for (const auto& list : a_entries) {
			count += list.size();
		}
		return count;
	}

	// Kept with the saves rather than in Data, so a mod manager can't remove it.
	std::filesystem::path SlotFilePath()
	{
		const auto logs = SFSE::log::log_directory();
		return logs ? logs->parent_path() / "SkinLoader_slots.txt" : std::filesystem::path{};
	}

	void OnDataLoaded()
	{
		const auto plugins = DataDir() / "SFSE" / "Plugins";
		auto       skins = SL::ReadPacks(plugins / "SkinLoaderSkins", Warn);
		if (skins.empty()) {
			// Carry on: guns and suits may still be wearing skins from packs that were removed.
			REX::INFO("No skins found in {}", (plugins / "SkinLoaderSkins").string());
		}

		std::map<std::string, Gun> guns;
		Outfits                    outfits;
		ReadGuns(plugins / "SkinLoader" / "Guns", guns, outfits);
		ReadGuns(plugins / "SkinLoader" / "Suits", guns, outfits);
		if (guns.empty()) {
			REX::ERROR("No guns or suits found. Check that SkinLoader.esm is enabled and the SkinLoader\\Guns and SkinLoader\\Suits folders are installed.");
			return;
		}
		skins = SL::ExpandOutfits(skins, outfits, [&](const SL::Skin& a_skin) {
			return CountEntries(SL::MatchTextures(guns.at(SL::Lower(a_skin.gun)).parts, a_skin.folder, DataDir())) > 0;
		}, Warn);
		std::erase_if(skins, [&](const SL::Skin& a_skin) {
			if (guns.contains(SL::Lower(a_skin.gun))) {
				return false;
			}
			REX::WARN("{}: '{}' is for '{}', which isn't a known gun or suit, or has no slot file loaded, skipped", a_skin.pack, a_skin.name, a_skin.gun);
			return true;
		});

		const auto   slotPath = SlotFilePath();
		SL::SlotFile slots;
		if (slotPath.empty() || !slots.Load(slotPath, kSlotsPerGun, Warn)) {
			REX::ERROR("Couldn't read the slot file, so no skins were added. Saved guns could otherwise end up with the wrong skin.");
			return;
		}
		slots.Assign(skins, kSlotsPerGun, Warn);
		if (slots.rows.empty()) {
			return;
		}
		if (!slots.Save(slotPath)) {
			REX::ERROR("Couldn't save {}, so no skins were added. Saved guns could otherwise end up with the wrong skin.", slotPath.string());
			return;
		}

		std::size_t                           added = 0;
		std::set<std::pair<std::string, int>> filled;
		for (const auto& skin : skins) {
			if (skin.slot < 0) {
				continue;
			}
			const auto& gun = guns.at(SL::Lower(skin.gun));
			const auto  entries = SL::MatchTextures(gun.parts, skin.folder, DataDir());
			const auto  count = CountEntries(entries);
			if (count == 0) {
				REX::WARN("{}: '{}' has no matching textures in {}, skipped", skin.pack, skin.name, skin.folder);
				continue;
			}
			if (FillSlot(skin, gun.firstSlot, entries)) {
				++added;
				filled.emplace(SL::Lower(skin.gun), skin.slot);
				REX::INFO("{} slot {:02}: '{}' from {} ({} texture entries)", skin.gun, skin.slot, skin.name, skin.pack, count);
			}
		}
		for (const auto& row : slots.rows) {
			const auto gun = guns.find(SL::Lower(row.gun));
			if (gun == guns.end() || filled.contains({ gun->first, row.slot })) {
				continue;
			}
			if (ShowRemoved(row, gun->second.firstSlot)) {
				REX::INFO("{} slot {:02}: '{}' from {} isn't installed any more, shown as removed", row.gun, row.slot, row.name, row.pack);
			}
		}
		REX::INFO("Added {} of {} skin(s)", added, skins.size());
	}

	void OnMessage(SFSE::MessagingInterface::Message* a_msg)
	{
		if (a_msg && a_msg->type == SFSE::MessagingInterface::kPostDataLoad) {
			OnDataLoaded();
		}
	}
}

SFSE_PLUGIN_LOAD(const SFSE::LoadInterface* a_sfse)
{
	SFSE::Init(a_sfse);

	const auto* messaging = SFSE::GetMessagingInterface();
	if (!messaging || !messaging->RegisterListener(OnMessage)) {
		REX::ERROR("Couldn't register for SFSE messages");
		return false;
	}

	REX::INFO("Paint Locker (SkinLoader) loaded");
	return true;
}
