# Paint Locker - Weapon and Suit Skin Loader

An SFSE plugin that adds skins for weapons, spacesuits, helmets and boost packs to Starfield's workbenches from drop-in packs. A pack is just textures and a small text file: no .esm, no .mat files and no archive.

It covers 58 guns and 46 spacesuit sets from the base game, Shattered Space and Terran Armada. Every gun, suit, helmet and boost pack has room for 20 skins. It changes no existing record.

Paint Locker began as "Skin Loader", so the files, folders, guide and this repository still use that name. They are the same mod.

**Download:** [Nexus Mods](https://www.nexusmods.com/starfield/mods/19232) or [GitHub releases](https://github.com/scullmg-cloud/SkinLoader/releases/latest)

**Making a pack?** See [docs/PACK_LAYOUT.md](docs/PACK_LAYOUT.md).

**Make weapon or armor mods?** You can add your own gear without changing Paint Locker. See [author-kit](author-kit): [weapons](author-kit/ADD_YOUR_WEAPON.md) and [armor](author-kit/ADD_YOUR_ARMOR.md).

## Requirements

- [Starfield Script Extender (SFSE)](https://www.nexusmods.com/starfield/mods/106)
- [Address Library for SFSE Plugins](https://www.nexusmods.com/starfield/mods/3256)

Tested on Starfield 1.16.244 with SFSE 0.2.21.

## How it works

1. `SkinLoader.esm` holds 20 empty skin slots for each gun, suit, helmet and boost pack. Each slot is a ready-made skin, hidden at the workbench by a condition on its recipe. The two DLC files do the same for theirs.
2. When the game finishes loading its data, the plugin reads `Skins.txt` from every pack in `Data\SFSE\Plugins\SkinLoaderSkins\`.
3. For each skin, it checks which textures the pack has, writes the skin's name and textures into a slot in memory, and turns the slot on.
4. It remembers which skin has which slot, so saved gear keeps the right one.

The plugin only writes to its own slot records. It checks that each one looks the way it expects first, and logs an error instead if a game update has changed the layout.

## Files

| File | What it is |
|---|---|
| `SFSE\Plugins\SkinLoader.dll` | The plugin |
| `SkinLoader.esm` | Slots for 44 guns and 100 suit pieces from the base game |
| `SkinLoader - Shattered Space.esm` | Optional: slots for 5 guns and the 3 Fang pieces. Needs the DLC, and loads after `SkinLoader.esm` |
| `SkinLoader - Terran Armada.esm` | Optional: slots for 9 guns and 4 spacesuit sets. Needs the DLC |
| `SFSE\Plugins\SkinLoader\Guns\*.txt` | For each gun, which texture set goes on which part |
| `SFSE\Plugins\SkinLoader\Suits\*.txt` | The same for each suit, helmet and boost pack |
| `textures\SkinLoader\unused.dds` | Placeholder used by empty slots |

The plugin, slot files and part files have to come from the same version. Everything except the DLL is in `data\` in this repository.

## Building it

1. Install Visual Studio 2022 with the "Desktop development with C++" workload, and xmake 3.0 or newer.
2. Clone the CommonLibSF plugin template with its submodules:
   ```
   git clone --recurse-submodules https://github.com/libxse/commonlibsf-template SkinLoader
   ```
3. Copy this repository's `xmake.lua` and `src\` over the template's.
4. Run `xmake build -y` in that folder. The DLL is written under `build\windows\`.

## Slots and saves

The plugin records which skin has which slot in `Documents\My Games\Starfield\SFSE\SkinLoader_slots.txt`. Keep that file: if it's deleted, items in old saves may show a different skin. A removed pack keeps its places until an item runs out of free slots.

An item wearing a skin that's no longer installed goes back to its vanilla look. The game would lock its skin slot, so the loader keeps the old skin in the workbench list as `Removed: <name>`, which lets the item be changed. To clear those entries once nothing is wearing the skin, close the game and delete that skin's line from the slot file.

## Record names

Slot records use short codes such as `SKLD_B11_00`, so they don't turn up in console searches for a gun's name. The letter is the slot file (B base game, S Shattered Space, T Terran Armada) and the first number is the gun. Each gun's code is on the `@slots` line of its file. Codes and FormIDs must never be reused or renumbered: S04 and T07 belonged to the two melee weapons and stay empty.

Suit slots work the same way, with codes such as `SKLD_BS014_00`: `BS`, `SS` or `TS`, then a three-digit number for the piece.

## Recolored suits

The game recolors its shared gloves to match many suits, and recolors some whole suits, by putting a material swap on the item. A swap wins over a skin, so each suit slot also takes that item's own swap off while its skin is on. The game's Varuun Orion skin does the same. Default Skin brings the swap back.

Some swaps only exist in Shattered Space, for suits whose slots are in `SkinLoader.esm`. The Shattered Space file extends those slots, which is why it lists `SkinLoader.esm` as a master. It changes no record of the game's.

## Known limits

- **A few suits can't be covered,** because their items have a skin slot but no keyword of their own to tell them apart. The Ryujin Stealth suit is one. Covering them would mean changing a game record. Guns and suits from other mods are only covered if someone adds them with the [author kit](author-kit).
- **Model replacers.** A skin may work on a replaced suit when worn, while the workbench preview keeps the default look.
- **No melee weapons.** Most would need a vanilla record changed. Two have a skin slot already, the Va'ruun Schimaz and the Injection Knife, but in testing a skin made the Schimaz permanently invisible. Neither comes with the game's blank "no skin" mod, which all 58 guns have.
- **Loose textures only.** The plugin checks which textures a pack has, and it can't see inside archives.
- **20 skins per item** across all installed packs.
- **A game update may change the record layout.** If it does, the plugin logs an error and adds nothing until it's updated.

## Log

`Documents\My Games\Starfield\SFSE\Logs\SkinLoader.log`

## Where the data comes from

The slot records follow the game's own `mod_AVM_Weapon_Skin_Null` and `mod_AVM_Armor_Skin_Null` templates and their recipes. The part lists come from the game's weapon and armor models and its own weapon skins. No files or records from other mods are included.

Thanks to X2357, whose Weapon Skin Template and Guide (Nexus mod 15789) showed how texture-group weapon skins work.

## License

GPL-3.0-or-later, with the CommonLibSF Modding Exception and GPL-3.0 Linking Exception. See `LICENSE` and `EXCEPTIONS`.
