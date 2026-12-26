# Adding your armor to Paint Locker

This is for people who make spacesuit mods. It adds your suit, helmet and boost pack to Paint Locker, so that anyone's skin packs can include them.

It works the same way as adding a weapon. You add two files, a slot file (`.esm`) and a part list (`.txt`), and Paint Locker doesn't need an update. **The one difference that matters is step 2:** armor usually needs its part names tidied up first.

**The slot file is a light file, so it doesn't use up a normal load order place.** Please keep it light, and put all of your sets in one file. If you make both guns and armor, that's one light file for each.

There's no program to run. You can do all of it by hand with the tools you already use. If you'd rather hand it to someone else, or to an assistant, everything they need is in [Record reference](#record-reference).

**Only do this for your own armor, or with the author's permission.**

## What you need

- **SF1Edit**, a version that supports the current game
- **A NifSkope version with Starfield support**, to read and change part names
- **A hex editor that can find and replace text**, such as HxD
- From this kit: `Slots_1_armor.esm`, or `Slots_5_armors.esm` for up to five

## Step 1: Check that your armor can take skins

Open your mod in SF1Edit and find each piece under **Armor**. Every piece needs all three of these:

| It needs | Where to look | What it should be |
|---|---|---|
| Its own tag | Keywords | A keyword that only your set has, normally starting with `ma_`. General ones such as `ma_armor_Spacesuit` don't count, because every suit has them |
| A skin slot | Attach Parent Slots | `ap_AVM_Armor_Skin` [KYWD:00157D41] |
| The blank skin | The first Object Template | `mod_AVM_Armor_Skin_Null` [OMOD:00157D48] in its list of includes |

**One tag or several?** Both work:

- **One tag for the whole set** is the simplest. The suit, helmet and boost pack share one set of slots, and one name covers them all. Use this if you're not sure.
- **A tag for each piece** lets players mix skins. Each piece needs its own set of slots and its own part list. See step 6 for how to join them up.

If two different sets share a tag, they'll share their skins too.

## Step 2: Give every part its own name

A skin finds a part by its name, and it treats every part with that name the same. Armor built from pieces of other armor often ends up with the same name on different parts. For example, a helmet shell, its antenna and part of the boost pack can all be called `UCMarine_Helmet_M:3`.

When that happens, all of those parts get the same texture. On anything but a flat color, it looks wrong.

**Two cases are worse than ugly:**

- **A visor with the same name as the helmet shell** gets painted over, and the player can't see their character's face.
- **Bare skin with the same name as the suit** gets painted too. Watch for parts called `Naked_M:0` or `Naked_F:0`.

**What to do:**

1. Open every model your set uses in NifSkope: male, female and first person, for every piece. **Include the model the workbench shows for the helmet and the boost pack.** That's the World Model on the item itself, often a file ending in `_go.nif`, and its parts usually have different names.
2. Write down each `BSGeometry` block's **Name**, and the material on it.
3. If the same name has two different materials anywhere in the set, rename one. A name that says what it is works best, such as `NightSuit_HelmetAntenna:0`.
4. Test the armor again without any skins, to make sure it still looks and moves as it should.

The same name with the **same** material is fine. The male and female versions can share texture sets, too.

**If you can't change the models,** leave visors and bare skin out of your part list, and leave out any other part that shares a name with them. Those parts will simply keep their normal look.

## Step 3: Pick a code

Your code is **exactly 8 characters**, capital letters and numbers only, and different from everyone else's. Use part of your author name and part of your mod's name. If you've already added a weapon, you can use the same code. The armor file numbers its sets `A1`, `A2` and so on, so they don't clash.

An author called Jane with a mod called Night Suits could use `JANENSUI`. The first set's slots are then called `SKLD_JANENSUI_A1`.

**Never change the code after you release it.** Players' armor would lose its skins.

## Step 4: Make your slot file

1. Copy `Slots_1_armor.esm` and give it a name nobody else will use, such as `PaintLocker - Night Suits.esm`.
2. Open the copy in the hex editor. Replace the text `YOURCODE` with your code, everywhere in the file. That's 620 places in the one-set file and 3100 in the five-set file. The new code must be 8 characters, and the file size must not change.
3. Save it and put it in your `Data` folder.
4. Open your mod and the new file together in SF1Edit.
5. Right-click the new file, choose **Add Masters**, and tick your mod's plugin.
6. Open **Object Modification**. There are 20 for each set. On each one, set the target keyword (**MNAM**) to your tag from step 1. Set the first one, then select all 20 and drag the value across.
7. **If your armor uses material swaps,** do step 5 now.
8. Save. Leave everything else as it is, including the names, the conditions and the FormIDs.

**Then make it light. Do this last,** because SF1Edit can't save light files for Starfield:

1. Keep a copy of the full version somewhere safe. You'll need it if you ever have to change the file.
2. Open the slot file in the hex editor. Change the 10th byte from `00` to `01`, and save:

```
54 45 53 34 xx xx xx xx 01 00 00 00     before
54 45 53 34 xx xx xx xx 01 01 00 00     after
```

To check it in the game, open the console and type `help "SKLD_JANENSUI" 4 kywd`, with your own code. The FormIDs should start with `FE`. If you get nothing, the plugin isn't enabled.

**Going from full to light after release, or back again, breaks the skins on players' armor.** Decide before you release.

## Step 5: Take off recolors

Skip this if your armor doesn't use material swaps.

The game recolors some armor with a **material swap** on the item. The most common one is on gloves: suits that use the game's shared gloves often have a swap such as `LMS_Gloves_Dark`. **A swap wins over a skin,** so the skin has to take it off.

Look at each piece's Object Templates in SF1Edit for a property that sets a material swap. For each one you find, add this property to all 20 of your slot mods, above the one that's already there:

| Field | Value |
|---|---|
| Value type | FormID, Float |
| Function | REM |
| Property | Material swaps (`AMLS`) |
| Value 1 | The swap |
| Value 2 | 0 |

It only applies while a skin is on. Default Skin brings the swap back. If a piece doesn't have that swap, the property does nothing.

A swap only matters if it changes a material your armor really uses. If your gloves have their own material, a glove swap does nothing and you can ignore it.

## Step 6: Make your part list

Make a text file named after your set, such as `Night Suit.txt`. **The file's name is the name skin makers will type.** It goes in `Data\SFSE\Plugins\SkinLoader\Suits\`.

```
# Night Suit, from Night Suits by Jane
# part | texture set
@slots | SKLD_JANENSUI_A1
NightSuit_Helmet_M:0 | nightsuit_helmet
NightSuit_UpperBody_M:0 | nightsuit_upperbody
NightSuit_UpperBody_F:0 | nightsuit_upperbody
NightSuit_Gloves_M:0 | nightsuit_gloves
NightSuit_Helmet_GO:0 | nightsuit_helmet
```

- **The `@slots` line** is your code with `SKLD_` in front and the set's number after it.
- **The left side is a part name,** exactly as it is in NifSkope, with the number on the end. Include male, female and first person parts, and the parts of the helmet and boost pack's workbench models. If you leave those last ones out, the skin works when worn, but the workbench preview stays plain.
- **The right side is the texture set.** That's the start of the file name a skin maker will use: `nightsuit_helmet` means `nightsuit_helmet_color.dds` and so on. The material's name is a good choice. Use lower case and no spaces.
- **Leave out** visors, glass, glows, face lights and bare skin.
- **Parts from the game,** such as the cloth cap under the helmet, can be listed too. Paint Locker's own lists in the same folder already have their names and sets.

**If each piece has its own tag,** make one part list for each, and add an `@outfit` line with the same name to all of them:

```
@slots | SKLD_JANENSUI_A2
@outfit | Night Suit
```

Then skin makers can type `Night Suit` to cover the whole set, or a piece's own name to cover just that one.

## Step 7: Test it

1. **Make sure the plugins are enabled:** `SkinLoader.esm`, your mod and your slot file, with the slot file below your mod. Mod managers often leave a new plugin off.
2. Make a quick skin pack with flat colors, a different one for each texture set. The guide in Paint Locker's Modder Kit shows how.
3. At the **spacesuit workbench**, put the skin on each piece. Suits show there as a suitcase, so put the suit on to see it.
4. Check a **male and a female** character, and **first person** with a weapon out.
5. Look for:
   - parts that kept their old color: they're missing from your part list, or a swap is winning
   - parts with the wrong color: two parts share a name
   - a painted visor or painted skin: take that name out of the list
   - a plain helmet or boost pack in the workbench preview: the parts of its workbench model are missing from the list
6. Go back to **Default Skin** on every piece. Everything should look normal again.
7. Save, quit, load, and check that the skins are still on.

The log is `Documents\My Games\Starfield\SFSE\Logs\SkinLoader.log`:

| It says | What it means |
|---|---|
| `Night Suit slot 00: 'Your Skin' from YourPack` | It works |
| `Night Suit: no slots loaded for it` | **Check this one first.** The slot file's plugin isn't enabled. If it is, the `@slots` line doesn't match the code in it |
| `isn't a known gun or suit` | The name in `Skins.txt` doesn't match your part list's file name |
| `found under another name` | Not every `YOURCODE` was replaced |
| `has no matching textures` | The texture names don't match your sets |

## Releasing it

- **Make it an optional file,** and list Paint Locker 0.4.0 or newer as a requirement of that file.
- **These can never change after release:** your code, the set's number, the part list's file name, the slot file's name, its FormIDs, and whether it's light or full. You can add parts, but changing a texture set's name breaks skins already made for it.
- **Tell skin makers** the set's name, your texture sets, and whether they may use your textures as a starting point.

## Record reference

For anyone building the slot file themselves, or using an assistant. It's the same as the weapon version in `ADD_YOUR_WEAPON.md`, with the same numbers, names and checks, apart from these:

| | Weapon | Armor |
|---|---|---|
| Slot names | `SKLD_CODE_01_00` | `SKLD_CODE_A1_00` |
| OMOD form type | `TESObjectWEAP_InstanceData` | `TESObjectARMOR_InstanceData` |
| OMOD attach point | 001F076C | 00157D41 |
| OMOD keyword property | `WKEY` | `AKEY` |
| Material swap property | see that guide | `AMLS`, function 1 (REM), type 4, listed before `AKEY` |
| COBJ workbench, BNAM | 002CE1C0 | 000657FF |
| COBJ filter, FNAM | 0007C502 | 002CA0A8 |
| COBJ NNAM | 01 00 | 00 00 |
| Part list folder | `Guns` | `Suits` |

**The numbers.** For set `g` (1 to 5) and slot `s` (0 to 19), the slot's first FormID is `0x800 + (g - 1) * 0x140 + s * 0x10`. The records at +0 to +10 are the same as in the weapon table.

**To check a finished file:** 220 records for each set, no `YOURCODE` left anywhere, every OMOD's MNAM is your tag and its `AKEY` is its own slot's keyword, every COBJ creates its own slot's OMOD and checks its own slot's GLOB, and the header flags are 0x101.

**To check a finished part list:** collect every shape name and material from every model of every item with your tag, including each item's own World Model (MOD2 and MOD4 on the ARMO). No name should have two materials, unless one of them is meant to be left alone and the name isn't in the list.

## Tested with

Paint Locker 0.4.0 on Starfield 1.16.244, on one set (suit, helmet and boost pack) from another author's armor mod, with a light slot file. The skin showed when worn and in the workbench preview, stayed on after saving, quitting and loading, and came off again. That mod wasn't changed. It was tested on a male character. Paint Locker's own suits work the same way and were tested on both.

The five-set file and step 5 (recolors) haven't been tried on another author's armor yet.
