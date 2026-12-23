# Making a skin pack for Skin Loader

A pack is a folder of textures and one small text file. You don't need the Creation Kit, SF1Edit, a plugin or an archive.

This guide is for Skin Loader 0.3.1.

## Quick start

This makes a skin for the Maelstrom's rear receiver from a single texture.

1. Make these two folders. Use your own pack name in place of `MyPack`.

```
SFSE\Plugins\SkinLoaderSkins\MyPack\
textures\SkinLoader\MyPack\Crimson\
```

2. In the first folder, make a text file called `Skins.txt` with this line:

```
Maelstrom | My Crimson | textures/SkinLoader/MyPack/Crimson
```

3. In the second folder, save your texture as `maelstrom_receiverrear_color.dds`.
4. Install the pack, start the game, and open a Maelstrom's skins at the weapon workbench. **My Crimson** is in the list.

## Skins.txt

One line per skin, with three parts separated by `|`:

```
# gun | name shown at the workbench | folder with the textures
Maelstrom | My Crimson | textures/SkinLoader/MyPack/Crimson
Eon | My Crimson | textures/SkinLoader/MyPack/CrimsonEon
```

- **Gun:** a name from the gun list at the end of this guide.
- **Name:** anything you like. Two guns can use the same name.
- **Folder:** has to start with `textures/`.
- Lines that start with `#` are ignored.

A pack can have as many skins as you want, for as many guns as you want. Each gun has room for 20 skins across all installed packs.

## Naming your textures

Each gun has a file in `SFSE\Plugins\SkinLoader\Guns` that lists its parts:

```
Maelstrom_Body:0 | maelstrom_receiverrear
Maelstrom_MagLarge:1 | maelstrom_maglarge
```

The left side is the part of the gun. The right side is the **texture set** it uses. Add one of these endings to the texture set to get the file name:

| Ending | What it controls | How it reads |
|---|---|---|
| `_color.dds` | Color | Normal picture |
| `_rough.dds` | Shine | Black is polished, white is dull |
| `_metal.dds` | Metal or not | White is metal, black isn't |
| `_normal.dds` | Fine surface shape | Normal map |
| `_opacity.dds` | See-through or hidden | White shows, black hides. Used on decals |
| `_emissive.dds` | Glow | Not tested yet |

So the rear receiver's color is `maelstrom_receiverrear_color.dds`.

**You only need the files you want to change.** Any part or texture you leave out keeps its vanilla look. Several parts often share one texture set, so one file can cover a large area.

## Finding the game's textures

To start from the original textures, extract them from the game's `Textures` archives with Bethesda Archive Extractor or Archive2. They're under `textures\weapons\`, and the gun list says which folder to look in. The folder isn't always the gun's name: the Eon is in `stinger_pistol`.

**The names don't always match exactly.** Set names come from the game's materials, and the texture files are often spelled a little differently:

| Texture set | The game's file |
|---|---|
| `maelstrom_receiverrear` | `maelstrom_receiver_rear_color.dds` |
| `eon_cover` | `stinger_pistol_slide_color.dds` |
| `eon_decals` | `stinger_pistol_decals_color.dds` |

Save your version under the **texture set** name, not the game's file name.

## Saving as DDS

These formats have been tested in the game with this loader:

| Texture | Format |
|---|---|
| Color | BC1 (sRGB) |
| Rough, metal, opacity | BC4 |
| Normal | BC5 (signed) |

Turn on mipmaps. Use sizes like 512, 1024 or 2048. Small, flat textures can be small files.

## Tips

- **Left and right can be mirrored.** On the Maelstrom's receiver and the Eon's slide, both sides use the same bit of texture, flipped. Lettering painted there reads backwards on one side.
- **Put lettering on the decals instead.** Decals are the little stickers with the gun's name and warnings, and they read correctly on both sides. Change the `_decals` set: draw your text in white on black in `_opacity`, inside the same area as the original marking, and set its color in `_color`.
- **Flatten the old lettering.** Original markings can be embossed in the decal's `_normal` texture, and they show through your text. Add a flat normal map to the decal set to remove them.
- **Hide decals** with an all-black `_opacity` texture for the `_decals` set.
- **Not sure where something is on the texture?** Use the layout grid in this kit. Copy `layout_grid_color.dds` into your skin's folder, rename it to the set you're checking, such as `eon_cover_color.dds`, and look at the gun in the game. The numbered squares show which part of the texture goes where, and which way up.
- **Very dark colors lose their detail.** Charcoal shows edges and grip texture far better than pure black.

## Releasing your pack

- **Never rename a skin, its gun or your pack folder after release.** The loader remembers skins by those names. If one changes, it's treated as a different skin, and players' guns go back to vanilla until they pick it again. Changing the textures is always fine, and players' guns update by themselves.
- **Pick a pack folder name nobody else will use,** such as your author name plus the pack name.
- **Ship loose files.** The loader can't see textures inside a `.ba2` archive.
- **Use your own artwork,** or artwork you have permission to share.
- List Skin Loader as a requirement. For Shattered Space or Terran Armada guns, the player also needs that DLC and Skin Loader's file for it.

## If a skin doesn't show up

Look in `Documents\My Games\Starfield\SFSE\Logs\SkinLoader.log`. A working skin has a line like this:

```
Maelstrom slot 02: 'My Crimson' from MyPack (10 texture entries)
```

| The log says | What to do |
|---|---|
| `has no matching textures` | Check the folder in `Skins.txt` and the texture file names |
| `isn't a known gun or has no slot file loaded` | Check the gun's name, or install and enable the slot file for that DLC |
| `expected 3 fields separated by '\|'` | A line in `Skins.txt` is missing a part |
| `the folder has to start with textures/` | Fix the third part of the line |
| `no Skins.txt, skipped` | `Skins.txt` is missing or in the wrong folder |
| `no room for` | That gun already has 20 skins installed |

If part of the gun stays vanilla, that part uses a texture set you haven't included.

## What players see if they remove your pack

Their guns go back to the vanilla look. The old skin stays in the workbench list as `Removed: My Crimson`, so the gun can still be changed.

To clear those entries:

1. Take the removed skin off every gun that has it, and save.
2. Close the game.
3. Open `Documents\My Games\Starfield\SFSE\SkinLoader_slots.txt` and delete that skin's line. Leave the other lines alone.

## Gun list

Folders are inside `textures\weapons\`. Many guns borrow a few parts from other guns, so a texture may be in another gun's folder.

Melee weapons aren't supported.

### Base game

| Name to use in Skins.txt | Look in these texture folders | Texture sets |
|---|---|---|
| AA99 | `ar99` | 16 |
| ArcWelder | `arcwelder` | 5 |
| AutoRivet | `autorivet` | 9 |
| Beowulf | `beowulf` | 21 |
| BigBang | `bigbang` | 12 |
| Breach | `awp_master_shareable`, `breach` | 18 |
| Bridger | `bridger` | 14 |
| Coachman | `coachman` | 14 |
| Cutter | `lasercutter` | 4 |
| DrumBeat | `drumbeat` | 18 |
| Eon | `stinger_pistol` | 13 |
| Equinox | `equinox` | 14 |
| Grendel | `bullpup` | 22 |
| HardTarget | `hardtarget` | 23 |
| InflictorPistol | `inflictorpistol` | 14 |
| InflictorRifle | `inflictorrifle` | 14 |
| Kodama | `kodama` | 16 |
| Kraken | `kraken` | 17 |
| Lawgiver | `loredo/lawgiver` | 13 |
| M1919 | `m1919` | 7 |
| Maelstrom | `maelstrom` | 19 |
| MagPulse | `magpulse`, `magstorm` | 23 |
| MagShear | `magshear`, `magpulse` | 13 |
| MagShot | `magshot`, `magpulse` | 10 |
| MagSniper | `magsniper` | 18 |
| MagStorm | `magstorm` | 11 |
| Microgun | `microgun`, `awp_master_shareable` | 17 |
| Novablast | `novalight`, `novablast` | 17 |
| Novalight | `novalight` | 14 |
| Orion | `orionrifle` | 18 |
| Pacifier | `pacifiershotgun` | 15 |
| PumpShotgun | `pumpshotgun` | 11 |
| Rattler | `rattler` | 11 |
| Razorback | `razorback` | 17 |
| Regulator | `regulator` | 12 |
| RocketLauncher | `awp_master_shareable`, `rocketlauncher` | 17 |
| RussianAssaultRifle | `russianassaultrifle` | 13 |
| RussianHuntingRifle | `russianhuntingrifle` | 7 |
| Shotty | `shotty` | 16 |
| Sidestar | `sidestar` | 13 |
| Solstice | `solstice` | 12 |
| Tombstone | `tombstone` | 19 |
| UrbanEagle | `urbaneagle`, `awp_master_shareable` | 17 |
| XM2311 | `m1919` | 9 |

### Shattered Space

| Name to use in Skins.txt | Look in these texture folders | Texture sets |
|---|---|---|
| Longfang | `orionrifle` | 18 |
| Penumbra | `dlc001/particlerocketlauncher` | 7 |
| Quickstrike | `solstice` | 7 |
| Starlash | `dlc001/varuunequinox`, `equinox` | 14 |
| Starstorm | `dlc001/particlemachinegun` | 16 |

### Terran Armada

| Name to use in Skins.txt | Look in these texture folders | Texture sets |
|---|---|---|
| AntiquePistol | `sfbgs050/antiquepistol` | 3 |
| AntiqueRevolver | `sfbgs050/antiquerevolver` | 3 |
| AntiqueSMG | `sfbgs050/antiquesmg` | 4 |
| Breechblock | `sfbgs050/breechblock` | 10 |
| Cathode | `sfbgs02c/cathodelaserpistol` | 14 |
| Dogfight | `sfbgs050/dogfight` | 19 |
| MGP_BallisticRifle | `sfbgs050/mgp/mgp_ballisticrifle` | 23 |
| MGP_LaserRifle | `sfbgs050/mgp/mgp_laserrifle` | 21 |
| ResonatorSniperRifle | `sfbgs02e/alliedresonatorlasersniperrifle` | 20 |
