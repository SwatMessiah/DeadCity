# Dead City

**A post-apocalyptic city mod for GTA VI** — empty streets, driverless cars left with their doors
hanging open, abandoned traffic frozen mid-rush, driverless police roadblocks, and a wandering zombie
horde that hears your running, your engine and your gunshots. The cars and the dead belong to
*places*: drive away and come back, and the same city is still there.

> ### ⚠️ EXPERIMENTAL — CONTAINS BUGS
> An early mod on a young modding scene. It works — but **expect bugs**: crashes, missing models,
> odd spawns. Test it, report what breaks, enjoy the apocalypse.
>

> ### 💾 SAVES — READ THIS FIRST
> **DO NOT SAVE while the mod is enabled** — the empty streets gets baked into that save permanently.
>
> **Recommended after disabling, to continue playing normally:**
> **disable the mod → restart GTA VI → LOAD the save you made BEFORE enabling this mod**
> (not the autosave) — to be sure everything is back to normal.

---

## Install and enable — two builds, use ONE at a time

Both builds are **the same mod**. Both may sit in your mods folder (each starts paused), but enable
only one or the city runs twice (double spawns, two menus).

- **Kerosene addon — `DeadCity.asi`** (needs Kerosene 0.10+): copy next to `Kerosene.asi`, start the
  game, then **`F4` → Addons → Dead City → Enable Dead City**.
  
- **Standalone — `DeadCityStandalone.asi`** (needs ViceHook only): copy next to `ViceHook.dll`,
  start the game, then **`F5` → Enable Dead City**. Menu keys: `Up`/`Down` move, `Left`/`Right`
  change, `Enter` acts, `Esc` closes. The game is *not* paused while the menu is open.

**Enable Dead City always starts OFF at every game launch** (its state is deliberately not saved) —
flip it on every session. Your other settings persist (`mods\Kerosene\addons\local.deadcity\` or
`DeadCity.ini` beside the standalone `.asi`). **Reset Dead City Settings** factory-resets Dead City
only; **Clear My Spawns** removes everything the mod made (a spawn still in flight lands first, and
the game's own adopted parked cars are handed back to the game — door shut, body repaired, left
where they are).

## What it does

- Abandoned Traffic
- Parked Cars
- Police Roadblocks
- Zombie Hordes
- Noise Waves
- Optional Mood


## Building from source

**Needs:** Windows + Visual Studio 2022 Build Tools with *Desktop development with C++*. Nothing
else — the ViceHook SDK is vendored in `sdk/vicehook`.

```
DeadCity\build.bat               ->  DeadCity.asi            (the Kerosene addon)
DeadCity\build_standalone.bat    ->  DeadCityStandalone.asi  (the same mod, no Kerosene, F5 menu)
```

Both compile the very same `src/deadcity.cpp` (C++17, `/O2`, static CRT; the standalone adds
`/DDC_STANDALONE`). The scripts find the compiler via `vswhere`.

## Credits and license

Stands on other projects' shoulders — **Kerosene** (ACDevkit; addon API by NaVAWU), **ViceHook**
(trustno1-coder), **leonida-undead** (ssyst3mfr) and the GTA VI NativeDB / ScriptHook VI data. The
full list and the license of every part: [CREDITS.md](CREDITS.md). Released under the **MIT
License** — see [LICENSE.md](LICENSE.md). Not affiliated with Rockstar Games or Take-Two Interactive.