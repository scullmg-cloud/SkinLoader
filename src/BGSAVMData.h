#pragma once

// The game's AVMD ("AVMS Data") record as it sits in memory.
// CommonLibSF has no class for it yet, so this follows SFSE's own
// definition in sfse/GameForms.h (class BGSAVMData, size 0x80).
// SFSE's offset comments there are 8 bytes low because its TESForm is
// 0x38; the offsets below are the real ones once the 0x38 base is counted.

namespace FTL
{
	struct AVMEntry
	{
		RE::BSFixedString name;         // 00  option name (LNAM)
		RE::BSFixedString texturePath;  // 08  texture or group reference (VNAM)
		std::uint8_t      color[4];     // 10  NNAM, unused for texture groups
		std::uint32_t     intensity;    // 14  64 in vanilla entries
	};
	static_assert(sizeof(AVMEntry) == 0x18);

	class BGSAVMData : public RE::TESForm
	{
	public:
		// Same numbering as the record's MNAM field in SF1Edit and
		// CommonLibSF's AVMData::Type (SFSE's header starts at 0, which the
		// first in-game test showed is wrong).
		enum class GroupType : std::uint64_t
		{
			kNone = 0,
			kSimple = 1,
			kComplex = 2,
			kModulation = 3
		};

		RE::BSFixedString editorName;     // 38
		BGSAVMData*       unk40;          // 40
		GroupType         type;           // 48
		RE::BSFixedString name;           // 50
		RE::BSFixedString name2;          // 58
		AVMEntry*         entriesBegin;   // 60
		AVMEntry*         entriesEnd;     // 68
		AVMEntry*         entriesCapEnd;  // 70
		std::uint64_t     unk78;          // 78
	};
	static_assert(sizeof(BGSAVMData) == 0x80);
	static_assert(offsetof(BGSAVMData, editorName) == 0x38);
	static_assert(offsetof(BGSAVMData, entriesBegin) == 0x60);
}
