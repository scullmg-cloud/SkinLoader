# Adding your weapon to Paint Locker

This is for people who make weapon mods. It adds your gun to Paint Locker, so that anyone's skin packs can include it.

You add two files to your mod. Your existing plugin, models and textures don't change, and Paint Locker doesn't need an update.

| File | What it does |
|---|---|
| A slot file (`.esm`) | Holds 20 empty skin slots for your gun |
| A part list (`.txt`) | Says which texture goes on which part of the gun |

**The slot file is a light file, so it doesn't use up a normal load order place.** Players can only have about 250 full plugins, and an add-on for one gun shouldn't cost them one of those. Please keep it light, and put all of your guns in one slot file instead of making one for each.

There's no program to run. You can do all of it by hand with the tools you already use. If you'd rather hand it to someone else, or to an assistant, everything they need is in [Record reference](#record-reference).

**Only do this for your own weapon, or with the author's permission.**

## What you need

- **SF1Edit**, a version that supports the current game
- **A NifSkope version with Starfield support**, to read part names
- **A hex editor that can find and replace text**, such as HxD. You also need it for the last step, which makes the file light
- From this kit: `Slots_1_gun.esm`, or `Slots_5_guns.esm` for up to five guns in one file

## Step 1: Check that your gun can take skins

Open your mod in SF1Edit and find your gun under **Weapon**. It needs all three of these. Guns copied from one of the game's own guns usually have the second and third already.

| It needs | Where to look | What it should be |
|---|---|---|
| Its own tag | Keywords | A keyword that only your gun has, normally starting with `ma_`. If it still uses another gun's tag, such as `ma_Maelstrom`, make a new keyword and use it on your gun and on all of its mods |
| A skin slot | Attach Parent Slots | `ap_AVM_Weapon_Skin` [KYWD:001F076C] |
| The blank skin | The first Object Template | `mod_AVM_Weapon_Skin_Null` [OMOD:00157D47] in its list of includes |

**Don't skip the blank skin.** It's what "Default Skin" at the workbench uses, and guns without it haven't been tested.

**Melee weapons aren't supported.** In testing, a skin made one permanently invisible.

## Step 2: Pick a code

Your code is **exactly 8 characters**, capital letters and numbers only. It has to be different from everyone else's, so use part of your author name and part of your mod's name. For example, an author called Jane with a mod called Night Rifles could use `JANENRIF`.

Your first gun's slots are then called `SKLD_JANENRIF_01`, and a second gun's are `SKLD_JANENRIF_02`.

**Never change the code after you release it.** Players' guns would lose their skins.

## Step 3: Make your slot file

1. Copy `Slots_1_gun.esm` and give it a name nobody else will use, such as `PaintLocker - Night Rifles.esm`.
2. Open the copy in the hex editor. Replace the text `YOURCODE` with your code, everywhere in the file. That's 620 places in the one-gun file and 3100 in the five-gun file.
   - The new code must be the same length, 8 characters. A longer or shorter one breaks the file.
   - Use **replace** in overwrite mode. The file size must not change.
3. Save it and put it in your `Data` folder.
4. Open your mod and the new file together in SF1Edit.
5. Right-click the new file, choose **Add Masters**, and tick your mod's plugin.
6. In the new file, open **Object Modification**. There are 20 for each gun, called `mod_SKLD_JANENRIF_01_00` to `mod_SKLD_JANENRIF_01_19`. On each one, set the target keyword (**MNAM**) to your gun's tag from step 1. It's empty to start with. To save time, set the first one, then select all 20 and drag the value across.
7. If you like, put your name in the file header's Author field.
8. Save. Leave everything else as it is, including the names, the conditions and the FormIDs.

**Don't set the light flag yet.** The blank files start out as full files on purpose, because SF1Edit can't save light files for Starfield. That's step 4.

**Using the five-gun file for fewer guns?** Delete all the records for the numbers you don't use. Don't use those FormIDs for anything else. If you make another gun later, its slots go there.

## Step 4: Make it light

Do this last, once everything in SF1Edit is finished.

1. **Keep a copy of the full version somewhere safe.** You'll need it if you ever have to change the file.
2. Open the slot file in the hex editor. The first line starts like this:

```
54 45 53 34 xx xx xx xx 01 00 00 00
```

3. Change the 10th byte from `00` to `01`, so that the end reads `01 01 00 00`:

```
54 45 53 34 xx xx xx xx 01 01 00 00
```

4. Save. That's the only byte to change, and the file size stays the same.

**To check it in the game,** open the console and type `help "SKLD_JANENRIF" 4 kywd`, with your own code. The FormIDs should start with `FE`. If you get nothing, the plugin isn't enabled.

**If you need to change something later,** go back to the full copy, change it in SF1Edit, save, and do this step again.

**Decide before you release.** Going from full to light later, or back again, breaks the skins on players' saved guns.

The Creation Kit can also turn a file into a light one, but that hasn't been tested here. It can renumber records, and the loader needs them spaced exactly as they are.

## Step 5: Make your part list

Make a text file named after your gun, such as `Night Rifle.txt`. **The file's name is the name skin makers will type**, so keep it clear and don't change it later. It goes in `Data\SFSE\Plugins\SkinLoader\Guns\`.

```
# Night Rifle, from Night Rifles by Jane
# gun part | texture set
@slots | SKLD_JANENRIF_01
NightRifle_Body:0 | nightrifle_receiver
NightRifle_Trigger:0 | nightrifle_receiver
NightRifle_Barrel:0 | nightrifle_barrel
```

- **The `@slots` line** is your code with `SKLD_` in front and the gun's number after it.
- **The left side is a part name.** Open each of your gun's models in NifSkope, including every barrel, grip, magazine, sight and muzzle. Each `BSGeometry` block's **Name** is a part. Copy it exactly, with the number on the end.
- **The right side is the texture set.** That's the start of the file name a skin maker will use: `nightrifle_receiver` means `nightrifle_receiver_color.dds` and so on. The name of the material on that part is a good choice. Use lower case and no spaces. Parts that share a texture should share a set.

**Leave these parts out:** glass, reticles, ammo counters, glows and other effects.

**If two shapes have the same part name,** they get the same texture. List the name once, with the set for the bigger one.

**If your gun borrows models from the game,** list those parts too. Paint Locker's own lists in the same folder already have the names and sets for the game's guns, so you can copy those lines.

## Step 6: Check for recolors

If your gun changes color with a **material swap** (a Layered Material Swap on the weapon or on one of its mods), the swap can win over a skin. That's how it works on the game's spacesuits. To fix it, add a property to each of your 20 slot mods that takes the swap off:

| Field | Value |
|---|---|
| Value type | FormID, Float |
| Function | REM |
| Property | The same material swap property your gun or mod uses to add it |
| Value | Your swap |

This fix has been tested on spacesuits, not on weapons yet. Bethesda's own Orion skin from Shattered Space does it the same way. If your gun doesn't use swaps, skip this step. Make this change in the full version of your slot file, before step 4.

## Step 7: Test it

1. **Make sure the plugins are enabled:** `SkinLoader.esm`, your mod and your slot file. Mod managers often leave a new plugin off. The slot file goes below your mod in the load order.
2. Make a quick skin pack. The guide in Paint Locker's Modder Kit shows how. One flat color texture is enough.
3. At the weapon workbench, look under **Skin**. Put the skin on, then go back to **Default Skin**. Your gun should look normal again.
4. Try every barrel, grip, magazine, sight and muzzle. Anything that keeps its old color is missing from your part list.
5. Save, quit, load, and check that the skin is still on.

The log is `Documents\My Games\Starfield\SFSE\Logs\SkinLoader.log`:

| It says | What it means |
|---|---|
| `Night Rifle slot 00: 'Your Skin' from YourPack` | It works |
| `Night Rifle: no slots loaded for it` | **Check this one first.** The slot file's plugin isn't enabled. If it is, the `@slots` line doesn't match the code in it |
| `Night Rifle: its part list is from an older version or damaged` | The `@slots` line or the parts are missing |
| `isn't a known gun or suit` | The name in `Skins.txt` doesn't match your part list's file name |
| `found under another name` | Not every `YOURCODE` was replaced |
| `has no matching textures` | The texture names don't match your sets |

If the skin shows up in the list but nothing changes, check the part names. If it isn't in the list and the log looks fine, check the target keyword from step 3.

**Look at glowing parts in the game, not just at the workbench.** In testing, glows looked white in the workbench preview and had their normal color everywhere else.

## Releasing it

- **Make it an optional file,** so people without Paint Locker don't need it. List Paint Locker as a requirement of that file.
- **These can never change after release:** your code, the gun's number, the part list's file name, the slot file's name, its FormIDs, and whether it's light or full. Saved guns depend on them. You can add parts and change texture sets, but changing a set's name breaks skins already made for it.
- **Tell skin makers** the gun's name, your texture sets, and whether they may use your textures as a starting point.
- **Skins your players already have won't be affected.** Your slots are your own, and each gun has its own 20.

## Record reference

For anyone building the slot file themselves, or using an assistant. The blank files are a finished example of all of this, and so are Paint Locker's own `.esm` files.

**The file.** A light master, called "small" in Starfield: header flags 0x00000101 (ESM 0x1 and Small 0x100). It's written and edited as a full master (0x00000001), and the 0x100 flag is added at the end. Masters: `Starfield.esm`, plus the plugin with the gun's tag. It adds records and overrides none.

**The numbers.** 20 slots per gun, and 16 FormIDs for each slot. For gun number `g` (1, 2, 3...) and slot `s` (0 to 19), the slot's first FormID is:

```
base = 0x800 + (g - 1) * 0x140 + s * 0x10
```

Everything has to stay between 0x800 and 0xFFF, which is room for six guns in one file. In the file, your own records use the number after your last master, the same as in a full file. So with `Starfield.esm` and one other master, they start with `02`. The game swaps in the light file's own place when it loads.

That's for a gun mod whose plugin is a full one. If yours is light or medium, FormIDs that point to it are written differently, starting with `FE` or `FD`. This hasn't been tested, so check your gun's tag carefully in the finished file.

The plugin finds slot 00 by its editor ID and works out the rest from that FormID, so the spacing has to be exact.

**The names.** `C` below is the slot's name: `SKLD_` + code + `_` + gun number (2 digits) + `_` + slot (2 digits), such as `SKLD_JANENRIF_01_00`. The `@slots` line is the same thing without the slot number.

| FormID | Record | Editor ID | Contents |
|---|---|---|---|
| base | KYWD | `C` | TNAM = 79. This is the slot's own keyword |
| base + 1 | GLOB | `C_Switch` | Constant flag set (0x40). Value 0. The plugin sets it to 1 to show the skin |
| base + 2 | OMOD | `mod_C` | Name must be exactly `Empty skin slot`. FLLD = 1. Form type `TESObjectWEAP_InstanceData`. Attach point `ap_AVM_Weapon_Skin` (001F076C). MNAM = the gun's tag. One property: type 4 (FormID, Float), function 2 (ADD), `WKEY`, value = this slot's KYWD |
| base + 3 | COBJ | `co_C` | Creates base + 2. Workbench BNAM = 002CE1C0. Filter FNAM = 0007C502. One condition: GetGlobalValue (function 74) of base + 1 equals 1. No ingredients. The remaining fields are as in the blank file |
| base + 4 | AVMD, complex group (MNAM = 2) | `ComplexGroup_C` | YNAM and TNAM = `C`. Six entries, LNAM = `C_Color`, `C_Normal`, `C_Metal`, `C_Rough`, `C_Opacity`, `C_Emissive`, in that order |
| base + 5 to base + 10 | AVMD, simple group (MNAM = 1) | `C_Color`, `C_Normal`, `C_Metal`, `C_Rough`, `C_Opacity`, `C_Emissive` | YNAM and TNAM = its own editor ID. One entry: LNAM = `SkinLoader_Unused:0`, VNAM = `textures/SkinLoader/unused.dds`. MODT = 0, 8, 0x20, 2, 4 and 0x80, in the same order |

base + 11 to base + 15 stay unused.

**What the plugin checks before it fills a slot.** The KYWD, GLOB and OMOD exist at those FormIDs, the OMOD is still named `Empty skin slot`, the GLOB is 0, and each simple group has the expected editor ID and exactly one entry. If anything is off, it writes the reason to the log and leaves the slot alone.

**The part list.** Plain text, one `part | texture set` per line. Lines starting with `#` are ignored. One `@slots | SKLD_CODE_NN` line. The gun's name is the file's name without `.txt`, and capitals don't matter. Part names are the `BSGeometry` names in the gun's NIF files.

**To check a finished slot file:**

1. There are 220 records for each gun: 20 KYWD, 20 GLOB, 20 OMOD, 20 COBJ and 140 AVMD.
2. `YOURCODE` doesn't appear anywhere.
3. Every OMOD's MNAM is the gun's tag, and its `WKEY` property is its own slot's keyword.
4. Every COBJ creates its own slot's OMOD, and its condition uses its own slot's GLOB.
5. The part list's `@slots` line matches the start of the slot names.
6. All of the file's own FormIDs are between 0x800 and 0xFFF, and the header flags are 0x101.

## Tested with

Paint Locker 0.4.0 on Starfield 1.16.244, on one gun from another author's weapon mod, with a light slot file. The skin showed in first and third person, stayed on after saving, quitting and loading, and came off again. That mod wasn't changed.
