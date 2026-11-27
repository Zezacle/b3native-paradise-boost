# Paradise Boost

**A Burnout 3: Takedown mod for [Burnout 3 Native](https://github.com/u0rhs/burnout3-native), by Zezacle**
[zezacle.github.io](https://zezacle.github.io/)

> This was vibe-coded with Claude. I understand if you just threw up a little.

Cars earn and use boost their own way. Every car can be given one of three boost types, **Stunt**, **Speed** or **Aggression**, each rewarding a different driving style, with its own boost bar look.

> ⚠️ **Paradise Boost is still in development.** All numbers below (multipliers, thresholds, penalties) are **not final** and will change as the types are balanced. Expect behaviour to shift between versions.

---

## Requirements

- [Burnout 3 Native](https://github.com/u0rhs/burnout3-native) **1.4.0** or later
- Your own copy of Burnout 3: Takedown (PS2). This mod contains no game files.

## Installing

1. Download the latest release zip from [Releases](../../releases).
2. In the Burnout 3 Native launcher, go to **Mods → Open mods folder**.
3. Unzip the download there, so you have a `paradise-boost` folder in the mods folder.
4. Back in the launcher, press **Look again**, turn the mod on, and approve it when asked.

---

## Where it applies

- **Player 1's car**, in World Tour and Single Events: Races, Eliminators, Road Rage and the other boost-using events.
- **Time Attack and Burning Laps** always use the game's normal boost, so lap times stay comparable.
- **Crash events are never changed.**
- The mod changes gameplay, so the port keeps your ghosts and best times from runs with it separately.

---

## Settings at a glance

Found in **PC SETTINGS › MODS › Paradise Boost**.

| Setting | Options | Default |
|---|---|---|
| Boost Types | Off, Default, Custom, All Stunt, All Speed, All Aggression | Default |
| Boost Bar Colors | Off, On | On |
| Toasts | Off, On | On |
| Debug Mode | Off, Log Only, Log + HUD | Off |

- **Boost Types:** which cars drive which type. **Default** uses the mod's own car list, **Custom** uses yours (see [Your own car list](#your-own-car-list)), and the **All** options give every car the same type. **Off** turns the mod off.
- **Boost Bar Colors:** *Recolors the Boost Bar to signify current car's Boost Type.*
- **Toasts:** *Displays Toasts for Boost Ready, Burnouts, Burnout Chains and Max Drift*, in the game's own toast style.
- **Debug Mode:** writes what the mod does to the game's log (**Log Only**), and also shows it on screen (**Log + HUD**).

The car select screen shows each car's boost type above its name: **STUNT** in green, **SPEED** in yellow, **AGGRESSION** in red.

---

## The boost types

### Stunt (green bar)

Rewards style: drifting and big air.

| | Stunt |
|---|---|
| Boost bar | Always 2 segments: never grows or shrinks |
| Drift boost | ×6 |
| Air boost | ×3 |
| Trading Paint, Rubbing, Slams | No boost |
| Takedown | Fills half the bar |
| Everything else (Oncoming, Near Miss, Prop Hits…) | Normal |
| Crash | Lose half the boost in your bar |

- The bar and its flames are green.
- **MAX DRIFT** toast when a single drift fills your bar.

### Speed (grey → normal bar)

All or nothing: boost only from a full bar, and keep it going with Burnouts.

| | Speed |
|---|---|
| Boost bar | Always 1 segment, lasting about 1.5× as long as a normal segment |
| Earning | Full rate (no penalty for the small bar) |
| Near Miss boost | ×1.5 |
| Your own slams | Half boost |
| Being slammed | No boost stolen |
| Crash | Lose 30 % of the boost in your bar |

**How Speed boosting works:**

- **You can only start boosting with a full bar.** Let go early, and the bar is locked until it's full again.
- **While boosting you earn nothing,** but everything you *would* have earned is counted.
  - Solo driving (Air, Drift, Oncoming, Near Miss, Crash Escape) counts ×1.5.
  - Your own slams count half.
- **Burnout:** from 10 % of the bar left down to empty, as soon as **150** has been counted, the bar refills to full and the boost keeps going. The count then starts again, so Burnouts can chain.
- The takedown camera doesn't count as letting go. Hold boost through it, or press it again just after, to carry on.
- **Toasts:** **BOOST READY** when the bar fills, **BURNOUT!** for a Burnout, then **BURNOUT X2**, **X3** and so on for each further Burnout in the same boost.
- **The bar is grey while charging,** with the outer flames hidden. Once full, it shows the game's normal colours, with the flames fading back in.

### Aggression (dark red bar)

Rewards contact with rivals.

| | Aggression |
|---|---|
| Slams, Trading Paint, Rubbing, Grinding | ×1.5 boost |
| Air, Drift, Near Miss, Oncoming | ×0.5 boost |
| Everything else | Normal |
| Boost bar and crashes | The game's normal rules |

- The bar and its flames are dark red.

---

## The default car list

With **Boost Types → Default**, the 50 cars in the five main classes are split like this:

| Class | Stunt | Speed | Aggression |
|---|---|---|---|
| Compact | 4 | 2 | 4 |
| Muscle | 4 | 2 | 4 |
| Coupe | 6 | 2 | 2 |
| Sports | 4 | 4 | 2 |
| Super | 2 | 6 | 2 |
| **Total** | **20** | **16** | **14** |

Special and Heavyweight cars have types too. Every car's type is listed in `boost-types-default.ini` in the mod's folder.

---

## Your own car list

1. In the mod's folder, copy `boost-types-default.ini` and rename the copy to `boost-types-custom.ini`.
2. Edit the copy, then set **Boost Types** to **Custom**.

Each line under `[cars]` gives one car a type:

```ini
Compact_Type_1=[Stunt]
Muscle_Type_1=[2]
Fire_Truck=[Normal]
```

- **The car:** its name as SELECT CAR shows it, with `_` for each space (capitals don't matter), or its file, such as `COMP/CAR1`. The file lists every car's name and file.
- **The type,** in square brackets:

  | Type | Number |
  |---|---|
  | Normal (the game's own boost) | 0 |
  | Stunt | 1 |
  | Aggression | 2 |
  | Speed | 3 |

- Cars you leave out keep the game's normal boost.
- Restart the game after editing. A line the mod can't use is reported in the game's log and skipped.
- Updates of the mod replace `boost-types-default.ini` but never ship a custom list, so yours is never overwritten.

---

## Also by Zezacle

- **[Relentless Road Rage](https://github.com/Zezacle/b3native-relentless-road-rage):** After scoring Gold in World Tour Road Rage events, earn extra time per Takedown or remove the clock entirely.
- **[Shutup Stryker](https://github.com/Zezacle/b3native-shutup-stryker):** CrashFM DJ Stryker stops interrupting the bops.
- **[Difficulty Tweaks](https://github.com/Zezacle/b3native-difficulty-tweaks):** Makes Burnout 3 harder: a Wreck Limit, visual or functional car damage, and wall grinding that drains your boost.

---

## Reporting problems and feedback

Paradise Boost is still being balanced, so feedback on how the types feel is very welcome. Open an [issue](../../issues) and, if you can, include the game's log from a run with **Debug Mode → Log Only** (`run-….log`, written by Burnout 3 Native for each session).
