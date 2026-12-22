# Dead City

**A post-apocalyptic city mod for GTA VI** — empty streets, driverless cars left with their doors
hanging open, abandoned traffic frozen mid-rush, driverless police roadblocks, and a wandering zombie
horde that hears your running, your engine and your gunshots.

![Dead City screenshot: a survivor faces a zombie horde on a foggy street](Docs/DeadCity_Screenshot.png)

> ### ⚠️ EXPERIMENTAL — CONTAINS BUGS
> An early mod on a young modding scene. It works — but **expect bugs**: crashes, missing models,
> odd spawns. Test it, report what breaks, enjoy the apocalypse.
>

> ### 💾 SAVES — READ THIS FIRST
> **DO NOT SAVE while the mod is enabled**
>
> **Recommended after disabling, to continue playing normally:**
> **disable the mod → restart GTA VI → LOAD the save you made BEFORE enabling this mod**
> (not the autosave) — to be sure everything is back to normal.
>
> **The game may crash after disabling the mod** — if you want to disable it, the best thing
> to do is **restart GTA VI** (then load your old save, above).

---

## Install and enable — two builds, use ONE at a time

Both builds are **the same mod**. Both may sit in your mods folder (each starts paused), but enable
only one or the city runs twice (double spawns, two menus).

- **Kerosene addon — `DeadCity.asi`** (needs Kerosene 0.10+): copy next to `Kerosene.asi`, start the
  game, then **`F4` → Addons → Dead City → Enable Dead City**.
  
- **Standalone — `DeadCityStandalone.asi`** (needs ViceHook only): copy next to `ViceHook.dll`,
  start the game, then **`F5` → Enable Dead City**. Menu keys: `Up`/`Down` move, `Left`/`Right`
  change, `Enter` acts, `Esc` closes. The game is *not* paused while the menu is open.
  **Rebind the menu key:** add `menukey=F3` (any name you like) under `[deadcity]` in the
  `DeadCity.ini` beside the `.asi` — `F1`–`F12`, `INSERT`/`DELETE`/`HOME`/`END`/`PAGEUP`/
  `PAGEDOWN`/`BACKSPACE`/`SPACE`/`TAB`/`ENTER`, or a raw key code (decimal or `0x` hex);
  unknown values fall back to `F5`.

**Enable Dead City always starts OFF at every game launch**

## What it does

- Abandoned Traffic
- Parked Cars
- Police Roadblocks
- Ammo & Weapons inside Police Cars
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