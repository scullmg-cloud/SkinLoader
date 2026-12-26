# Making a skin pack for Paint Locker

A pack is a folder of textures and one small text file. You don't need the Creation Kit, SF1Edit, a plugin or an archive.

This guide is for Paint Locker 0.4.0, which covers weapons, spacesuits, helmets and packs. The files and folders are still named `SkinLoader`.

A **skin pack** is what you're making. The thing on a suit's back is always called a **boost pack** here, so the two don't get mixed up.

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

Suits work the same way. Skip to [Spacesuits, helmets and boost packs](#spacesuits-helmets-and-boost-packs) for what's different.

## Skins.txt

One line per skin, with three parts separated by `|`:

```
# gun or suit | name shown at the workbench | folder with the textures
Maelstrom | My Crimson | textures/SkinLoader/MyPack/Crimson
Eon | My Crimson | textures/SkinLoader/MyPack/CrimsonEon
Navigator | My Crimson | textures/SkinLoader/MyPack/CrimsonNavigator
```

- **Gun or suit:** a name from the lists at the end of this guide.
- **Name:** anything you like. Two guns or suits can use the same name.
- **Folder:** has to start with `textures/`.
- Lines that start with `#` are ignored.

A pack can have as many skins as you want, for as many guns and suits as you want. Each gun, suit, helmet and boost pack has room for 20 skins across all installed skin packs.

## Naming your textures

Each gun has a file in `SFSE\Plugins\SkinLoader\Guns` that lists its parts. Suits, helmets and boost packs have theirs in `SFSE\Plugins\SkinLoader\Suits`.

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
| `_emissive.dds` | Glow | Supported, but not tested yet |

So the rear receiver's color is `maelstrom_receiverrear_color.dds`.

**You only need the files you want to change.** Any part or texture you leave out keeps its vanilla look. Several parts often share one texture set, so one file can cover a large area.

## Finding the game's textures

To start from the original textures, extract them from the game's `Textures` archives with Bethesda Archive Extractor or Archive2. Guns are under `textures\weapons\` and suits are under `textures\clothes\`. The lists at the end say which folder to look in. The folder isn't always the gun's name: the Eon is in `stinger_pistol`.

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

## Spacesuits, helmets and boost packs

### One line for the whole outfit

Most suits are an **outfit**: a suit, a helmet and a boost pack that belong together. Use the outfit's name and one line covers all of it:

```
Navigator | My Crimson | textures/SkinLoader/MyPack/CrimsonNavigator
```

Put the textures for all the pieces in that one folder. The loader adds a skin to each piece it finds textures for, so if you only made the helmet, only the helmet gets one.

### One line for a single piece

Use the piece's own name, which is the outfit's name plus `Suit`, `Helmet` or `Pack`:

```
Navigator Helmet | My Crimson | textures/SkinLoader/MyPack/CrimsonNavigator
```

If a single piece and its outfit both have a skin with the same name, the single piece's line wins.

### Good to know

- **Skins go on at the spacesuit workbench.** Suit bodies show there as a suitcase, so put the suit on to see it. Helmets and boost packs show properly.
- **Women's and men's versions are both covered.** They use the same texture sets, so you only paint once. The shapes differ a little, so a color can land slightly differently. Check both if you can.
- **First person is covered too.** The arms you see there use the same sets.
- **Many suits share gloves.** `basegloves`, `basegloves2` and `baseglove3` are used by lots of suits. That's fine: your version only shows on the suit wearing your skin.
- **Include the gloves.** The game recolors its shared gloves to match some suits, and does the same to a few whole suits, such as the UC Security and Zealot versions. Your skin takes that recolor off, so any part you leave out shows the plain base texture instead. If gloves or trim look wrong next to your skin, add a texture for them.
- **One name can cover several suits.** `Deep Recon` is also the Peacemaker, and `Varuun` covers the Va'ruun and Zealot suits. The list says which.
- **Boost packs in the four Terran Armada sets** don't have a line of their own. Each set is one name for all its pieces.

### Lettering and emblems on suits

- **Look for the `_decals` set.** Suits keep their badges and lettering there, the same way guns do.
- **Shoulders often share one picture,** and it's flipped on one side. Use a design that's the same on both halves there. Numbers and letters belong in spots that have their own left and right copies.
- **Use thick strokes.** Suits are seen from further away than guns, and thin lettering breaks up or vanishes a few steps back.
- **Check it in the game, not just the inventory.** The inventory is brighter and closer than normal play.

### Painting a suit cleanly

Don't pick your color areas by how light or dark the original is. Shadows and dirt are painted into the game's textures, so they come out as blotches. Go by the shape of each part instead.

## Tips

- **Left and right can be mirrored.** On the Maelstrom's receiver and the Eon's slide, both sides use the same bit of texture, flipped. Lettering painted there reads backwards on one side.
- **Put lettering on the decals instead.** Decals are the little stickers with the gun's name and warnings, and they read correctly on both sides. Change the `_decals` set: draw your text in white on black in `_opacity`, inside the same area as the original marking, and set its color in `_color`.
- **Flatten the old lettering.** Original markings can be embossed in the decal's `_normal` texture, and they show through your text. Add a flat normal map to the decal set to remove them.
- **Hide decals** with an all-black `_opacity` texture for the `_decals` set.
- **Not sure where something is on the texture?** Use the layout grid in this kit. Copy `layout_grid_color.dds` into your skin's folder, rename it to the set you're checking, such as `eon_cover_color.dds`, and look at the gun in the game. The numbered squares show which part of the texture goes where, and which way up.
- **Very dark colors lose their detail.** Charcoal shows edges and grip texture far better than pure black.

## Releasing your pack

- **Never rename a skin, its gun or suit, or your pack folder after release.** The loader remembers skins by those names. If one changes, it's treated as a different skin, and players' guns and suits go back to vanilla until they pick it again. Changing the textures is always fine, and players' guns and suits update by themselves.
- **Pick a pack folder name nobody else will use,** such as your author name plus the pack name.
- **Ship loose files.** The loader can't see textures inside a `.ba2` archive.
- **Use your own artwork,** or artwork you have permission to share.
- List Paint Locker as a requirement. If your pack has suits, say it needs version 0.4.0 or newer.
- For Shattered Space or Terran Armada guns and suits, the player also needs that DLC and Paint Locker's file for it. The Zealot and Va'ruun Mining suits need the Shattered Space file too, even though `Varuun` and `Deep Mining` are in the base game list.

## If a skin doesn't show up

Look in `Documents\My Games\Starfield\SFSE\Logs\SkinLoader.log`. A working skin has a line like this:

```
Maelstrom slot 02: 'My Crimson' from MyPack (10 texture entries)
```

| The log says | What to do |
|---|---|
| `has no matching textures` | Check the folder in `Skins.txt` and the texture file names |
| `isn't a known gun or suit, or has no slot file loaded, skipped` | Check the name against the lists below, or install and enable the slot file for that DLC |
| `expected 3 fields separated by '\|'` | A line in `Skins.txt` is missing a part |
| `the folder has to start with textures/` | Fix the third part of the line |
| `no Skins.txt, skipped` | `Skins.txt` is missing or in the wrong folder |
| `no room for` | That gun, suit, helmet or boost pack already has 20 skins installed |

If part of a gun or suit stays vanilla, that part uses a texture set you haven't included.

**If the player uses a mod that replaces a suit's model,** your skin may still work when it's worn, but the workbench preview can show the default look.

## What players see if they remove your pack

Their guns and suits go back to the vanilla look. The old skin stays in the workbench list as `Removed: My Crimson`, so the item can still be changed. If they install your pack again, anything still set to it gets the skin back.

To clear those entries:

1. Take the removed skin off everything that has it, and save.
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

## Suit list

Folders are inside `textures\clothes\`. Most suits also use gloves from `basegloves`, `basegloves2` or `basegloves3`, and many use the cloth cap in `spacesuit_ecliptic` under the helmet. The part files in `SFSE\Plugins\SkinLoader\Suits` have the exact set names.

To cover a single piece, add the piece to the outfit's name, such as `Constellation Helmet` or `Bounty Hunter Seek Pack`.

A few suits can't be supported without changing one of the game's own records, which this mod doesn't do. The Ryujin Stealth suit is one of them.

### Base game

| Name to use in Skins.txt | Pieces | Also covers | Main texture folder | Texture sets |
|---|---|---|---|---|
| Bounty Hunter | Suit, Helmet, Seek Pack, Stalk Pack, Track Pack |  | `spacesuit_bountyhunter_01` | 8 |
| Constellation | Suit, Helmet, Pack |  | `spacesuit_constellation` | 9 |
| Deep Mining | Suit, Helmet, Pack | Deepcore, Deimos and Va'ruun Mining | `spacesuit_miner` | 9 |
| Deep Recon | Suit, Helmet, Pack | Peacemaker | `spacesuit_recon_01` | 8 |
| Deepseeker | Suit, Helmet, Pack |  | `spacesuit_diver_01` | 6 |
| Ecliptic | Suit, Helmet, Pack |  | `spacesuit_ecliptic` | 7 |
| Explorer | Suit, Helmet, Pack | Old Earth | `spacesuit_explorer_01` | 8 |
| Ground Crew | Suit, Helmet, Pack |  | `spacesuit_groundcrew_01` | 6 |
| Mantis | Suit, Helmet, Pack |  | `spacesuit_mantis` | 6 |
| Mark I | Suit, Helmet, Pack |  | `spacesuit_constellation`, `suitzero/v3` | 9 |
| Mercenary | Suit, Helmet, Pack |  | `spacesuit_mercenary_01` | 9 |
| Mercury | Suit, Helmet, Pack |  | `spacesuit_mercury_01` | 8 |
| Navigator | Suit, Helmet, Pack |  | `spacesuit_navigator_01` | 9 |
| Pirate Assault | Suit, Helmet |  | `pirateset_spacesuit` | 13 |
| Pirate Charger | Suit, Helmet |  | `pirateset_spacesuit` | 15 |
| Pirate Corsair | Suit, Helmet |  | `pirateset_spacesuit` | 13 |
| Pirate Sniper | Suit, Helmet |  | `pirateset_spacesuit` | 13 |
| Ranger | Suit, Helmet, Pack |  | `spacesuit_ranger_01` | 8 |
| Shocktroop | Suit, Helmet, Pack | Cydonia | `spacesuit_assault_01` | 10 |
| Space Trucker | Suit, Helmet, Pack |  | `spacesuit_spacetrucker` | 7 |
| Star Roamer | Suit, Helmet, Pack | Experimental Nishina | `spacesuit_spacetrucker` | 7 |
| Starborn Astra | Suit |  | `spacesuit_starborn` | 5 |
| Starborn Avitus | Suit |  | `spacesuit_starborn` | 8 |
| Starborn Bellum | Suit |  | `spacesuit_starborn` | 8 |
| Starborn Gravitas | Suit |  | `spacesuit_starborn` | 8 |
| Starborn Locus | Suit |  | `spacesuit_starborn` | 8 |
| Starborn Materia | Suit |  | `spacesuit_starborn` | 6 |
| Starborn Solis | Suit |  | `spacesuit_starborn` | 8 |
| Starborn Tempus | Suit |  | `spacesuit_starborn` | 6 |
| Starborn Tenebris | Suit |  | `spacesuit_starborn` | 6 |
| Starborn Venator | Suit |  | `spacesuit_starborn` | 8 |
| Trackers Alliance | Suit, Helmet, Pack |  | `spacesuit_bountyhunter_02` | 8 |
| UC Ace | Suit, Helmet, Pack | SY-920 and SysDef pilots, UC Vanguard boost pack | `spacesuit_ucmarine`, `spacesuit_ucpilot_01` | 11 |
| UC AntiXeno | Suit, Helmet, Pack |  | `spacesuit_ucmarine` | 12 |
| UC Combat | Suit | UC Sec Combat, SysDef Combat | `spacesuit_ucmarine` | 7 |
| UC Marine | Suit, Helmet, Pack | UC Security, SysDef, Gran-Gran's | `spacesuit_ucmarine` | 9 |
| UC Startroop | Suit | UC Sec Recon, SysDef Recon | `spacesuit_ucmarine` | 7 |
| UC Urbanwar | Suit, Helmet, Pack |  | `spacesuit_ucmarine` | 12 |
| UC Vanguard | Suit, Helmet |  | `spacesuit_ucmarine`, `spacesuit_ucpilot_01` | 9 |
| UC Wardog | Suit, Helmet | UC Sec Starlaw, SysDef Assault | `spacesuit_ucmarine` | 11 |
| Varuun | Suit, Helmet, Pack | Va'ruun, Zealot and their Assault versions | `dlc001/spacesuit_varuun_02_dlc001`, `spacesuit_varuun_01` | 15 |

These boost packs aren't part of a set, so each one has its own name:

| Name to use in Skins.txt | Also covers | Main texture folder | Texture sets |
|---|---|---|---|
| High School Backpack |  | `spacesuit_groundcrew_01` | 1 |
| Pirate Raiding Pack |  | `pirateset_spacesuit/backpacks/pirateset_backpacks` | 1 |
| Pirate Survival Pack |  | `pirateset_spacesuit/backpacks/pirateset_backpacks_clothcovering` | 1 |
| SysDef Pack |  | `spacesuit_ucmarine` | 3 |
| UC Security Pack |  | `spacesuit_ucmarine` | 3 |

### Shattered Space

| Name to use in Skins.txt | Pieces | Also covers | Main texture folder | Texture sets |
|---|---|---|---|---|
| Fang | Suit, Helmet, Pack |  | `dlc001/spacesuit_varuun_02_dlc001` | 9 |

### Terran Armada

Each name covers the suit, helmet and boost pack.

| Name to use in Skins.txt | Also covers | Main texture folder | Texture sets |
|---|---|---|---|
| Armada | Armada Armored | `sfbgs050/armadapatch`, `sfbgs050/spacesuit_armada`, `sfbgs050/spacesuit_armada/armoredversion` | 10 |
| Hyper Padded |  | `sfbgs050/spacesuit_hyperpadded` | 7 |
| Power Assist Armor |  | `sfbgs029/spacesuit_powerassistarmor` | 6 |
| UC Tactical Agility |  | `sfbgs027/uc_tactical_agility_suit_sfbgs027` | 6 |
