#pragma once

// Reading packs, gun part lists and the slot file. Nothing in here touches the
// game, so it can be tested on its own.

namespace SL
{
	using Log = std::function<void(const std::string&)>;

	// Same order as the texture groups in the slot files.
	inline constexpr std::array<const char*, 6> kChannels{ "Color", "Normal", "Metal", "Rough", "Opacity", "Emissive" };

	inline std::string Trim(std::string_view a_text)
	{
		const auto first = a_text.find_first_not_of(" \t\r\n");
		if (first == std::string_view::npos) {
			return {};
		}
		return std::string(a_text.substr(first, a_text.find_last_not_of(" \t\r\n") - first + 1));
	}

	inline std::string Lower(std::string_view a_text)
	{
		std::string out(a_text);
		for (auto& c : out) {
			if (c >= 'A' && c <= 'Z') {
				c = static_cast<char>(c - 'A' + 'a');
			}
		}
		return out;
	}

	inline bool SameText(std::string_view a_lhs, std::string_view a_rhs) { return Lower(a_lhs) == Lower(a_rhs); }

	// UTF-8 file name of a path
	inline std::string FileName(const std::filesystem::path& a_path)
	{
		const auto text = a_path.filename().u8string();
		return { reinterpret_cast<const char*>(text.data()), text.size() };
	}

	// Reads "a | b | c" lines. Blank lines and lines starting with # or ; are skipped.
	template <class Fn>
	bool ReadLines(const std::filesystem::path& a_path, std::size_t a_fields, const Log& a_warn, Fn&& a_onLine)
	{
		std::ifstream in(a_path);
		if (!in) {
			return false;
		}
		std::string line;
		int         number = 0;
		while (std::getline(in, line)) {
			++number;
			if (number == 1 && line.starts_with("\xEF\xBB\xBF")) {
				line.erase(0, 3);  // Notepad's UTF-8 marker
			}
			const auto text = Trim(line);
			if (text.empty() || text.front() == '#' || text.front() == ';') {
				continue;
			}
			std::vector<std::string> fields;
			std::size_t              start = 0;
			while (true) {
				const auto bar = text.find('|', start);
				if (bar == std::string::npos) {
					fields.push_back(Trim(std::string_view(text).substr(start)));
					break;
				}
				fields.push_back(Trim(std::string_view(text).substr(start, bar - start)));
				start = bar + 1;
			}
			if (fields.size() != a_fields || std::any_of(fields.begin(), fields.end(), [](const auto& f) { return f.empty(); })) {
				a_warn(std::format("{} line {}: expected {} fields separated by '|', skipped", FileName(a_path), number, a_fields));
				continue;
			}
			a_onLine(fields);
		}
		return true;
	}

	struct Skin
	{
		std::string pack;
		std::string gun;
		std::string name;
		std::string folder;  // relative to Data, forward slashes, no slash at the end
		int         slot = -1;
	};

	struct Part
	{
		std::string name;
		std::string textureSet;  // start of the file name: receiver for receiver_color.dds
	};

	struct Entry
	{
		std::string part;
		std::string texture;
	};

	using Entries = std::array<std::vector<Entry>, kChannels.size()>;

	// Empty, or holding only Vortex's __folder_managed_by_vortex marker
	inline bool IsEmptyFolder(const std::filesystem::path& a_path)
	{
		std::error_code ec;
		for (std::filesystem::directory_iterator it(a_path, ec), end; !ec && it != end; it.increment(ec)) {
			if (!FileName(it->path()).starts_with("__")) {
				return false;
			}
		}
		return !ec;
	}

	// Reads <a_root>\<pack>\Skins.txt for every pack, in name order.
	inline std::vector<Skin> ReadPacks(const std::filesystem::path& a_root, const Log& a_warn)
	{
		std::vector<Skin>                  skins;
		std::vector<std::filesystem::path> packs;
		std::error_code                    ec;
		for (std::filesystem::directory_iterator it(a_root, ec), end; !ec && it != end; it.increment(ec)) {
			std::error_code typeError;
			if (it->is_directory(typeError)) {
				packs.push_back(it->path());
			}
		}
		std::sort(packs.begin(), packs.end(), [](const auto& a, const auto& b) { return Lower(FileName(a)) < Lower(FileName(b)); });

		for (const auto& path : packs) {
			const auto pack = FileName(path);
			const Log  warn = [&](const std::string& a_text) { a_warn(pack + ": " + a_text); };
			const bool read = ReadLines(path / "Skins.txt", 3, warn, [&](const std::vector<std::string>& a_fields) {
				Skin skin{ pack, a_fields[0], a_fields[1], a_fields[2] };
				std::replace(skin.folder.begin(), skin.folder.end(), '\\', '/');
				while (skin.folder.ends_with('/')) {
					skin.folder.pop_back();
				}
				if (!Lower(skin.folder).starts_with("textures/") || skin.folder.find("..") != std::string::npos) {
					warn(std::format("'{}': the folder has to start with textures/, skipped", skin.name));
					return;
				}
				if (std::any_of(skins.begin(), skins.end(), [&](const Skin& s) {
						return s.pack == pack && SameText(s.gun, skin.gun) && SameText(s.name, skin.name);
					})) {
					warn(std::format("'{}' is listed twice for {}, second one skipped", skin.name, skin.gun));
					return;
				}
				skins.push_back(std::move(skin));
			});
			// Mod managers can leave empty folders behind; those aren't worth a warning.
			if (!read && !IsEmptyFolder(path)) {
				warn("no Skins.txt, skipped");
			}
		}
		return skins;
	}

	// One gun, or one piece of a spacesuit. Suits work just like guns from here on.
	struct GunFile
	{
		std::string       slots;   // start of the slot records' editor IDs, such as SKLD_B05
		std::string       outfit;  // for suits: the name that covers the suit, helmet and pack
		std::vector<Part> parts;
	};

	// "part | texture set" lines, plus one "@slots | code" line and, for suits,
	// an "@outfit | name" line
	inline GunFile ReadGunFile(const std::filesystem::path& a_file, const Log& a_warn)
	{
		GunFile gun;
		ReadLines(a_file, 2, a_warn, [&](const std::vector<std::string>& a_fields) {
			if (a_fields[0] == "@slots") {
				gun.slots = a_fields[1];
			} else if (a_fields[0] == "@outfit") {
				gun.outfit = a_fields[1];
			} else if (!a_fields[0].starts_with('@')) {
				gun.parts.push_back({ a_fields[0], a_fields[1] });
			}
		});
		return gun;
	}

	// Pairs each gun part with the pack's textures for it, one channel at a time.
	// A part can be listed with more than one texture set; the first one the
	// pack has a file for is used.
	inline Entries MatchTextures(const std::vector<Part>& a_parts, const std::string& a_folder, const std::filesystem::path& a_data)
	{
		Entries                     out;
		std::map<std::string, bool> exists;
		for (std::size_t channel = 0; channel < kChannels.size(); ++channel) {
			std::set<std::string> used;
			for (const auto& part : a_parts) {
				const auto texture = std::format("{}/{}_{}.dds", a_folder, part.textureSet, Lower(kChannels[channel]));
				auto       found = exists.find(texture);
				if (found == exists.end()) {
					std::error_code ec;
					const auto      path = a_data / std::filesystem::path(reinterpret_cast<const char8_t*>(texture.c_str()));
					found = exists.emplace(texture, std::filesystem::is_regular_file(path, ec)).first;
				}
				if (found->second && used.insert(Lower(part.name)).second) {
					out[channel].push_back({ part.name, texture });
				}
			}
		}
		return out;
	}

	// Turns a line for a whole outfit into one skin for each piece the pack has
	// textures for. A line for a single piece wins over the outfit's line when
	// both have the same skin name. Outfit names are lower case in a_outfits.
	inline std::vector<Skin> ExpandOutfits(const std::vector<Skin>& a_skins, const std::map<std::string, std::vector<std::string>>& a_outfits,
		const std::function<bool(const Skin&)>& a_hasTextures, const Log& a_warn)
	{
		std::vector<Skin> out;
		for (const auto& skin : a_skins) {
			const auto outfit = a_outfits.find(Lower(skin.gun));
			if (outfit == a_outfits.end()) {
				out.push_back(skin);
				continue;
			}
			bool any = false;
			for (const auto& piece : outfit->second) {
				if (std::any_of(a_skins.begin(), a_skins.end(), [&](const Skin& s) {
						return s.pack == skin.pack && SameText(s.gun, piece) && SameText(s.name, skin.name);
					})) {
					any = true;
					continue;
				}
				auto copy = skin;
				copy.gun = piece;
				if (a_hasTextures(copy)) {
					out.push_back(std::move(copy));
					any = true;
				}
			}
			if (!any) {
				a_warn(std::format("{}: '{}' has no matching textures for any piece of {} in {}, skipped", skin.pack, skin.name, skin.gun, skin.folder));
			}
		}
		return out;
	}

	// Remembers which skin has which slot, so saves keep showing the right one.
	class SlotFile
	{
	public:
		struct Row
		{
			std::string gun;
			int         slot;
			std::string pack;
			std::string name;
		};

		// False if the file exists but can't be read.
		bool Load(const std::filesystem::path& a_path, int a_slotsPerGun, const Log& a_warn)
		{
			std::error_code ec;
			if (!std::filesystem::exists(a_path, ec)) {
				return !ec;
			}
			return ReadLines(a_path, 4, a_warn, [&](const std::vector<std::string>& a_fields) {
				int slot = -1;
				try {
					slot = std::stoi(a_fields[1]);
				} catch (...) {
				}
				const bool taken = std::any_of(rows.begin(), rows.end(), [&](const Row& r) {
					return SameText(r.gun, a_fields[0]) &&
					       (r.slot == slot || (SameText(r.pack, a_fields[2]) && SameText(r.name, a_fields[3])));
				});
				if (slot < 0 || slot >= a_slotsPerGun || taken) {
					a_warn(std::format("slot file: bad line for '{}', ignored", a_fields[3]));
					return;
				}
				rows.push_back({ a_fields[0], slot, a_fields[2], a_fields[3] });
			});
		}

		// Gives every skin a slot. Known skins keep theirs. New ones get a slot
		// nobody has had, and only when a gun runs out does a skin that's no
		// longer installed lose its place.
		void Assign(std::vector<Skin>& a_skins, int a_slotsPerGun, const Log& a_warn)
		{
			for (auto& skin : a_skins) {
				const auto row = std::find_if(rows.begin(), rows.end(), [&](const Row& r) {
					return SameText(r.gun, skin.gun) && SameText(r.pack, skin.pack) && SameText(r.name, skin.name);
				});
				skin.slot = row != rows.end() ? row->slot : -1;
			}
			for (auto& skin : a_skins) {
				if (skin.slot >= 0) {
					continue;
				}
				for (int slot = 0; slot < a_slotsPerGun && skin.slot < 0; ++slot) {
					if (std::none_of(rows.begin(), rows.end(), [&](const Row& r) { return SameText(r.gun, skin.gun) && r.slot == slot; })) {
						skin.slot = slot;
					}
				}
				if (skin.slot < 0) {
					const auto old = std::find_if(rows.begin(), rows.end(), [&](const Row& r) {
						return SameText(r.gun, skin.gun) && std::none_of(a_skins.begin(), a_skins.end(), [&](const Skin& s) {
							return SameText(s.gun, r.gun) && s.slot == r.slot;
						});
					});
					if (old == rows.end()) {
						a_warn(std::format("{}: no room for '{}', all {} slots are in use", skin.gun, skin.name, a_slotsPerGun));
						continue;
					}
					a_warn(std::format("{}: '{}' takes over the slot of '{}', which isn't installed any more", skin.gun, skin.name, old->name));
					skin.slot = old->slot;
					rows.erase(old);
				}
				rows.push_back({ skin.gun, skin.slot, skin.pack, skin.name });
			}
		}

		// Writes a temporary file first, so a crash can't leave half a file.
		bool Save(const std::filesystem::path& a_path) const
		{
			std::error_code ec;
			std::filesystem::create_directories(a_path.parent_path(), ec);
			auto temp = a_path;
			temp += ".tmp";
			{
				std::ofstream out(temp, std::ios::trunc);
				out << "# Skin Loader: which skin has which slot. Saved games depend on this file, so don't delete it.\n"
					   "# gun or suit piece | slot | pack | skin\n";
				for (const auto& row : rows) {
					out << row.gun << " | " << row.slot << " | " << row.pack << " | " << row.name << '\n';
				}
				out.close();
				if (!out) {
					return false;
				}
			}
			std::filesystem::rename(temp, a_path, ec);
			return !ec;
		}

		std::vector<Row> rows;
	};
}
