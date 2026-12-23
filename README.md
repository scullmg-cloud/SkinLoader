# Paint Locker - Weapon Skin Loader

An SFSE plugin that adds weapon skins to Starfield's weapon workbench from drop-in packs. A pack is just textures and a small text file: no .esm, no .mat files and no archive.

It covers 58 guns from the base game, Shattered Space and Terran Armada, with room for 20 skins on each. It changes no existing record.

Paint Locker began as "Skin Loader", so the files, folders, guide and this repository still use that name. They are the same mod.

**Download:** [Nexus Mods](https://www.nexusmods.com/starfield/mods/19232) or [GitHub releases](https://github.com/scullmg-cloud/SkinLoader/releases/latest)

**Making a pack?** See [docs/PACK_LAYOUT.md](docs/PACK_LAYOUT.md).

## Requirements

- [Starfield Script Extender (SFSE)](https://www.nexusmods.com/starfield/mods/106)
- [Address Library for SFSE Plugins](https://www.nexusmods.com/starfield/mods/3256)

Tested on Starfield 1.16.244 with SFSE 0.2.21.

## How it works

1. `SkinLoader.esm` holds 20 empty skin slots for each gun. Each slot is a ready-made skin, hidden at the workbench by a condition on its recipe. The two DLC files do the same for their guns.
2. When the game finishes loading its data, the plugin reads `Skins.txt` from every pack in `Data\SFSE\Plugins\SkinLoaderSkins\`.
3. For each skin, it checks which textures the pack has, writes the skin's name and textures into a slot in memory, and turns the slot on.
4. It remembers which skin has which slot, so saved guns keep the right one.

The plugin only writes to its own slot records. It checks that each one looks the way it expects first, and logs an error instead if a game update has changed the layout.

## Files

| File | What it is |
|---|---|
| `SFSE\Plugins\SkinLoader.dll` | The plugin |
| `SkinLoader.esm` | Slots for 44 base game guns |
| `SkinLoader - Shattered Space.esm` | Optional: slots for 5 guns. Needs the DLC |
| `SkinLoader - Terran Armada.esm` | Optional: slots for 9 guns. Needs the DLC |
| `SFSE\Plugins\SkinLoader\Guns\*.txt` | For each gun, which texture set goes on which part |
| `textures\SkinLoader\unused.dds` | Placeholder used by empty slots |

The plugin, slot files and gun files have to come from the same version. Everything except the DLL is in `data\` in this repository.

## Building it

1. Install Visual Studio 2022 with the "Desktop development with C++" workload, and xmake 3.0 or newer.
2. Clone the CommonLibSF plugin template with its submodules:
   ```
   git clone --recurse-submodules https://github.com/libxse/commonlibsf-template SkinLoader
   ```
3. Copy this repository's `xmake.lua` and `src\` over the template's.
4. Run `xmake build -y` in that folder. The DLL is written under `build\windows\`.

## Slots and saves

The plugin records which skin has which slot in `Documents\My Games\Starfield\SFSE\SkinLoader_slots.txt`. Keep that file: if it's deleted, guns in old saves may show a different skin. A removed pack keeps its places until a gun runs out of free slots.

A gun wearing a skin that's no longer installed goes back to its vanilla look. The game would lock that gun's skin slot, so the loader keeps the old skin in the workbench list as `Removed: <name>`, which lets the gun be changed. To clear those entries once no gun is wearing the skin, close the game and delete that skin's line from the slot file.

## Record names

Slot records use short codes such as `SKLD_B11_00`, so they don't turn up in console searches for a gun's name. The letter is the slot file (B base game, S Shattered Space, T Terran Armada) and the first number is the gun. Each gun's code is on the `@slots` line of its file. Codes and FormIDs must never be reused or renumbered: S04 and T07 belonged to the two melee weapons and stay empty.

## Known limits

- **No melee weapons.** Most would need a vanilla record changed. Two have a skin slot already, the Va'ruun Schimaz and the Injection Knife, but in testing a skin made the Schimaz permanently invisible. Neither comes with the game's blank "no skin" mod, which all 58 guns have.
- **Loose textures only.** The plugin checks which textures a pack has, and it can't see inside archives.
- **20 skins per gun** across all installed packs.
- **A game update may change the record layout.** If it does, the plugin logs an error and adds nothing until it's updated.

## Log

`Documents\My Games\Starfield\SFSE\Logs\SkinLoader.log`

## Where the data comes from

The slot records follow the game's own `mod_AVM_Weapon_Skin_Null` and `co_mod_AVM_Weapon_Skin_Null` templates. The part lists come from the game's weapon models and its own weapon skins. No files or records from other mods are included.

Thanks to X2357, whose Weapon Skin Template and Guide (Nexus mod 15789) showed how texture-group weapon skins work.

## License

GPL-3.0-or-later, with the CommonLibSF Modding Exception and GPL-3.0 Linking Exception. See `LICENSE` and `EXCEPTIONS`.
