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

- **The world goes quiet.** No moving traffic, no pedestrians, no police response, no fires; the
  game's random street scenes (cop pull-over, biker gang, dog walker) are swept too. By default
  **only the traffic goes**: the game's own parked cars stay (and are adopted into the dead city —
  dressed, doors open, counted toward your Parked Car Count), which costs no spawns and no streaming.
  Switch **Keep Original Parked Cars** off and the mod zeroes the parked fleet and supplies its own.
- **Disabling hands the world back exactly; re-enabling starts genuinely fresh.** Switching the mod off
  returns the game to its original state — its own adopted parked cars go back to the game (door shut,
  body repaired, the mod's flags cleared, left where they stand) and everything the mod spawned or
  remembered is cleared. Switching it back on is a clean slate: nothing remembered, nothing spawned, and
  the enable fill repopulates the neighbourhood from scratch (0.3.12 — before this, a quick off → on could
  leave the last session's dead and cars in place). **0.3.18 also fixes the empty-world-after-load:**
  the mod now remembers every area where it switched the traffic generators off while you drove and
  re-enables all of them on disable, and after a save load it re-asserts the world release once the
  world has settled — so the loaded save's traffic and pedestrians are not left blocked.
- **Enable fills the block you are standing in — fast.** The mod asks the game for many cars, roadblocks
  and zombies **at once** (its own async spawn pipeline keeps up to a dozen creates in flight instead of
  building one every few seconds), so the neighbourhood is populated within seconds. Every spawn band
  works close at first (cars and traffic from 25 m out, roadblocks from 40 m, the dead across 30..250
  m); once the counts are met the no-pop-in bands come back (parked cars and roadblocks 180..230 m,
  traffic from 150 m out, zombies 100..150 m) so nothing appears in front of the camera while you drive.
  A car that would land on top of another one is dropped at the last moment instead (0.3.17).
- **The city stocks up ahead of you as you drive.** Once the enable fill is done, fresh spawns form on
  the far rings — and about six spawns in ten form in a cone **in the direction you are facing**, so the
  wrecks and the dead gather in your path instead of only behind you. **0.3.18: the faster you drive, the
  further ahead the ring's centre shifts** (up to ~110 m at highway speed), so the city actively stocks up
  in your runway while you cover ground. The rest stay uniform, and the
  enable fill itself is still all-around. If the game's create system ever stalls, the mod throttles issuance to a trickle
  and lets it catch up instead of forcing spawns into it. 0.3.13 turned the old hard stop into that
  trickle, so a stall slows the flow instead of silencing the pipeline for a minute (0.3.11: the hard
   stop is what used to jam the whole pipeline and leave the streets empty while driving). **0.3.15:**
   the throttle is *proactive* — the moment even one create stalls it drops to a trickle instead of
   waiting for eight, so the pile of half-built creates stays small (that pile is what made cars land
   late right in front of you, and what could hang a save-load; see Known bugs).
- **Cars left behind.** Driverless cars — some police or military — and abandoned traffic standing
  in real lanes, engines off, **about three cars in four with a door, bonnet or trunk hanging
  open**. Nothing is locked: ram one and it rolls, take the wheel of any of them. Driverless police
  **roadblocks**: a cop car angled across the road behind barriers, cones and barrels — never a cop.
  **0.3.19:** roadblock props are remembered with their **exact rotation**, so a barrier you knocked
  over comes back the way it fell when you drive back — and every prop now sits **flat on the road**
  instead of hovering a few centimetres above it.
- **The dead walk.** Zombies see by line of sight (walls and vehicles block it; moving slowly halves
  how far they notice you) and **hear**: running, your engine, gunshots and the horn draw them to
  the sound. Aim with your weapon and press **Y / triangle** to whistle them to where you stood.
  **Noise calls more dead, not just the ones already out:** a gunshot, a horn blast or engine noise
  while driving — or a zombie spotting you — spawns a **wave** of fresh zombies out of sight that run
  to the sound (one global cooldown keeps waves apart whatever the source, so driving cannot flood;
  0.3.16: waves are **silent** — the corner message was removed). A gunshot or the horn carries up to
  the **Noise Radius (default 500 m, 0.3.16)** — roughly the whole neighbourhood.
  Every corpse falls and stays where it fell. **They never drive (0.3.18):** a zombie that the game's
  ambient AI seats in a car is ejected every half-second — they attack your car from outside (that is
  how you get dragged out of it), never ride in one.
- **The city remembers.** Distant cars and zombies sleep as *memories* and return exactly where they
  stood when you come back; the living count is always topped up to your setting, with slots held
  back so the specific dead and cars you left behind return too. Fresh dead form on a ~100-150 m ring
  as you travel, so you have to move to find new ones. Memories are session-only.
- **Optional mood and profile.** Midnight and/or fog (both start off). The criminal profile
  (psychometer) is pinned where it stands while the mod is on.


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