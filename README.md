# Dead City

**A post-apocalyptic city mod for GTA VI** — empty streets, driverless cars left with their doors
hanging open, abandoned traffic frozen mid-rush, driverless police roadblocks, and a wandering zombie
horde that hears your running, your engine and your gunshots. The cars and the dead belong to
*places*: drive away and come back, and the same city is still there.

> ### ⚠️ EXPERIMENTAL — CONTAINS BUGS
> An early mod on a young modding scene. It works — but **expect bugs**: crashes, missing models,
> odd spawns. Test it, report what breaks, enjoy the apocalypse.
>
> **Version 0.3.19** · GTA VI **Xbox build 1.0.2.1** · **offline story mode only** · tested on
> **Vodka (0.7.7 → 0.8.1)** and **Larp**. Prebuilt binaries: the **Releases** page of this repo.
> *(Numbering: the mod is pre-1.0. The version markers in the source comments and the older
> changelog entries keep the old `3.x` numbers of the same work — v3.8 = 0.3.8, v3.9 = 0.3.9.)*

> ### 💾 SAVES — READ THIS FIRST
> **DO NOT SAVE while the mod is enabled.** A save made inside the dead city keeps the dead city —
> the zombies, the abandoned cars, the empty streets — permanently baked into that save file.
>
> **Want to play normally again? Disable the mod, then restart the game and LOAD your last save**
> (the one you made *before* enabling). That is the instant and reliable way back to a normal city.
>
> - Save a slot **before** you enable, and never overwrite it while the mod is on.
> - After disabling, the mod hands the world back, but the game's own traffic and pedestrians reseed
>   on their own schedule — slow after a long session. **Loading your last save is instant.**

---

## Install and enable — two builds, use ONE at a time

Both builds are **the same mod**. Both may sit in your mods folder (each starts paused), but enable
only one or the city runs twice (double spawns, two menus).

- **Kerosene addon — `DeadCity.asi`** (needs Kerosene 0.10+): copy next to `Kerosene.asi`, start the
  game (or press **Insert** if it is running), then **`F4` → Addons → Dead City → Enable Dead City**.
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

Every feature has its own switch and every number its own setting — explained row by row in the
in-game menu. Key defaults: Parked Car Count 100 · Abandoned Traffic Count 150 · Zombie Count 150
(setting cap 200, but the game's per-script ped limit holds the horde near **96** — see Known bugs) ·
Car Radius 200 m · noise radii 500 / 180 / 100 m (shot+horn / engine / run) · waves of 8 every 20 s ·
the game's per-script **vehicle** limit (~98) likewise holds the total owned cars near **90** across all
kinds combined (0.3.17 — see Known bugs) ·
zombie mix 50 / 50 / 5 (male / female / fat — relative weights, normalised internally to 100%, so any
values you type work) · Zombie Regrowth on (0.3.16: a cleared area slowly gets new dead).
**After a mod update:** saved values override new defaults — press **Reset Dead City Settings** once
to pick the new ones up.

## Known bugs & limitations

- **Crashes and quirks happen.** Report them with your `ViceHook.log`.
- **The dead are capped by the game, not just by your Zombie Count.** GTA VI stops a single script at
  the peds it owns (~120 documented; the game's own refusal on this build lands at ~143-148). Dead City
  issues every create from one script thread, so it keeps its **total** owned peds — living + corpses +
  creates in flight — at or below **96** (0.3.15). A Zombie Count above that is a ceiling the game will
  not let one script reach, so the horde tops out around 96 and the status can read *96 of 150*. This
  is deliberate: pushing past it is what crashed the game (two identical crashes at 123 and 148 owned
  mission peds, both minutes into the enable fill) and what blacklisted all three zombie models when the
  refusals were misread as model failures. 96 is still far beyond what a zombie game needs (leonida-undead
  runs 16, Kerosene's Zombie Mode 40). **0.3.15 also fixed the count itself:** zombies the player drove
  away from were being *forgotten* without their ped deleted, so the mod's own owned-ped estimate ran
  ~40 low, the game hit its real cap anyway, and the refusal cascade drained the horde to **0** — the
  "no zombies when I drive away" bug. Culled and sleeping peds are now actually deleted (the memory
  respawns a fresh ped at the recorded spot), so the estimate and the game agree.
- **The cars are capped by the game too.** The same per-script ownership limit exists on the vehicle
  side (~98 documented; the owner's 0.3.16 log caught the refusal at "this script already owns 100
  vehicles"). Parked + traffic + roadblock cars + the adopted parked cars + recalls all compete for one
  script's allowance, so 0.3.17 keeps the **total** owned vehicles at or below **90** across all kinds
  combined — a status of *90 of 100* is the game's ceiling, not a bug. Past it the mod stops issuing
  car creates instead of burning 300-frame timeouts per refusal, and a refusal near the budget is no
  longer misread as a bad model (0.3.16 blacklisted a recalled car this way).
- **Cars no longer land inside each other.** A car that would overlap another vehicle at the moment it
  lands is dropped (and its memory kept for a later pass) instead of bursting the two apart through the
  physics solver — 0.3.17. The spawn-time spacing check only knew the mod's own cars; this last-moment
  check also sees the game's own parked cars and anything that moved onto a reserved spot while the
  create streamed.
- **Memories are session-only** — a game restart starts a fresh city.
- **The game's spawn system can still stall under heavy load.** 0.3.9 replaced the old one-at-a-time
  spawning with an async pipeline that fires many creates at once and reaps each one as it finishes,
  so fills are far faster and the `not done after 300 frames` timeouts are much rarer. When the game
  does refuse or time out, the mod now **watches the task to the end** and adopts or removes the
  entity itself — the low-detail "ghost" cars that used to appear and vanish on contact are gone. A
  model the game refuses three times **in a row while other spawns are landing** is blacklisted (a
  roadblock may end up car-only); refusals during pure congestion are not counted, and the blacklist
  self-heals so a model refused during a flood gets another chance.
  **0.3.10:** a create that stalls is watched but **no longer counts against the in-flight cap**, so a
  batch of stuck creates cannot starve the other spawn kinds (the old shared cap let a few stalled
  parked/zombie creates block abandoned traffic at "0 of N" for minutes).
  **0.3.11:** a stall can no longer kill the whole session. A stalled create used to be given up on only
  after **10 minutes** — longer than most sessions — so a batch of stuck creates pinned the pipeline's
  total cap and **every** spawn kind died while driving ("nothing spawns when i drive away"). Now the
  concurrency is halved (fewer stalls), a stalled create is given up on after **75 s** (the pipeline
  self-heals instead of jamming for the session), and once 8 tasks are stalled the mod **throttles issuance**
  into the drowning create system rather than forcing more creates into it. **0.3.13:** that throttle is a
  trickle, not a hard stop — a stall now slows spawns to a few at a time instead of silencing the whole
  pipeline for a minute, so the streets keep stocking while you drive.
- **Loading a save right after disabling is now safe** (0.3.10, hardened in 0.3.13). While a
  load/transition is in progress the mod calls **no game natives at all** and goes silent until the world
  settles. 0.3.13 closes the remaining race: a disabled-and-idle Dead City now calls **zero** natives
  (the restore window no longer re-fires the world-release burst every second), so loading a save with
  the mod switched off is inert — this is the fix for the *enable → disable → load* crash even with the
  mod disabled. **0.3.15 — the loading-screen *hang*** (stuck on the spinner, no crash): a load that
  lands while the mod still has creates in flight could catch the game's loader on half-built create
  tasks that never complete, so the world never settled. The 0.3.15 proactive throttle (above) keeps
  that pile of stalled creates small, and the mod issues nothing new during a load. If a load still
  hangs, report it with `ViceHook.log` — the remaining suspect is how ViceHook pins those create tasks
  across a world teardown, which is outside this mod. **0.3.17** adds a second transition signal: the
  player ped itself. A save/load tears the world down *before* the loading screen appears, so the
  loading-screen probe can miss that window; while the player ped is gone the mod now goes silent for
  the frame too (`Dead City: player ped gone` in the log). **0.3.18 — the empty world after a load:**
  a save load can leave the ambient-population state stuck (no traffic, no pedestrians). The mod now
  remembers every generator area it disabled while driving and re-enables all of them on disable, and
  once a load is observed and the world has settled for 3 s it re-asserts the release exactly once
  (`Dead City: load settled - world release re-asserted` in the log) — still a single post-settle call,
  never the per-second burst that raced teardowns.
- **Rare pop-in** when a distant memory re-enables in view (a deliberate trade-off).
- **The whistle needs a pad** (aim + Y/triangle); no keyboard fallback.
- **Overlaps Kerosene's own options** (density / weather): running both is harmless but redundant.
- **Untested** on runners and game builds other than Vodka and Larp.

## Troubleshooting

Open `ViceHook.log` (next to `ViceHook.dll`) first — it says what loaded and what failed.

| Symptom | What it means |
|---|---|
| No Dead City page, no `addon ` line in the log | The `.asi` is not next to `Kerosene.asi`, or the game was not restarted (or **Insert** not pressed). |
| `addon local.deadcity … rejected` / `Faulted` | The id is taken by another addon, or the mod crashed — Kerosene switches an addon off after 3 crashes in 30 s. Report the log. |
| `create: … still running after N s - watching it` | The async pipeline's own note: a create is taking a while and the mod is watching it to the end (then adopts or removes it). Normal under load; it should resolve within ~20 s. |
| `spawnVehicle / spawnPed … not done after 300 frames` | Only from the mod's fallback path (when the async pipeline is unavailable). Rare since 0.3.9. |
| Streets not empty | Check **Empty Streets** and **Sweep Random Events** are on. If the *parked* cars are the issue, that is **Keep Original Parked Cars** doing its job (on by default: only traffic goes) — switch it off to have the mod clear the parked fleet and spawn its own. |
| Cars in low detail that vanish when hit | A timed-out spawn orphan. 0.3.9 reaps every create itself (adopts or removes it), so these should be gone — if you still see one, report it with the log. |
| Stutter while driving | 0.3.8 removed the heavy per-frame work (the 120 ms ticks) and 0.3.9 keeps the tick light while spawning async. If your machine still struggles, lower the counts: the sweep and the spawn caps are the cost. |
| No zombies / no cars after driving away | **Fixed in 0.3.11, hardened in 0.3.13 and 0.3.15** — the create pipeline used to jam (stalled creates pinned the cap for the whole session) and every spawn kind died while driving; 0.3.13 turned the hard stop into a trickle so a stall only slows spawns. **0.3.15 fixed the "0 zombies" case:** peds the player drove away from were forgotten without being deleted, so the mod's owned-ped estimate ran ~40 low, the game hit its real cap, and the refusal cascade blacklisted all three zombie models — culled/sleeping peds are now actually deleted. The living count is always topped up on the ~100-150 m ring (0.3.13: zombies moved in from ~250 m so their models actually stream and are visible) and fresh spawns bias toward the way you are driving; drive a little and watch the **Status** rows. A "· N remembered" count is dead asleep in the world, waiting to return where it fell. |
| Abandoned traffic stuck at "0 of N" | The log's `traffic: … alive + … in flight of N (cap …)` line says why: if the cap is full the spawns are waiting on a drowned create system — 0.3.10 stopped stalled creates from blocking the others, 0.3.11 drains stalls after 75 s, and 0.3.13 throttles a drowning system to a trickle instead of stopping, so this self-heals now. If the cap has room, the blocker is placement or the model table. Report the log. |
| Zombies stop near 96 even with Zombie Count 150 | Not a bug — the game's per-script ped-ownership limit (0.3.14, margin raised in 0.3.15). One script cannot own more than ~120-148 peds, so the mod caps its total owned peds at 96 to stay clear of the crashes that limit caused. See Known bugs. |
| World empty after disabling | **Load your last save** — the instant and reliable way back (safe since 0.3.10, and since 0.3.13 the mod stays fully inert while disabled). Driving a little and waiting ~20 s also works but relies on the game's own reseeding, which is slower. **0.3.18:** the mod now re-enables *every* generator area it switched off while you drove (not just the one around the disable point) and re-asserts the release once after a save load settles — if the loaded save still looks empty, report the log. |
| Zombies driving / sitting in cars | **Fixed in 0.3.18** — a zombie the game's ambient AI seats in a car is ejected every half-second (`TASK_LEAVE_ANY_VEHICLE`). They attack your car from outside, never ride in one. If you still see one driving, report the log. |
| Crash on *enable → disable → load* | Fixed in 0.3.10 (the mod goes silent during any load/transition, `Dead City: load/transition detected` in the log) and hardened in 0.3.13 (a disabled-and-idle mod calls zero natives — the post-disable restore window no longer re-fires the world-release burst); **0.3.17** adds the player-ped signal — the mod also goes silent while the player
ped is gone, covering a teardown that starts before the loading screen. If it still crashes, report the log with the crash. |
| Cars spawn inside each other / glitch and burst apart | 0.3.17: a car that would land on another vehicle is dropped at the last moment (its memory kept for a later pass), so the physics solver no longer has two cars sharing a spot. If you still see it, report the log. |
| Stuck on the loading screen after enable/disable (no crash) | 0.3.15: the mod now throttles create issuance the moment even one create stalls, so the pile of half-built create tasks that could catch the loader is kept small, and it issues nothing during a load. Wait for the `load/transition detected` line, then the world should settle. If it still hangs, report `ViceHook.log` — the remaining suspect is ViceHook pinning create tasks across a world teardown. |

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