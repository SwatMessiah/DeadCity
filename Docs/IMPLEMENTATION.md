# Dead City — detailed documentation

> **Internal doc:** the full feature table, the design rationale and the per-version history of the
> mod. The user-facing front page is [`../README.md`](../README.md).
>
> **Versioning (2026-12-20):** the mod is pre-1.0, so the current release is **`0.3.22`** (next `0.3.23`).
> The history below keeps the old `3.x` / `2.x` numbers for the same work — **v3.9 = 0.3.9**,
> v3.8 = 0.3.8, v3.7 = 0.3.7, v2.9 = 0.2.9 — and so do the `v3.x` markers in `src/deadcity.cpp`.
> The single source of the number is the constant `kDeadCityVersion`.

A [Kerosene](https://github.com/ACDevkit/Kerosene) addon for **GTA VI** (Xbox build 1.0.2.1, offline
story mode): empty the streets, park driverless cars — some of them police — leave abandoned
traffic standing on the streets like a city abandoned mid-rush (about three cars in four with a door,
bonnet or trunk hanging open), set up driverless police roadblocks — cop and military cars, concrete
and barrels, never a cop — loose a wandering zombie horde that hears your running and your gunshots,
call waves of the dead to them, keep the whole dead city in memory (the vehicles and the dead belong
to **places**: drive away and come back and the same cars and the same dead are there), pin your
criminal profile where it stands — and, if you want the mood, lock the world in fog and midnight.

It is a single standalone `.asi` that sits next to `Kerosene.asi` and adds one page under
**Addons > Dead City** in Kerosene's menu, ordered the way you use it: the **Enable Dead City**
master switch first, then every feature switch — all **on** by default, night, fog and Zombie
Regrowth excepted (the optional mood and the opt-in regrowth, **off**) — then the fine-tuning
settings, then the status rows. Your sub-settings are remembered between sessions. Switching the
master off, pressing Kerosene's *Turn Everything Off*, or closing the game undoes everything it
applied.

The first switch, **Enable Dead City**, is the master and starts **off**: the page shows only that
switch until you flip it on, and everything the feature switches say (all on — night, fog and
regrowth excepted) comes to life at
once. Switch it off and everything the addon does is undone — the game is back to normal — while
the feature switches keep their state, so switching back on restores exactly what you had. (v2.6:
the world release is re-asserted when you switch off — the per-area vehicle generator disable gets
its inverse and the release is repeated — so the normal traffic and pedestrians really come back;
v3.0 lengthened that re-assertion window to **20 s**, because after a long hold the game's
population system restarts slowly; v3.1 made the switch-off clear complete — a spawn job that was
still running when you switched off no longer leaves a stray car or zombie standing, and anything
that did slip through is cleared within the restore window; v3.2 fixed the last orphan — a roadblock
that faulted mid-build used to leave its car and props standing forever — and the disable notice now
tells you the city reseeds on its own schedule; v0.3.13 stopped the per-second re-assertion — that world-release burst raced save-load teardowns (the load-save crash fix), and the one-shot release on the disable frame already ran, so a disabled-and-idle mod now calls zero natives and loading your last save is the reliable way back.) Two
promises come with it: the streets your spawns stand in are **empty** — switching *Parked Cars*,
*Abandoned Traffic*, *Police Roadblocks*, *Wandering Zombies* or *Dynamic Waves* on turns *Empty Streets* on
automatically, so no live drivers or pedestrians share them with you — and **no police ever
respond**: the parked police cars are loot only, the wanted level is kept at zero and random cops
never spawn while the addon is enabled.

Built on the [Kerosene addon API](https://github.com/ACDevkit/Kerosene/blob/master/docs/ADDONS.md)
(v1.1, by NaVAWU, PR #30) and the [ViceHook SDK](https://github.com/trustno1-coder/ViceHook) (MIT).

A **standalone build** — `DeadCityStandalone.asi`, built from the very same `src\deadcity.cpp` — runs
the same mod with **no Kerosene at all** (it still needs ViceHook) and is driven from an **F5**
on-screen menu. See *Standalone build* below; it is the portable build to put on git.

---

## What it does

### World
| Switch | Effect |
|---|---|
| **Empty Streets** | No traffic, no pedestrians, no police, **no fires**. All density multipliers are held at zero every frame, random cops/trains/boats are killed on a 0.75 s hold, ambient road population and vehicle generators within a 2000 m box around the player are disabled, every 2 s the streets are swept — ambient pedestrians within **300 m**, and every vehicle within **700 m** that **moves or carries a driver** *(v3.8: down from leonida's 1500 m — enumerating and pricing a 7 km² disc every 2 s was the single biggest cost in the tick; 700 m still catches ambient cars long before they reach you, and the 2000 m generator disable plus the per-frame holds cover beyond it)*, its occupants included (so nobody is left standing in the street), and every fire still burning within **400 m** is put out once a second (the same `STOP_FIRE_IN_RANGE` Kerosene's world clear uses; every Dead City car is also born with engine and petrol-tank fires disabled — there are no fire trucks in any table, so what you saw were the fires themselves). The per-frame holds alone cannot cover every game frame (a script only holds density on the frames it actually runs — Kerosene's own Density-None finding), so the sweep is what keeps the streets truly empty: these are leonida-undead's proven radii. **Parked world vehicles stay**: a car, boat or helicopter standing still with no one in it is left where it is, yours to take — the sweep only removes what moves or carries people, whatever population type it reports. Never touched: the player, their ride and last vehicle, Dead City's own spawns, story/mission vehicles (population type 7), other addons' parked spawns, and any vehicle carrying a protected ped. With the addon enabled, the only things that move on their own are Dead City's zombies — every Dead City car sits still until you, or a crash, moves it. *Overlaps Kerosene's own World density / Keep Area Clear options — use one or the other; unlike those, this leaves Dead City's spawns alone.* Switching *Parked Cars*, *Abandoned Traffic*, *Police Roadblocks*, *Wandering Zombies* or *Dynamic Waves* on turns this on automatically. |
| **Sweep Random Events** | *(v3.4, default **on**, saved)* Also sweeps the game's **random street scenes** — the cop pulling someone over, the biker gang, the person walking a dog. Those are spawned by the game's own event scripts as a **different population type (0)**, which the *Empty Streets* sweep — it only removes the game's random types 1–5, keeping every other type to spare other addons' spawned characters — would otherwise leave standing forever. With this on, the sweep removes **every pedestrian except your own, Dead City's spawns and a story mission's characters (type 7)** — the parity rule leonida-undead (`zombie.cpp:1518`) and Kerosene (`world.cpp:146`) both use — so the scenes go too. The **vehicles a scene left behind stay as loot**, per the parked-cars rule. Switch it **off** for the old, conservative behaviour (only the game's random traffic and pedestrians are swept). Needs *Empty Streets*. |
| **Keep Original Parked Cars** | *(v3.8, default **on**, saved)* **Only the traffic goes.** The parked-vehicle density is left to the game and Dead City **adopts** the empty parked cars around you: `SET_ENTITY_AS_MISSION_ENTITY` so the game's cleanup cannot take them back mid-session, the *Car State* dress, the open-door rule, and counted toward **Parked Car Count**. They are already streamed, already have their real model/textures/collision and cost **no spawn task** — the resource the game runs out of while you drive fast (the timed-out ViceHook tasks behind the half-streamed low-poly ghosts). Adopted cars are **not** remembered by Vehicle Memory (no model key) and are **released, never deleted**, when the master switch goes off or Clear My Spawns runs; culled for distance they are simply forgotten (the game takes its own car back). With this **off** `holdWorld` zeroes the parked density again and the spawn jobs supply the Parked Car Count themselves (the pre-3.8 behaviour). The sweep adopts at most **10 cars per 2 s pass** inside the Car Radius, so a sweep never spends a long stretch dressing cars. Needs *Empty Streets*. |
| **Lock Time to Night** | The clock is held at 00:00 (re-asserted every second, as the game's clock runs). Your original time is restored when you switch it off. *The optional mood — off by default.* |
| **Lock Foggy Weather** | Forces a foggy weather — *Fog*, *Thick Fog*, *Sea Fog* or *Misty* (your pick, saved) — now and persistent, freezes the game's weather cycle (`_SET_WEATHER_TYPE_FROZEN`), and puts the fog back within a second if a mission or script changes it. On switch-off the weather is handed back the way Kerosene does it: clear the persist, then set a weather that is in the cycle the cycle's way. *Overlaps Kerosene's Weather menu.* A fog type the game hasn't loaded is reported in the log and changes nothing. *The optional mood — off by default.* |

### Parked cars
| Switch | Effect |
|---|---|
| **Parked Cars** | Driverless cars stand on the streets around you (default **100**, within **200 m**). Each is placed in the exact spot and heading of a nearby *empty ambient* car when one exists — real parking positions — otherwise on a **real road node** in the 180–230 m no-pop-in band, lane heading included (never at your feet, never on a pier or in the sea; the ground-snapped fallback for road-less areas refuses submerged spots too — the ambient car it replaced is deleted). Cars are made mission entities, engines off (and fireproof — see *Empty Streets*); **about three cars in four get a door, bonnet or trunk left hanging open** (v3.3, was one in seven — cabin doors weighted, so the street reads as people who left in a hurry); far-behind ones are recycled and replaced — with *Vehicle Memory* on (default) they are **remembered** and return on the way back; your current ride is never culled. Switching this on turns *Empty Streets* on automatically. |
| **Parked Car Count / Car Radius** *(v3.6 rename)* | 5–200 cars (default **100**), 60–300 m (default **200**, saved). Renamed from *Car Count* — it is the parked, lootable cars only, **not** the total. |
| **Car State** | *Mixed* (75 % intact, 25 % wrecked), *Pristine* (repaired) or *Wrecked* (battered, a tyre burst). |
| **Police Cars / Police Rarity** | Some parked cars are police or military vehicles (cop cars and military cars only — the same 13-model table the roadblocks use) — plain model plus the game's own police preset (lightbar and livery), applied through the same native Kerosene uses, with a presence check and a plain fallback. Default: one parked car in **50**. They are **loot only** — while Dead City is enabled no police ever respond (leonida-undead's hold set, re-held four times a second): the max wanted level is capped at 0, the wanted level is disabled, police ignore you, random cops never spawn, and any star that somehow appears is cleared. Your original max wanted level is restored when you switch it off. |

### Abandoned traffic
| Switch | Effect |
|---|---|
| **Abandoned Traffic** | Cars left on the streets where the traffic stopped — the city abandoned mid-rush (default **150**). Each spawns still on a real road node in a real lane, from 150 m out (never at your feet), and stands in the **lane to the right of its own direction of travel** (v3.3) — the right-hand side of a road all faces one way, the left-hand side the other, like real two-way traffic instead of a row in the middle: **no driver, engine off, no drive task — it never moves on its own**. Its velocity is zero because nothing moves it, *not locked*: ram one with your car and it rolls like real physics. About three cars in four get a door, bonnet or trunk left hanging open. Cars left far behind (past 300 m) are recycled and replaced — with *Vehicle Memory* on they are **remembered** and return on the way back; the *Car State* setting dresses them too; you can take the wheel of any of them. Switching this on turns *Empty Streets* on automatically — the cars you see are the dead city's, never live drivers. |
| **Abandoned Traffic Count** *(v3.6 rename)* | 4–200 cars (default **150**, saved). Renamed from *Traffic Count* — the abandoned cars on the roads, not the parked ones. |
| **Traffic Range** *(v2.9)* | How far the abandoned traffic extends from you: **Tight** (150–180 m), **Normal** (150–200 m, default) or **Wide** (150–260 m). The inner edge is fixed at 150 m (0.3.17; was 120 in 0.3.13) — fresh traffic still never forms at your feet whatever the range. Saved. |

### Police roadblocks
| Switch | Effect |
|---|---|
| **Police Roadblocks** | Roadblocks on the streets around you (default **3**), like the police set them up before the city fell: a **police or military car angled across the road** (cop and military cars ONLY — the 13-model table re-verified against Kerosene's *Police & Service* list on 2026-12-18; boats, the trucks and the tank are out, `patriot3` added as the military car; preset and all) behind a **row of 2–3 barrier props** (concrete, plastic and barricade models only) with **cones, drums and barrels** flanking it. **No cops, no NPCs — cars and props only**, exactly as ordered: no driver, no engine, no task, and none of the police-hold natives involved beyond the usual zero-wanted protection. Full physics stay — ram the barriers or the car, take the police car's wheel. Barrier props come from Kerosene's in-game-verified `objects.txt` *Roadworks & Barriers* models, are **ground-snapped** (leonida's probe; v0.3.19: placed exactly ON the ground, no hover; v0.3.21: the ground probe wins over a stale road node at any height within 15 m, and every prop is a physics object with gravity — a barrier that still spawns in the air drops onto the tarmac; v0.3.22: a settle pass in `blockPass` snaps any barrier of a block whose car is near the player back down onto the probed ground once the collision is loaded — down-only, 0.45 m threshold, so a barrier on the road or left lying is never touched) and made mission entities like every other spawn; the roadblock car follows the same rules as every other spawned car (*Car State* dresses it, ~1 in 7 gets a door left open). A model the game refuses 3× is blacklisted and the rest keep going. Roadblocks 300 m+ behind you are recycled and replaced — with *Vehicle Memory* on the whole block (car + every prop's live spot and rotation) is **remembered** and re-forms exactly where it stood; a roadblock you're sitting in is never touched. Roadblocks keep at least **14 m** apart (v2.9) — fresh and recalled alike — so two barrier rows never pile into one confused mess, and the barrier props are obstacles too (v2.9): no car spawns through a barrier row and no barrier spawns through a car. Switching this on turns *Empty Streets* on automatically. |
| **Roadblock Count** | 1–8 roadblocks (saved). |

### Vehicle memory
| Switch | Effect |
|---|---|
| **Vehicle Memory** | *(v2.5, default on)* The cars belong to the city, not to you: a car culled for distance — a parked car past 2.2× your Car Radius, traffic or roadblock past 300 m — is disabled into a **record**: its spot, its heading, its model, its dress (pristine or battered with the same burst tyre, the same open door), and for a roadblock every prop's live spot, model and rotation — and re-forms **exactly where it stood** when you come back within **250 m**, out of sight (a record you are watching **up close** — within 60 m — waits until you look away, for up to 15 s after it fell asleep; past that a car is a speck and may materialise in view — an unbounded gate held every record forever on an open street, the v2.5 fix). **The count is always topped up (v3.5)**: fresh spawns of that kind fill the cap *minus* the slots reserved for the memories in range, and the recall job claims those reserved slots — so coming back brings your remembered cars home **and** keeps the city full (the old v2.5 rule — fresh spawns standing aside entirely while a memory was pending — let the living count stall far below the cap). **No two cars ever form on the same spot (v2.7)**: every placement — fresh or recalled — is refused when another car (a live one, yours, or a remembered car on its way back to that spot) already holds it, so cars stop stacking on one road node and bursting apart; a roadblock whose car spot is taken is built car-less (its barrier row still goes down), and a record whose spot is taken waits for it to clear instead of blocking the whole kind. **(v2.9)** the same occupancy test now also treats live and remembered roadblock **props** (barriers, cones, barrels) as obstacles, and a recalled roadblock additionally keeps its **14 m** distance from every other block. A **destroyed** car is not remembered: destroyed stays destroyed (a burnt-out roadblock keeps its barrier row as debris worth keeping). Up to **200** vehicles are remembered; past that the farthest memory is forgotten. Switch off for the old behaviour: distant cars are simply gone and fresh ones spawn in their place. Memories last the session — a game restart starts a fresh city. |

### Zombies
| Switch | Effect |
|---|---|
| **Wandering Zombies** | The three arcade zombie models (`ag_beuz_m_00/01`, `ag_beuz_f_00` — the ones leonida-undead proved work) wander the streets near you (default **150**, 5–200), arriving in **crowds**: every spawn spot gathers **1–7** of the dead, fanned out a few metres — dead congregate where they fell. They arrive **paced**, never as a flood: 300 at once crashed the game (v2.2; leonida-undead caps its zombie mode at 16 alive, Kerosene's Zombie Mode at 40), so this build tops out at **200** — if it stutters, lower the count. The living count is **always topped up (v3.5)**: paced crowds of 1–7 keep arriving around you from **100–150 m** out up to the Zombie Count, whether Zombie Memory is on or off — and with memory on some of those slots are reserved for the specific dead returning where they fell (see below). Spawned by weight: **50 / 50 / 5** (v0.3.15) normal male (`ag_beuz_m_00`) / female (`ag_beuz_f_00`) / the fat, hulk-like male (`ag_beuz_m_01`) — relative weights, normalised internally; the rates are settings below. They never flee, fight to the death, and are not knocked over by small impacts — but every death is final and **every corpse falls the leonida way**: a per-frame death pass ragdolls and finishes off any dead zombie the instant it dies, whatever killed it — shot, run over, slammed into a wall (v2.4 only noticed deaths on its 0.5 s poll, so some bodies stood or slid a beat; v2.5's death pass runs every frame); a **moving car** puts one down the same way — and since v2.8 the car's reach is a **box in the car's own space** (whole car plus a metre, bonnet and roof included) and only has to be faster than a crawl (1.5 m/s), so a bumped survivor can no longer ride the bonnet alive until the next hit; a zombie riding a **stopped** car is put down too, and a crawl below 1.5 m/s still just pushes. Get within the **Aggro Radius** (default 15 m) and they attack — but only if they can **see** you: walls and vehicles block their view, moving slowly (crouched or careful) halves how far they notice you, and a zombie that loses sight of you runs to the **last place it saw you** (*Zombie Vision* setting). Switching this on turns *Empty Streets* on automatically. **Killed zombies stay**: the body lies on the ground where it fell (dead bodies never get up for noise and are never swept). Bodies pile up — past **25 corpses** the oldest are removed, and any body older than **90 s** goes regardless; *Clear My Spawns*, switching the addon off, *Turn Everything Off* or a restart removes them all at once. |
| **Zombie Memory** | *(v2.4, default on)* The dead belong to **places, not to you**: a zombie past **330 m** is disabled into a **record** — its last position, its model, whether it fell there — and re-enabled **at that exact spot** when you come back within **280 m**, out of sight **when it matters**: a record you are watching **up close** (within 80 m) waits until you look away, for up to 15 s after it fell asleep; past that a re-enabled zombie is a speck and may materialise in view without being seen — an unbounded gate never fired on an open street and the city drained into memories that never came back (the v2.5 "no zombies are coming" fix). Bodies stay where they fell **across the whole city** — return and they are re-laid exactly there, under the same 25-corpses / 90 s rules. **Enabling fills the area around you** (v2.6): four close knots (20–70 m) of 2–5 each appear at once — pre-aged, so they do not wait out of sight — plus two far knots (70–140 m) of 3–8 that wait like any other memory; the Zombie Count cap and the recall pacing keep it from being a flood. Clear a corner and it **stays cleared**: move 150 m+ and fresh **knots — up to two, of 3–10 each** (v3.0) — form on the **~100-150 m ring (100–150 m ahead)**, out of sight (v0.3.13: the ring moved in to 100-150 m so the ped models actually stream and the dead are visible) — you have to travel to find new dead. Up to **300** places are remembered; past that the farthest memory is forgotten. Switch it off and the dead are not remembered at all: anything past **330 m** is simply gone and never returns (the living count is still topped up either way). Memories last the session — a game restart starts a fresh city. |
| **Zombie Regrowth** | *(v2.4; **default ON** since v0.3.16)* A cleared area slowly gets new dead: while nothing is known within **280 m** of you, **1–3** fresh zombies form out of sight on the **~100-150 m ring** every **2 minutes**. On by default — a cleared city slowly refills even if you never move on. Switch it off and the city stays depleted wherever you cleared it until you move on (*Zombie Memory*) or shoot (*Dynamic Waves*). |
| **Zombie Count / Aggro Radius / Zombie Speed** | 5–200 zombies (default **150**) — the cap on how many may be **out at once** — the living count is always topped up to it (v3.5), and with *Zombie Memory* on some slots are held for the specific dead returning; the dead arrive in paced knots and this build tops out at 200 — 300 at once crashed it (v2.2); if it stutters, lower this. **NOTE (0.3.14, value 0.3.15):** the game stops one script at the peds it owns (~120 documented, refusals at ~143-148 on this build), so the mod caps its **total** owned peds (living + corpses + in-flight creates) at **96** (`kPedOwnBudget`) — a Zombie Count above that reads as *"96 of 150"* and is the game's limit, not a bug (pushing past it crashed the game at 123/148 owned mission peds and blacklisted all three zombie models). **0.3.15:** the estimate itself was undercounting — culled/sleeping peds were erased from `g_zoms` without `deleteEntity`, so the game hit its real cap anyway and the refusal cascade drained the horde to 0; both cull paths now delete the ped (the memory respawns a fresh one). 5–50 m aggro, line-of-sight detection toggle (default on, *Zombie Vision* above), *Shamble / Slow / Walk* pace (saved). |
| **Male / Female / Fat Male Zombie Rate** | Spawn weight per model (default **50 / 50 / 5**, saved; 0–100, step 5). They are **relative weights normalised internally** (v0.3.15): `pickZom` sums the three and rolls inside the total, so they do **not** have to add up to 100 — 50/50/5 rolls as ~48/48/5 %, 70/80/30 as ~39/44/17 %. **0 switches a model off** (e.g. Fat Male at 0 hides the hulk entirely); all three at 0 falls back to a uniform pick. Applies to waves too. |
| **Hear Shots / Noise Radius** | Gunshots **you** fire — and the **horn** you sound in a vehicle (v3.3) — within earshot (default **500 m** since v0.3.16, 30-500, the longest of the three noise radii, so a sound anywhere around you already draws them) make nearby zombies stop and run towards the noise; they go back to wandering once they arrive or the excitement dies down. (saved) |
| **Engine Noise / Engine Radius** | Driving is noise: zombies within the **Engine Radius** (default 180 m) of your *moving* vehicle stop wandering and run towards it — they chase the car wherever it goes and attack it once you are inside the Aggro Radius. Parked or crawling makes no draw; a zombie already attacking is left to it. (saved) |
| **Footstep Noise / Run Radius** | Running is noise, and speed is the volume: crouching or walking slow stays quiet (*Zombie Vision* only halves how far they notice you), **running** draws every zombie within the **Run Radius** (default 100 m, 10–150) towards you — they keep chasing while you run, like the engine. The engine draws further (180 m); a gunshot and the horn furthest of all (500 m, v0.3.16). Does not call waves. (saved) |
| **Whistle Radius** | The game's own whistle gesture, amplified: **aim with your weapon** and press the whistle button (the pad's **Y** — the triangle). The whistle is *your voice*: every living zombie within the radius (default 50 m) of **you** runs to **where you stood when you whistled** — the aim is only the game's gesture, not the destination. Move off afterwards and they go to that spot, not after you. No pad, no whistle — the gesture is the only trigger. (saved) |
| **Dynamic Waves** | Noise — **a gunshot you fire, the horn, engine noise while driving, or a zombie spotting you** (v0.3.15: horn + engine joined the shot/detection sources) — calls a wave: **Wave Size** (default 8) zombies spawn *out of sight*, 55–110 m out, in **knots of 1–7** per spot and about half of them behind you, and run at the noise (they attack when close, like the rest of the horde). **Wave Cooldown** (default 20 s, 5–60) keeps waves apart **whatever the source** (one global cooldown — driving/honking cannot flood). Waves are **silent** since v0.3.16 (the "the dead are coming" corner notify was removed, owner). Waves add on top of the wander count (hard cap 200 zombies) and work on their own — with *Wandering Zombies* off, wave zombies still wander, attack and are culled normally. |

### Criminal profile
| Switch | Effect |
|---|---|
| **Lock Psychometer** | *(v2.5, default on)* The psychometer is the game's **criminal profile**: a score from **−100 (Psycho) to +10 (Professional)** that walks down with every kill and crime, plus the **Irredeemable** condition on top of it. While this is on, the score is pinned where it stands: every movement the game makes is undone within a second — the same lock Kerosene's own Criminal Profile page uses (its five verified temperament natives, raw-invoke; a build without them does nothing and says so once in the log). **Psychometer Who** (saved) picks the character — Both / Jason / Lucia; **Lock Score** (saved) optionally forces a score of your choosing — a decimal in the game's band, −100 to +10; empty = whatever the character has when the lock engages, and a forced score clears Irredeemable with it, like Kerosene's profile picker. Switch off to let the profile move as you play. |

### Status
Live counts of spawned cars, abandoned traffic, police roadblocks and zombies — each one also
showing how many are **remembered** asleep in the world (*Vehicle Memory* / *Zombie Memory*),
zombies how many are down — a one-line world state, and two buttons: **Clear My Spawns** (deletes
everything Dead City made — cars, traffic, bodies included — right now) and **Reset Dead City
Settings** (factory reset of Dead City only: master off, every feature switch on — night, fog and
regrowth off, they are the optional mood and the opt-in regrowth — every setting back to its
default; it never touches Kerosene itself, other addons or your game saves).

---

## How to use it

**Requires:** Kerosene **0.10.0 or later** (addon API 1.1) running under ViceHook, GTA VI Xbox build
1.0.2.1, offline story mode. Not for online.

1. Copy `DeadCity.asi` (from `output\`) into the same folder as `Kerosene.asi` (your mods folder).
2. Start the game — or press **Insert** in game (ViceHook's reload key) if it is already running.
3. Open the Kerosene menu → **Addons > Dead City**. A corner message confirms it loaded.

**Enable Dead City** — the master switch, deliberately **not saved** — starts **off** at every game
launch: switch it on and everything the
feature switches say (all **on** by default — night and fog excepted, the optional mood) comes to
life at once. Switch it off and everything
Dead City does is undone (spawns removed, world, clock, weather and police handed back) while the
feature switches keep their state — switching back on restores exactly what you had. Kerosene's
*Turn Everything Off* is the explicit reset: master off **and** every feature switch off; the page's
own **Reset Dead City Settings** button goes further — master off, every switch on (night, fog and
regrowth
off — the optional mood and the opt-in regrowth), every setting
back to its factory default (Dead City's own values only). Counts,
radii, states, fog type, wave size, wave cooldown and the zombie spawn rates persist in
`mods\Kerosene\addons\local.deadcity\` (delete that folder to reset them).
**Note (v2.5):** saved values override the new defaults — a saved Zombie Count of 300 is
clamped to the new max of 200, but to get the new defaults of 100 (or any changed default)
press **Reset Dead City Settings** or delete that folder once.

**If it does not appear:** open `ViceHook.log` (next to `ViceHook.dll`) and look for lines starting
with `addon `:

| Log says | Meaning |
|---|---|
| *(nothing)* | The `.asi` is not next to `Kerosene.asi`, or the game was not restarted (or Insert not pressed) since you copied it. |
| `rejected` | Another addon already uses the id `local.deadcity`, or the file is damaged. |
| `Faulted` | It crashed; Kerosene switches an addon off after 3 crashes in 30 s. The *Last error* line in Addon Settings plus the log lines around it are what to report. |

In-game behaviour worth knowing:

- Cars, abandoned traffic and roadblocks spawn 120–200 m out on real roads — never at your feet
  (no camera pop-in), never in the water — and zombies form on the ~100-150 m ring (100–150 m) as you
  drive, or fill the area around you (20–70 m) the moment you enable the addon; move a little and
  watch the **Status** rows (a "· N remembered" count is vehicles or dead asleep in the world,
  waiting to return where they stood).
- `spawnVehicle refused <model>` / `spawnPed refused <model>` / `spawnObject refused <model>` lines mean the game does not have that
  model on this build; the model is blacklisted after 3 failures and the rest of the pool keeps going.
- `fog: "am_…" isn't a weather this game has loaded` means that fog type is not loaded on this
  build; pick another in *Fog Type*.
- Empty Streets and the weather lock each overlap a Kerosene feature (World density / Keep Area
  Clear, and the Weather menu). Running both is harmless but redundant — pick one.

---

## How to build it

**Needs:** Windows, Visual Studio 2022 Build Tools with *Desktop development with C++* (the MSVC
x64 compiler). Nothing else — the ViceHook SDK is vendored in `sdk\vicehook`.

```
DeadCity\build.bat
```

That is the whole build: the script finds the compiler (via `vswhere`, or your x64 Native Tools
prompt), generates `ViceHook.lib` from the SDK's `ViceHook.def` if the SDK does not ship one, and
compiles `src\deadcity.cpp` to `DeadCity.asi` (C++17, `/O2`, static CRT). To compile against a
different SDK, set `VICEHOOK_SDK` to a folder containing `inc\natives.h` before running it.

There is a **second build** from the very same source — see *Standalone build* below.

---

## Standalone build (no Kerosene)

The same dead city, **without Kerosene**. `build_standalone.bat` compiles the very same
`src\deadcity.cpp` with `/DDC_STANDALONE` into `DeadCityStandalone.asi`: instead of the Kerosene
addon page it registers its own two script fibers (the main one runs the simulation and draws an
**F5** menu, the worker one runs the spawn jobs) plus a keyboard handler, and it keeps your settings
in `DeadCity.ini` beside the DLL. **It still needs ViceHook** (`ViceHook.dll` — the natives, the
spawn system, the on-screen overlay and the keyboard all come from it); only Kerosene is gone. This
is the portable build — the one to put on git.

**How to use it:**

1. Copy `DeadCityStandalone.asi` (from `output\`) into the mods folder, next to `ViceHook.dll`.
2. Start the game (or press **Insert**). `ViceHook.log` gains `plugin DeadCityStandalone.asi loaded`
   and `Dead City (standalone) loaded — F5 opens the menu`.
3. Press **F5** in game: the Dead City menu opens — the same page as the Kerosene addon, item for
   item (the same switches, counts, radii, rates and states, the same *Clear My Spawns* and *Reset*
   actions, wired to the same callbacks), drawn on screen and driven from the keyboard.

**Controls:** `F5` opens/closes · **Up/Down** (or d-pad) move · **Left/Right** (or d-pad) change a
switch, number or list · **Enter** runs an action (or types into *Lock Score*) · `Esc`/`Back` closes.
The game is **not** paused while the menu is open, exactly like the Kerosene page. Settings write to
`DeadCity.ini` beside the `.asi` a moment after you change them and when you close the menu.

**Rebindable menu key (v0.3.20):** `DeadCity.ini` gains a `menukey=` entry — `F1`–`F12` by name,
`INSERT`/`DELETE`/`HOME`/`END`/`PAGEUP`/`PAGEDOWN`/`BACKSPACE`/`SPACE`/`TAB`/`ENTER` (short forms
`INS`/`DEL`/`PGUP`/`PGDN`/`BKSP`), or a raw virtual-key code in decimal or `0x` hex (8–254).
`parseMenuKey` (standalone section) parses it case-insensitively with whitespace trimming; an unknown
value logs once and falls back to `F5`. The bound key is displayed in the boot line and both menu
hints (`g_menuKeyName`), and `saveConfig` writes it back canonically (`iniSetStr`), so an edited
entry normalises itself. The Kerosene build is untouched — its menu key is Kerosene's own (`F4`).

**⚠ One at a time.** `DeadCity.asi` (the Kerosene addon) and `DeadCityStandalone.asi` are the same
mod. Both may sit in the mods folder — each starts **paused** (the addon stays off until its page is
enabled; the standalone's master stays off until you flip it with F5) — but enable only **one** at a
time or the city runs twice (double spawns, two menus). To test the standalone, either remove
`DeadCity.asi` or leave the Kerosene *Dead City* page switched off.

---

## Project layout

```
DeadCity\
  build.bat                  the build -> DeadCity.asi (the Kerosene addon)
  build_standalone.bat       the build -> DeadCityStandalone.asi (the same mod, no Kerosene, F5 menu)
  src\deadcity.cpp           the whole mod: settings, spawns, world holds, weather, waves, and BOTH
                             UIs — the Kerosene page and the standalone F5 menu (/DDC_STANDALONE)
  include\kerosene_addon.h   the Kerosene addon API v1.1 (vendored, unchanged; header-only, so it is
                             included by both builds — only the calls are #ifdef'd)
  sdk\vicehook\              ViceHook SDK headers + natives (vendored; see its LICENSE / NOTICE.md)
    inc\                     main.h, nativecaller.h, natives.h, types.h
    ViceHook.def             export list the build turns into an import library
  output\                    ready-to-install: DeadCity.asi + DeadCityStandalone.asi + README-DeadCity.txt
```

Implementation notes, for anyone reading the source:

- **Model keys** are the game's own scheme: the low 64 bits of MurmurHash3_x64_128 (seed 0) of the
  lower-case model name. **Weather** uses the game's 32-bit joaat of the weather name.
- Spawning waits, so it happens in `post_job` batches (the addon API's worker fiber); menu callbacks
  and the tick never wait. Job-side log lines go through a small queue that the tick drains, because
  the API belongs to Kerosene's UI fiber.
- **One source, two builds.** `src\deadcity.cpp` compiles two ways. The whole simulation is shared;
  only the plumbing is `#ifdef`-ed. Three thin helpers — `dcNotify` / `dcLog` / `postJob` — forward to
  the Kerosene API in the addon build and to ViceHook's `showNotification` / `logLine` / a local job
  deque in the standalone build (`/DDC_STANDALONE`), so every callback and the tick are byte-identical
  in both. `kerosene_addon.h` stays included in both (it is header-only — typedefs and constants, no
  functions — so the `KEROSENE_*` names compile either way); only the three `kerosene_addon_*` exports
  and the Kerosene menu registration are `#ifndef DC_STANDALONE`. The standalone build's entry is a
  `DllMain` that registers two script fibers (`mainFiber` runs `deadCityTick` + draws the F5 menu,
  `workerFiber` drains the job deque) and the keyboard handler, and persists settings to
  `DeadCity.ini` via the private-profile API. The F5 menu reuses the addon's own `on*` callbacks, so a
  change there does exactly what flipping the item in the Kerosene page does.
- Spawned entities are mission entities with blocking events, so neither the game's cleanup nor
  Kerosene's sweeps touch them; population types 1–5 mark the game's random ambient, which is what
  Empty Streets removes and what parked cars replace.
- The itemset argument order of `GET_INDEXED_ITEM_IN_ITEMSET` is undocumented; both orders are
  probed and the working one cached (leonida's trick).
- Zombie setup (combat attributes, ragdoll flags, ground snapping, the delete-by-reference trick,
  facing-the-player heading) and the weather force/freeze/release recipe are ports of patterns
  verified in game by leonida-undead and Kerosene respectively.
- **Abandoned traffic spawns stopped**: a car with no driver, engine off and no drive task sits on
  its road node — velocity zero because nothing moves it, never locked, so full physics stay (a hit
  sends it rolling). The earlier driverless-driving variant (the game's `TASK_VEHICLE_DRIVE_TO_COORD`
  with an empty ped slot) was removed in 2.0: the owner wanted abandoned streets, and freezing the
  engine's own ambient traffic would have meant fighting the density holds, the traffic AI and the
  game's ambient cleanup at once. About three cars in four (`openRandomDoor`, 75 % — v3.3, was 15 %)
  get a random door flung open with `SET_VEHICLE_DOOR_OPEN(…, force)`; the id is **cabin-weighted**
  (8 of 10 picks are a door, ids 0–3 — driver, passenger, both rears — 1 of 10 the bonnet, 4, and
  1 of 10 the trunk, 5), because open cabin doors are what reads as "people left in a hurry".
- **Police roadblocks are props, not peds**: a police car (spawned through the same `spawnVehicle` +
  preset + *Car State* + open-door path as the parked cars) plus 2–3 barrier props and 1–3
  cones/drums spawned through ViceHook's `spawnObject` — the game's own object-create task, the same
  route Kerosene's Spawn by Hash uses — each ground-snapped with leonida's `GET_GROUND_Z` probe and
  made a mission entity. The props are deliberately **not rotated**:
  this build's rotation units are only learnable at runtime (Kerosene's spooner has to learn them),
  and a wrong guess would tip barriers over — the row spans the road laterally instead, and the car
  does the angling (`spawnVehicle` takes a heading, so its units are the native's own). A prop model
  the game refuses 3× is blacklisted like the vehicle models; if every barrier model fails the
  roadblocks spawn car-only rather than not at all.
- **Noise is a volume ladder** (owner's rule, v2.2; shot+horn raised to 500 m in v0.3.16):
  crouch/slow walk = quiet, **running** = Run Radius (100 m), engine = Engine Radius (180 m),
  gunshot **and horn** = Noise Radius (**500 m**, v0.3.16 — "more or less all around"). Every draw has a
  location — running and the engine track the player, a shot is at its spot, the whistle at where
  you stood — and only sight turns a draw into a chase, never a hardlock. Running is detected
  through the desired move blend ratio (standing 0, crouch < 0.35, walk ≈ 0.47, run ≈ 1.0; above
  0.7 counts) and never calls waves. Night and fog start off; **regrowth starts ON (v0.3.16)**; every
  other feature starts on.
- **Why the sweep — not the holds — empties the streets (v2.3)**: the density multipliers only
  hold for the frames the script actually runs (Kerosene's Density-None note, 0.11.1 — "the game
  kept creating traffic … on the others"), so ambient cars keep appearing and driving between the
  holds, far beyond the old 100 m sweep bubble (the owner's "cars with drivers DRIVING AROUND",
  2026-12-17). The 2 s sweep now covers leonida's radii — pedestrians 300 m, vehicles 1500 m —
  and its vehicle rule spares only you/your ride/your last vehicle, Dead City's own spawns, story
  vehicles (population type 7), vehicles carrying a protected ped, and stationary empty ones (the
  furniture rule): everything that moves or carries a driver goes, whatever type it reports. The
  vehicle-generator box grew 700 → 2000 m to match (leonida: vehicleRadius + 500).
- **Why the zombie cap is paced and capped (v2.3, raised in v2.5)**: 300 wandering peds in a tight
  25–80 m ring crashed the game within seconds of enabling (owner's crash report, 2026-12-17). Both
  references stay far lower — leonida-undead (a zombie game on this exact build) caps
  alive-at-once at 16 (`g_maxAlive`, paced one spawn per 0.45–1.6 s, bodies cleared after 6 s) and
  Kerosene's Zombie Mode at 40 (`sandbox.cpp`). The answer was pacing, not only a lower number:
  one job per 0.5 s, crowds of 1–7 from 45–120 m out, corpses capped at 25 / 90 s. v2.5 raised the
  cap to 200 (`kZomHardCap`) and the default to 100 at the owner's ask — the pacing stands, so the
  flood that crashed v2.2 cannot come back; lower the Zombie Count if it stutters.
- **Why the dead belong to places — Zombie Memory (v2.4)**: endless refills at your feet ("kill
  them all, stand still, fresh crowds keep materialising") broke the fiction (owner, 2026-12-17):
  "track / store the last position + model of each zombie that's too far away → disable it, and if
  the player comes back they get enabled/shown again." Now a ped past 250 m is disabled into an
  inert **record** (`ZRec`: last position, exact model, fell?) and a record within 200 m is
  re-enabled by a **paced recall job** — at the exact spot, with the exact model, **out of sight**
  (a shared `pointSeen` LOS probe gates it — **bounded** in v2.5: only within 80 m (`kRecPopR`)
  and within 15 s (`kRecWaitMax`) of sleep, because an unbounded gate never fired on an open
  street and every record waited forever — "no zombies are coming"), corpses
  re-laid where they fell (leonida's finishOff recipe). New dead arrive by the **enable fill**
  (v2.6: four close knots of 2–5 at 20–70 m, pre-aged to appear at once, plus two far knots of
  3–8 at 70–140 m), by **discovery** (250 m+ moved with nothing known within 200 m → a knot of
  3–12 forms on the ~150 m circle, 120–180 m ahead, out of sight) or by **regrowth** (opt-in
  toggle: 1–3 per 2 min in a depleted area). Records are data, not
  peds: the world remembers up to 300 places at zero ped cost, and the v2.3/v2.5 caps (Zombie
  Count / `kZomHardCap` 200 / 25 corpses / 90 s) still bound exactly what is materialised — the
  crash fixes stand. *Zombie Memory* off = the legacy behaviour verbatim (paced ring refills, 300 m
  living-cull, bodies never culled). Session-only by necessity: `values.ini` stores ints, not
  coordinate blobs, and there is no verified addon file-write — a restart starts a fresh city.
- **No pop-in, no water, no fire department — and the city remembers its cars (v2.5)**: the
  owner's v2.4 reports (cars spawning in the water, "firedepartment is still comming", "no zombies
  are coming", cars popping in when the camera turns) became four changes. **Placement**: every
  fresh vehicle spawns in a 150–200 m no-pop-in band, on a real road node with a lane heading where
  the road network has one (`placeCar`'s pass 1); the ground-snap fallback refuses submerged spots
  via `WATER::GET_WATER_HEIGHT_NO_WAVES` (Kerosene's `teleport.cpp waterAt` pattern — h[0] is the
  surface, with its sanity band), so cars stand on streets, never on piers or in the sea; the
  zombies' spot probe (`zomSpot`) refuses water too. **Fire suppression**: `FIRE::
  STOP_FIRE_IN_RANGE` (400 m) once a second while Empty Streets holds the world, and every spawned
  car is born with engine and petrol-tank fires off (`keepCar`) — there are no fire trucks in any
  Dead City table; what the owner saw were the fires themselves. **The bounded recall gate**: the
  v2.4 out-of-sight gate was unbounded — on an open street nothing ever blocks the line of sight,
  so every record waited forever and the city drained into memories. Records now wait only while
  they are close enough to notice (80 m for zombies, 60 m for vehicles — `kRecPopR` / `kVehPopR`)
  AND fresh (15 s, `kRecWaitMax`); past that a re-enabled entity is a speck and may materialise in
  view. **Vehicle Memory**: the zombie-memory recipe applied to cars — a vehicle culled for distance
  is disabled into a record (spot, heading, model, dress, burst tyre, open door, a roadblock's whole
  prop row) and re-forms exactly where it stood within 250 m (`kVehWakeR`), out of sight with the
  same bounded gate; remembered vehicles return BEFORE fresh spawns (`vehPending` stands the spawn
  jobs down while memories are pending), and a destroyed car is not remembered (health ≤ 0). Up to
  200 records (`kMaxVRecs`). Session-only, like the zombie memories.
- **Every corpse falls the instant it dies (v2.5)**: the inconsistent ragdolls were `keepZom`'s
  anti-knockdown setup — ragdoll off on every zombie — meeting the 0.5 s `zomPass` poll that
  noticed deaths late, so some dead zombies stood or slid instead of falling. `deathPass` now runs
  every frame: any zombie reporting `IS_PED_DEAD_OR_DYING` gets leonida's finishOff recipe
  immediately (ragdoll on, blocking flags cleared, 100000 damage, health-0 fallback), whatever
  killed it. Dead and gone zombies are skipped in memory before any native call.
- **Roadblock contents are cops and concrete only (v2.5)**: the owner found a coast-guard boat and
  a "massive long iron thing" in a roadblock. `g_police` (shared with the parked-police roll, so
  both are fixed) is now cop cars and military cars only — 13 models re-verified against Kerosene's
  vehicles.txt (murmur3 keys), `patriot3` added as the military car, `rhode` / `brigade` / `riot` /
  `apc` out; the barrier table is concrete, plastic and barricade models only (the metal and impact
  barriers came out) and the flanking props gained two barrel models.
- **The psychometer lock (v2.5)**: Kerosene's `criminal.cpp` recipe verbatim — five temperament
  natives (score get/set, condition get/set, profile get; the vendored SDK has no TEMPERAMENT
  wrappers, so they go through raw `vh::invoke`), keyed by joaat("jason") / joaat("lucia"). While
  the lock is engaged the score is captured at engage (or forced to Lock Score, which clears
  Irredeemable like Kerosene's applyProfile) and any drift ≥ 0.5 or condition change is undone
  within a second. `nativeExists` guards the natives: a build without them does nothing and logs
  one warning.
- **The enable fill, the ~150 m circle, and the world that really comes back (v2.6)**: two owner
  reports (2026-12-18) became three changes. **Enable fill**: flipping *Enable Dead City* on now
  **fills the area around the player** — four close knots (20–70 m) of 2–5 records each are
  **pre-aged** (their `sleptAt` is dated past the bounded gate's 15 s freshness window, so they
  re-enable immediately even in view) and two far knots (70–140 m) of 3–8 wait out of sight like
  any other memory; the Zombie Count cap and the 7-per-0.5 s recall pacing keep it from being a
  flood. **The ~150 m circle**: discovery and regrowth knots — and the legacy refiller's ring —
  moved to **120–180 m** (the owner's "spawn things at ~150 m circle range while driving
  around"); the memories are untouched, so the dead you left are still where they fell.
  **The world restore**: switching Dead City off re-asserts the world release for **8 s**
  (`restorePass`, once a second) instead of a single shot — and `releaseWorld` now also re-enables
  the vehicle generators **in the area** (`SET_ALL_VEHICLE_GENERATORS_ACTIVE_IN_AREA(…, TRUE,
  TRUE)`, the direct inverse of the 2000 m disable), because the global re-enable alone did not
  reliably bring the ambient traffic back (the owner's "no normal traffic is coming" report).
  *(v3.0: that window grew to **20 s** — see the v3.0 note below.)*

- **Cars no longer spawn on top of each other (v2.7)**: the owner's "multiple cars spawn at the same
  location in each other and burst them out because they are overlapping". Two causes, both fixed
  with one new **spot-occupancy check** (`spotFree`, a 3.5 m centre-to-centre gap). **(1)** the
  road-node snap stacked cars: `roadSpot` picks random points on the 150–200 m ring and snaps each
  to the *nearest* road node, and several ring points snap to the *same* node — nothing checked
  whether that node already held a car, so cars formed on one spot and the physics solver burst them
  apart. **(2)** the recall↔fresh loop: coming back within 250 m recalls remembered cars to their
  exact spots, and the fresh-spawn jobs — which stand aside only while memories are *pending* —
  could then snap to the node a just-recalled car already stands on. Now **every** placement
  (parked cars, traffic, roadblocks, recalls, and the ambient-spot and ground-snapped fallbacks) is
  refused when another car — a live one, the player's own, or a remembered car on its way back to
  that spot — already holds it; a roadblock whose car spot is taken is built car-less (its barrier
  row still goes down, like a roadblock whose car was destroyed). A record whose spot is taken no
  longer blocks the whole kind's fresh spawns (it waits for the spot to clear, and its spot stays
  protected from new spawns), so one car parked over a memory cannot stall the city.
- **The zombie that bugs over the car falls now (v2.8)**: the owner's "some zombies i can drive over
  directly perfect … and some bug over the car (like no ragdolls /alive) and then after i hit them
  again with the car they fall over". The anti-knockdown setup (`keepZom`, leonida's: small impacts
  never drop a zombie) means a car hit that does not kill leaves the zombie **standing** — shoved up
  onto the bonnet or roof, where it stands there alive. The old run-over net was too narrow to catch
  those: a **4 m circle** around the car centre (a zombie shoved past its edge was missed, and the
  circle is 3-D so a bonnet rider only barely fit) and only above **4 m/s** — below ~14 km/h a
  bumped survivor kept riding the car until the next, faster hit. Wave and normal spawns were
  verified **identical** (same `keepZom`, same flags — only spawn distance and approach speed
  differ, which is why the bug looked wave-specific). The net is now a **box test in the vehicle's
  own space** (`runOverPass`): the zombie's offset is projected onto the car's forward/right axes
  from its heading, and anything within the whole car plus a metre of reach (3.2 m fore/aft, 2.0 m
  aside, bonnet and roof up to 3.5 m above the centre) is "in reach". Any car **faster than a crawl
  (1.5 m/s, ~5 km/h)** puts every zombie in reach down the leonida way (ragdoll on, blocking flags
  cleared, 100000 damage, health-0 fallback) — every frame, so a survivor cannot ride. A zombie
  riding a **stopped** car (climbed the bonnet in a crash) is put down too; a crawl below 1.5 m/s
  still just pushes them. `deathPass` (v2.5) still catches anything that dies by other means.
- **Smoother spawns (v2.9)**: the owner's "improve the roadblocks/policecar/traffic/parked car
  spawns to make it more QoL / userfriendly and smooth". Three changes. (1) **Props are obstacles
  now**: `spotFree` also treats live and remembered roadblock barriers/cones/barrels as obstacles at
  a 2.5 m clip gap (`kPropGap`), and the roadblock's own prop placement checks the same — so no car
  spawns through a barrier row, no barrier spawns through a car, and a recalled car never lands on a
  remembered barrier. (2) **Roadblocks keep 14 m apart** (`blockFree`, `kBlockGap`): a barrier row
  spans ~5.4 m and the cones reach ~3.6 m to the sides, so two blocks closer than that pile into one
  confused mess — checked against live blocks AND pending roadblock records, for fresh spawns and
  recalls alike. (3) **Traffic Range setting** (Tight/Normal/Wide = 150–180 / 150–200 / 150–260 m):
  the outer edge of the abandoned-traffic band becomes a setting; the inner edge stays 150 m so
  nothing pops in at your feet whatever the range.
- **The city follows you (v3.0)**: the owner's v2.9 reports (2026-12-18) — "when i enable the mod it
  works very well, but when i drive away there is almost nothing that spawn — mostly only in the area
  where i enable the addon", and "as soon i disable the main checkbox the original traffic pedestrians
  etc should be restored, a live city but for me … no new driving traffic" — became three fixes.
  **(1) Zombie discovery is responsive again**: the move-from gate (`kDiscoverMove`) drops **250 →
  150 m** and a discovery now forms **up to two knots** (3–10 records each, was one 3–12) — the old
  single-knot-per-250 m gate made fresh dead a rare event, so the city drained into memories and the
  streets ahead stayed empty. **(2) A job-fault watchdog**: a job whose body faults (the owner's log
  recorded one `faulted in job (access violation)`) never reaches its `pending = false` line, so that
  flag would stay set and silently kill that spawn kind for the rest of the session — every post now
  records its time and the tick clears any flag pending longer than **90 s** (`kJobStale`), reposting
  the kind. **(3) A longer world restore**: the release re-assertion after switching off grows **8 →
  20 s** (`g_restoreUntil`), because after a long hold the game's population system restarts slowly
  and the owner did not see the ambient traffic return; the release itself was already a superset of
  leonida's (global **and** in-area generator re-enable), so the window is what gives it time to take.
- **The disable that really disables + the lift above the tarmac (v3.1)**: the owner's v3.0 reports
  (2026-12-19) — "when i disable the DeadCity mod in Kerosene → zombies are still around etc" and
  "make sure to spawn them a TINY bit above the road to prevent CLIPPING and PHYSICS glitches".
  **(1) No more stragglers**: a spawn job that was already running when the master went off finished
  its current spawn *after* `handBack()` had cleared everything (the ViceHook spawn task waits between
  frames, so the menu callback lands mid-batch) and the straggler stood in the dead city forever —
  every batch now re-checks the master switch on **every iteration**, the restore window
  (`restorePass`) re-clears anything that still slipped through (once a second, for 20 s), and
  shutdown pauses the addon so in-flight jobs stop. **(2) Cars spawn a hair above the tarmac**:
  street spawns (parked cars, traffic, roadblock cars, recalled cars) now take their z from the
  collision-ground probe **at the spot** (`surfaceZ`) plus a 0.6 m lift (`kSpawnLift`) instead of the
  road node's own z — node heights are unreliable, and a stale-low node spawned the car inside the
  tarmac where the physics solver shoved it; the lift makes it drop and settle.
- **The roadblock that can no longer orphan its props + the disable that says so (v3.2)**: the
  owner's report (2026-12-19) — "after DISABLING deadcity again the roadblocks and props stay — and
  no NORMAL traffic appears" — was v2.9 behaviour (the log shows the last session ran 2.9; v3.0/v3.1
  had not been restarted into yet), but it exposed one real remaining leak: `spawnBlockBatch` pushed
  each block into `g_blocks` only at the **end** of its build, so an access violation mid-build (the
  one in the owner's log, 19:58:24) skipped that push and left the car and the props already spawned
  in **no list at all** — untrackable, undeletable, standing in the dead city forever. The block is
  now pushed at the **start** and every spawn is recorded into `g_blocks.back()` the moment it lands
  (`spotFree` grew a `skipBlock` so a block's own barrier row still does not block its own cones —
  they flank it at ~0.9 m, inside the 2.5 m prop gap). The disable notify now also tells the owner
  the city reseeds on its own schedule — the release is complete and proven (a superset of leonida's;
  there is no "reseed population" native in this build — the POPULATION namespace holds only the two
  road-population toggles), so the restore window is what gives it time to take.
- **The dead close on the earshot, lane-correct traffic, the roadblock that clears its own props,
  and doors wide open (v3.3)**: the owner's report (2026-12-19) — "they should spawn around 250m the
  player + hear range should be the same so if HONK/Shoot they should already try to go the last
  sound location", "sometimes the car is placed on the concrte barrier/barrels and jump when i come
  close", "you spawn the traffic in the MIDDLE of the street … right lane should be in same direction
  all cars", "open much more doors" — became four fixes:
  **(1) The ~250 m ring + the earshot to match.** The zombie spawn ring (discovery, regrowth and the
  legacy refiller) moves out from 120–180 m to **230–270 m** ("around 250 m"), and the memory/cull
  radii follow so nothing at that range is culled or re-slept on sight — `kRecSleepR` 250→**330**,
  `kRecWakeR` 200→**280**, `kDiscoverR` 200→**280**, the legacy living-cull 220→**300**. The earshot
  rises with it: **Noise Radius** (gunshot) 120→**250** — the same range the dead spawn at, so a sound
  anywhere in the city already draws them — **Engine Radius** 100→**180**, **Run Radius** 40→**100**
  (the owner's volume ladder keeps its order). And the **horn** now lures: `hornPass` reads the horn
  control by hash (`PAD::IS_CONTROL_PRESSED(0, joaat("input_vehicle_horn"))` = `0xFF97CCAD`, verified
  against the known input_attack/input_aim hashes; an unknown hash reads FALSE forever, so it fails
  safe) and, while it is held in a vehicle, puts every living zombie within the Noise Radius in state
  1 towards the player's current position — a deliberate loud signal, so it carries the gunshot's
  full earshot and is governed by the same *Hear Shots* switch. It does not call waves.
  **(2) Lane-correct traffic.** The road node is the road's **centreline** and the node graph carries
  nodes for both directions, which is why abandoned cars stood in the middle facing random ways ("some
  flipped 180"). Every traffic car is now offset into the lane to the **right of its own direction of
  travel** (`pos += (cos h, sin h) × kLaneOff`, the same cross-road vector the roadblock row uses), so
  all cars facing one way share a side and the two directions never share a side — real two-way
  traffic. The enable fill, parked cars and roadblocks are untouched (they use real street spots).
  **(3) The roadblock car clears its own props.** At a 3 m standoff a large military vehicle angled
  60° reached its nose back into the barrier row, rested on it, and the solver popped it when the game
  activated the entity near the player ("placed on the concrte barrier … jump when i come close"). The
  car now stands **5.5 m** off the line (`kBlockCarOff`), clear of the row, the cones and its own
  footprint at every angle, and takes its height from the real ground **at the car** (the recall
  path's probe) instead of the node's.
  **(4) Doors wide open.** `openRandomDoor` opens **75 %** of cars (was 15 %) and is **cabin-weighted**
  (8 of 10 picks a door — driver, passenger, both rears — vs 1 of 10 bonnet and 1 of 10 trunk), so the
  street reads as people who left in a hurry. The Vehicle Memory record still restores the one door.
- **The random street scenes get swept too (v3.4)**: the owner's report (2026-12-19) — "there are
  still random events happening like, cop pulled over npc, bikergang, npc walking with dog etc.. we
  already disable pedestrians but is there a way to disable these 'events'?" — root cause: those scenes
  are spawned by the game's own event scripts as **population type 0**, while the Empty Streets sweep
  only removed the game's random types **1–5** (every other type was kept "to spare other mods'
  script-spawned peds"), so the type-0 scenes stood forever. Both references on this build sweep harder
  — leonida removes every ped except type 7 (`zombie.cpp:1518`), Kerosene keeps only yours + type 7 +
  its own spawns (`world.cpp:146`) — so a new **Sweep Random Events** toggle (default on, saved) puts
  DeadCity's ped sweep on that parity rule: remove every ped except yours / DeadCity's / a story
  mission's (type 7). There is **no "disable random events" native** in this SDK (the EVENT namespace is
  only *shocking events* the player reacts to; NativeDB's `SUPRESS_RANDOM_EVENT_THIS_FRAME` /
  `GET_RANDOM_EVENT_FLAG` are *guessed* names not in the SDK), so the sweep is the lever. The vehicles
  a scene left behind stay as loot (the parked-cars rule); switch the toggle off for the old,
  conservative 1–5 filter.
- **The cap counts the living, and the living are always topped up (v3.5)**: the owner's screenshot
  (2026-12-19) showed *Wandering Zombies 13 of 100 · 86 remembered* and *Parked Cars 47 of 100 ·
  111 remembered*, and the owner suspected the memories counted against the max. They never did —
  every cap counts **living** entities only (`aliveZoms()`, `g_cars.size()`, `g_traf.size()`,
  `g_blocks.size()`; the records live in `g_recs` / `g_vrecs`) — but the living count still stalled.
  Two real causes: with Zombie Memory ON there was **no fresh zombie spawner at all** (the tick gated
  the refiller on `!g_zomMemory`), and the discovery gate **self-blocked** — the few zombies trailing
  you on the engine noise keep the area "known", so no fresh knot ever formed; and fresh **vehicle**
  spawns stood aside entirely while any memory of that kind was pending (the v2.5 `vehPending` rule),
  leaving the slow paced recall as the only source. The fix: the zombie refiller now **always runs**
  (memory on or off) and tops the living count up to the cap on the 230–270 m ring; **both** the
  zombies and each vehicle kind **reserve** the slots their in-range memories need (`zomPendingCount`
  / `vehPendingCount` — fresh spawns fill the cap minus the reservation and the recall job claims the
  reserved slots; `kRecallReserve` is 8 per vehicle kind, the zombie reservation is capped at the
  count setting), so the city is always near the cap **and** the specific dead and cars you left
  behind still return to their exact spots when you drive back; and discovery/regrowth now gate on
  **records only**, so trailing zombies no longer suppress them.
- **The owner's tuning + quality-of-life pass (v3.6)**: five changes from the owner's 2026-12-19
  message. (1) **New defaults** — Abandoned Traffic Count **150**, Car Radius **200 m**, Zombie Count
  **150** (Parked Car Count stays 100) — updated in all three places (the global declarations,
  `resetDefaults`, `loadConfig`) plus the registration defaults and every doc. (2) **The master
  switch is no longer persisted** — Dead City always starts DISABLED at every game launch: the
  Kerosene build no longer calls `item_set_saved` on the master (`noteChange` only persists *saved*
  items, so the master is never written to `values.ini` and the restore queue never re-enables it);
  the standalone's `loadConfig` forces `g_masterOn = false` (the `enabled` key is ignored) and
  `saveConfig` no longer writes it. An old `values.ini` carrying `Enable Dead City=1` is simply
  orphaned. (3) **Label renames** — "Car Count" → "**Parked Car Count**" and "Traffic Count" →
  "**Abandoned Traffic Count**" (the owner flagged the confusion; Car Count is the parked, lootable
  cars only, NOT the total). A Kerosene save key is `menu/label`, so renaming orphans those two
  settings' old saved values and the new defaults apply to them. (4) **Faster spawn refills** — the
  owner found the old pace "way to slow" when refilling after a drive: batch sizes went up (cars 6→10,
  traffic 4→8, roadblocks 2→3, zombie and recall jobs 7→12) and the zombie / vehicle-recall job pace
  dropped 0.5 s → 0.25 s. The total refill time is still bounded by the game's per-entity spawn speed
  (ViceHook's spawn task waits on model streaming), but the idle gap between jobs is halved and each
  job covers more. (5) **World restore after disable** — the release was re-verified as a superset of
  leonida's (every one of `holdWorldThisFrame`'s six density natives, `lockTraffic` and
  `holdNoPolice` has its inverse, plus the per-area generator re-enable), and Kerosene's own density
  hold is inert on the owner's machine (its `g_peds`/`g_traffic` default to 4 = "don't call the
  per-frame natives"), so nothing lingers. The remaining emptiness is the game's own slow ambient
  reseed after a long empty period — there is no "restart population" native — so the disable
  notice, both READMEs and the troubleshooting now recommend **loading the last save** as the
  reliable, instant restore (the owner's own suggestion).
- **The spawn stall stops killing the models (v3.7)**: the owner drove 1-2 km away and nothing
  spawned for minutes; `ViceHook.log` showed the cause — `spawnPed: not done after 300 frames`
  repeating from 21:40 on, then `recall: ag_beuz_m_00 refused 3x — memory forgotten` ten times, then
  `waves: spawnPed refused ag_beuz_m_01 (blacklisted)` + `no spawnable zombie model left`. ViceHook's
  `finish()` (spawn.cpp:115-141) returns FALSE both when the game refuses a model (the task completes
  with an error object at +0x20, ~1 frame) and when the spawn system stalls (the task stays running
  past ViceHook's 300-frame `kMaxFrames`, 5-15 s on this build, and the task stays pinned forever).
  DeadCity counted both toward the 3-strike blacklist, so on this build — which stalls constantly
  while driving — every model died on stalls alone within minutes, the recall job consumed its
  memories one by one and the waves gave up. Fix: the new `spawnPedT`/`spawnVehicleT`/`spawnObjectT`
  wrappers (deadcity.cpp, above the model tables) time each call with QueryPerformanceCounter against
  `kStallSec` 4.0 and set `g_spawnStalled` on a slow FALSE; all nine failure branches now skip the
  strike when `g_spawnStalled` (a stall is transient — the model keeps its count, a memory keeps its
  record). The zombie-recall path additionally drops a record whose model is already blacklisted
  before attempting (silently, once) instead of re-failing and re-logging every pass, and its
  "refused 3x" log fires once (`== 3`) instead of on every later failure (`>= 3`). A genuine refusal
  (fast FALSE) still blacklists exactly as before.
- **The smooth-everywhere pass (v3.8)**: four fixes from one v3.7 session (the owner: *"when i enable
  it it should PREFILL the area around the player (250m range or whats set) with cars/zombies roadblock
  etc"*, *"when i drive far away almost nothing spawns anymore"*, *"i see parked cars in extreme LOW
  POLSY - when i hit them they disapear"*, *"is there a way you do only remove TRAFFIC and not PARKED
  CARS from the original game??"*).
  - **The tick was quadratic.** `vehPendingCount()` and the recall-post check called `spotFree()` for
    every in-range record, and `spotFree` called `exists()`/`coords()` for every live car: ~150 records
    × ~300 entities = the `tick took 85..120.6 ms` lines in the owner's 22:16 log (≈8 fps, which itself
    starves the streaming and spawn systems — the other half of "nothing spawns"). Now: a **spot cache**
    (`SpotPt`/`g_spot`, rebuilt from the entity lists at most every `kSpotCacheSec` 0.2 s, appended by
    `spotPush` whenever a batch places or adopts something, `spotInvalidate`d when entities vanish) makes
    every placement probe pure arithmetic; `blockFree` and the tick's record-near tests read the
    records' stored `pos` and never touch a native. `spotFree`/`blockFree` take an **index** to ignore
    instead of a `VRec*`, because the recall batches now work from a **copy** of the record (they wait
    inside a spawn task; a reference into a vector across a WAIT is the dangling-reference class of AV).
  - **The job access violations.** Two `addon local.deadcity faulted in job (access violation)` in that
    log, one 200 ms after the master switch went off: `handBack()`/the culls emptied `g_cars`/`g_blocks`/
    `g_recs`/`g_vrecs` (or deleted the entities) while a job waited inside ViceHook's create task and was
    about to write through `g_blocks.back()` / a `ZRec&`. Fix: `JobGuard`/`jobBusy` (a job announces
    itself; `kJobBusyMax` 20 s lets a wedged job expire rather than freezing the mod), every tick
    **structural** pass skipped while `busy` (prunes, the corpse prune, the car/zombie culls,
    `trafficPass`, `blockPass`, `memoryPass`, `sweepAmbient`, `clearWantPass`), and every clear the menu
    or the restore window asks for goes through `wantClear(bits)` → `clearWantPass()` at the top of the
    tick (before the master-off return), so it lands the frame the worker goes quiet. The 20 s restore
    window re-asks, so a queued clear is never lost.
  - **The low-poly ghosts.** A ViceHook spawn task that times out at 300 frames **completes later**: the
    car appears untracked, never `keepCar`'d, never dressed, half-streamed — and the game's cleanup
    deletes it on contact. Flooding a queue that is already 300 frames deep only makes more of them, so
    the spawn rate is **adaptive** now: a stall sets `g_spawnBackoffUntil` (`kBackoffSec` 4.0) and while
    throttled every batch is one entity and jobs of a kind fall to 1.5 s apart; a success clears it.
    `g_playerSpeed` (one native per `managerPass`) halves the batch and doubles the pace above 20 m/s,
    and a recall job that brought nothing back waits `kRecallIdle` 2 s instead of reposting a full scan
    four times a second.
  - **The enable prefill.** `applyAll()` calls `prefillStart()`; while `g_prefill` the bands start close
    (`placeCar` 25 m..Car Radius, `trafBandLo()` 25 m, roadblocks 40..140 m, zombies across 30..250 m),
    and `managerPass` ends the phase when the three counts are met or after `kPrefillSec` 20 s, after
    which the no-pop-in steady bands (150..200 / 230..270 m) apply again exactly as before. `prefillStop`
    on `handBack`.
  - **Keep Original Parked Cars** (default on): `holdWorld` skips `SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME`
    and `sweepAmbient` **adopts** the game's parked cars in place (≤10 per 2 s pass, inside Car Radius,
    under Parked Car Count): mission entity + `dressCar` + `openRandomDoor` + `Car{adopted=true, m=nullptr}`.
    Adopted cars are never deleted by `clearCars` and never remembered (no model key) — culled = forgotten.
  - Also in this pass: the psychometer corrections log at most once per character per minute (the log
    spam was one line per second); the standalone logs its version at load (`kDeadCityVersion` is now
    the single source for both builds — the addon info, the boot line and the F5 title read it).
- **The async spawn pipeline (v3.9 = 0.3.9)**: the owner's v0.3.8 session (Vodka 0.8.1, ViceHook 0.20.0)
  still showed *"when i enable it should fill the surrounding fully with lot of cars not only 3 or so"*,
  *"when i drive away 2 km nothing is there on the street"*, *"spawns like every few seconds 1 car /
  zombie"*, *"i still see npc walking around that despawn when i get close"*. Root cause: 0.3.8 (and
  earlier) spawned **one entity at a time** through ViceHook's `spawnPed`/`spawnVehicle`/`spawnObject`,
  which **block the calling fiber** in a 300-frame `scriptWait` loop — at the far bands (150–270 m) with
  no preload that burns the full timeout (~5–15 s per car), a timed-out task **completes later** as an
  untracked ghost car, and constantly-running jobs keep `jobBusy()` true (~89% of the time) so the 2 s
  sweep never runs and the NPCs leak. **Fix: Dead City's own async pipeline in `deadcity.cpp`, used by
  BOTH builds.**
  - **Issue path.** The batch fires the game's own create native directly (the sequence ViceHook's
    `spawn.cpp` uses, verified matching on build 1794606036): `engineCall(kCreateObject 0xB5D931480F975EE7 /
    kCreateVehicle 0xE964952958DEF7B3 / kCreatePed 0x84FAC91ED5FE7B56, …)` → pin the task
    (`createPin` via the `kPinRva 0x381A110` strong-resolve) → queue — **no wait**. The model is preloaded
    first (`warmModels`, `REQUEST_MODEL 0x9DB903CF05D701C5` + `HAS_MODEL_LOADED 0x622A2E49ED7C4747`) so the
    create does not stream inline. `spotPush` reserves the spot at **issue** time. An in-flight cap
    (`kCreateMax` 24) is the throughput limiter; the game builds many entities **in parallel**, so the
    enable prefill fills your block in seconds, not minutes.
  - **Collector (tick side, NEVER waits).** `collectCreates()` runs at the top of `deadCityTick` (before
    the `!g_masterOn` return, so it drains while paused too) and reaps every create it issued: read the
    task status byte (`(qword[2]>>16)&0xFF`; 3 = running, 5 = done), on done **unpin** (`kUnpinRva
    0x205D410`) then **adopt** (mission entity, `keepCar`/`keepZom`, dress, count) or **delete** on error;
    tasks over `kLateSec` 20 s move to a late list (`kLateMax` 600, `kLateBackoff` 8) so a wedged task is
    not polled forever. Because jobs no longer wait, `jobBusy()` is rare → the sweep runs → NPCs vanish.
  - **The one WAIT-heavy adoption helper is deferred.** `applyPolicePreset` waits, so the collector cannot
    call it on the UI fiber: `presetLater`/`presetJobFn`/`g_presetQ` queue it onto the worker fiber
    (`postJob` takes a bare `void(*fn)(void*)`, no captures). The deferred preset carries the dress state
    and re-applies `restoreDress` + the open door **after** the model swap. `warmModels` also waits — it
    only ever runs inside a spawn job (worker fiber), never the tick.
  - **Refusal tolerance.** A refusal counts against a model only if something else landed within
    `kRefuseWindow` 5 s (`g_lastGoodSpawn`); a success resets `fails=0`. `decayBlacklist()` every
    `kDecaySec` 10 s drops a blacklisted model 3→2 so it gets another chance (a flood no longer kills all
    three zombie models for the session). On refusal the collector re-inserts the held memory record
    **only** for `CK_ZOM_RECALL` (zrec) and `CK_VEH_RECALL` (vrec); a roadblock's record is **not**
    re-inserted (it is multi-part — re-inserting per refused part would duplicate the landed parts).
  - **Recall records** are dropped at **issue** time (the Pending holds a copy); they are re-inserted on
    refusal (zombie/vehicle only). **Clears do NOT cancel in-flight pendings** (they land and adopt);
    master-off deletes them on landing, shutdown leaves them (pinned, a small leak like ViceHook), init
    clears them.
  - **Sync fallback preserved.** If the pipeline is unusable (build ≠ 1794606036, or a create-native/token
    failure via `createPipeOk`/`g_createBroken`), the batches fall back to the old sync `spawn*T` wrappers
    + inline adoption, exactly as 0.3.8 did.
  - **Type-punning note (a compile trap, fixed).** `Pending::model` is a `Model*` but holds a `ZModel*`
    for the three zombie kinds. `name`/`key` sit at identical offsets in both structs; `fails` is at a
    **different** offset (handled by the kind-aware `failsOf`); `preset` is only read for vehicle kinds.
    All pun boundaries use `reinterpret_cast` (**not** `static_cast` — the types are unrelated).
    `Vehicle` is `typedef Entity Vehicle` (types.h:28), so the `deleteEntity` issues were purely
    const-qualifier (work on a local copy when `p` is `const Pending&`).
  - **Wiring.** `managerPass` counts `pendingCars`/`pendingTraf`/`pendingZoms` in the car/traffic/block/
    zombie job gates and the prefill-done check; `kPrefillSec` 20 → 120 (the async fill is fast but the
    cap must be reachable); `deadCityTick` calls `collectCreates()` + `decayBlacklist()` before the
    `!g_masterOn` return; both init paths (`kerosene_addon_init` + the standalone `DllMain`) clear
    `g_pending`/`g_presetQ`/`g_presetJobPending`. In-flight roadblocks need **no separate count** — a
    block is pushed to `g_blocks` at issue time, so `g_blocks.size()` already counts it; `vissue` does not
    wait, so the `g_blocks.pop_back()` that undoes an un-issued empty roadblock-recall record is safe.
- **The load-safe disable + the traffic-starvation fix (v0.3.10)**: two owner reports on the 0.3.9
  install (Vodka 0.8.1, ViceHook 0.20.0). **(1)** *"when i enable deadCity and disable it and then LOAD
  my last SAVE the game crashes"* — and the owner's controlled test settled the attribution: DeadCity
  enabled → disabled → **load** crashes (`0x80000003` in game script code, a recurring identical stack in
  `crashes.log`), Kerosene **alone** loads fine. The crash window is the **20 s restore window**: the
  disable (`handBack`) arms `g_restoreUntil = now + 20`, and `restorePass` re-asserts `releaseWorld` +
  `policeGive` **every second** while it is armed — the owner's crash landed ~18 s after the disable,
  inside that window, i.e. Dead City was firing world natives **while the game tore the world down to
  load the save**. The create collector (`collectCreates`, which also drains while paused) was the second
  native-calling path. **Fix:** `deadCityTick` now probes `DLC::GET_IS_LOADING_SCREEN_ACTIVE()` ||
  `STREAMING::IS_LOAD_SCENE_ACTIVE()` every frame into `g_loading`; while a transition is in progress it
  returns right after `g_tNow += dt` + `drainMsgs()` — **no `clearWantPass`, no `collectCreates`, no
  `restorePass`, no holds, nothing touches the game's natives** until the world settles. `g_tNow` still
  advances, so no timer pile-up fires the moment the load clears. The transition is logged once
  (`"Dead City: load/transition detected"`), and `handBack` logs the in-flight create count at the moment
  of a disable so the report says what was outstanding. (The late-erase pin "leak" at the collector was
  deliberately **not** changed: unpinning a still-running task is the heap-corruption path ViceHook
  warned about; the leak is bounded by `kLateMax` and, with the transition gate, Dead City never touches
  those handles mid-load.) **(2)** *"it says 0 of 150 abandoned traffic why"* — the log showed 16 creates
  stuck (`"still running after 20 s"`, ×7 traffic ×9 parked) and then **zero** create activity for the
  rest of the session. Root cause: the in-flight cap was `g_pending.size() >= kCreateMax` (24), which
  counts **every** outstanding create including the stuck ones — a batch of stalled parked/zombie creates
  held the cap full for up to `kLateMax` 600 s and **starved every spawn kind** (parked cars still filled
  because *Keep Original Parked Cars* adopts the game's own parked cars in place, costing no create task —
  which is exactly why traffic read 0 while parked read fine). **Fix:** new `activeCreates()` counts only
  the pendings with `lateAt == 0` (actively in flight); `createCapFull()` = `activeCreates() >= kCreateMax
  || g_pending.size() >= kHardCreateMax` (`kCreateMax + 16`, a hard total bound so a drowned create system
  cannot accumulate pendings without limit). A create that goes late is **still watched to the end** (no
  ghost cars) but no longer counts against the cap, so traffic (and every other kind) keeps flowing. All
  eight cap-check sites swapped to `createCapFull()`/`!createCapFull()`. **Diagnostics added:** a throttled
  `"traffic: N alive + N in flight of N (cap N active / N total, max N active)"` line whenever a traffic
  job runs; the sweep log now reports the **found** counts (`"Empty Streets: found N peds / N vehs, removed
  N"`) every 10 s whether or not anything went, so a collection problem is tellable apart from a rule
  problem. Version **0.3.10**; both builds rebuilt clean, `dumpbin /exports` clean, only `DeadCity.asi`
  shipped to the game folders (the standalone stays a release artifact in `output\`).

- **The dynamic-spawn fix + the driving-direction bias (v0.3.11)**: three owner reports on the 0.3.10
  install (Vodka 0.8.1, ViceHook 0.20.0): *"traffic spawns now -> but little SLOW and to close to the
  player -> it should spawn like already 150m or more around the player (maybe you can also focus at the
  driving direction??)"*, *"BUT ONLY AT THE BEGINNING -> when i continue driving further away.. nothing
  spawns again??? there must be an issue, is anything limiting to the first enable area OR failing to
  spawn when some are remembered???"*. **(1) The bands were already correct** — steady-state fresh spawns
  form 150 m+ out (traffic `trafBandLo()` 150 / `trafBandHi()` 180–260, parked cars 150–200 via
  `placeCar`, zombies 230–270 via `zomSpot`/the refiller), and the memory reservation was **not**
  starving spawns (`resCars/resTraf/resBlk` cap at `kRecallReserve` 8). What felt "too close" and "only at
  the beginning" was the **create pipeline jamming**. **(2) The jam, proven from the owner's log:** the
  24-deep enable prefill saturated the game's create system the moment he started driving; ~24 tasks
  stalled and went late after `kLateSec` 20 s, but a late task is only given up after `kLateMax` — **600 s,
  i.e. never in a ~7-min session**. They pinned `g_pending` at the hard total cap (`kHardCreateMax` 40),
  `createCapFull()` stayed true forever, **every batch fell back to sync spawns**, sync also timed out
  (`spawnPed: not done after 300 frames` spam), and the streets drained to 0 for the rest of the session
  (the log's cap line frozen at `0-2 active / 39-40 total`). **Fix, three parts:** `kCreateMax` **24 → 12**
  (halve the concurrency so the prefill no longer floods the system into a stall); `kLateMax` **600 → 75**
  (a stall self-heals ~8× faster instead of lasting the session — the bounded pin leak is accepted, early
  unpin corrupts the heap, so a late task is **never** unpinned); and a **drown gate** — a new global
  `g_lateNow` (refreshed by `collectCreates` each tick) plus `kHardCreateMax` **40 → 48** (now a pure
  safety bound): `createCapFull()` = `activeCreates() >= kCreateMax` **OR `g_lateNow >= kLateBackoff` (8)**
  **OR total >= kHardCreateMax` — once 8 tasks are stalled the create system is not serving, so the mod
  stops issuing into it entirely instead of forcing more creates and hitting the cap. **(3) The driving
  bias (owner's "maybe you can also focus at the driving direction"):** new `ringAngle()` helper — **60%**
  of fresh spawns pick a ring angle in a **~120° cone around the way the player is facing**
  (`facing = 90° + heading`, heading from `myVehicle()` if present else `me()` via
  `ENTITY::GET_ENTITY_HEADING`; GTA heading h is degrees CCW-from-north, forward = (−sin h, cos h) = math
  angle 90°+h, verified against the roadblock code's own convention), the other **40%** stays uniform so
  there is always all-around coverage; **during the enable prefill there is no bias** (`g_prefill` →
  uniform — the prefill fills the whole neighbourhood in every direction). Wired into the four
  fresh-placement ring sites: `roadSpot`, `placeCar` pass 2, `spawnZomBatch` (the refiller — it has its own
  inline ring, not `zomSpot`), and `zomSpot`. **Recall batches are untouched** (they use recorded
  positions — correct by design: the dead and cars return exactly where they fell, not where you are
  facing). No new menu toggle (the bias is mild and always-on, per the owner's framing). Version
  **0.3.11**; both builds rebuilt clean first try, `dumpbin /exports` clean (3 names), both binaries carry
  `0.3.11`; only `DeadCity.asi` shipped to the game folders (the standalone stays a release artifact in
  `output\`). **Deferred (owner: "BUT FIRST FOCUS ON THE SPAWN FIXING"):** the load-save crash — the
  13:07:53 crash happened during **normal driving with no load transition** (same `0x80000003` at
  `larp-image+0x3DDE8AD`, last natives all Kerosene), so the 0.3.10 load gate may not cover this crash
  class; revisit after the spawn fix is verified in game.

- **The fresh reset + the exact hand-back (v0.3.12)**: two owner reports on the 0.3.11 install
  (Vodka 0.8.1, ViceHook 0.20.0): *"enable -> disable -> enable SHOULD RESET EVERYTHING NOTHING
  REMEMBERED NOTHING SPAWNED LIKE A FRESH ENABLE"* and *"WHEN I DISABLE IT TO RESTORE THE ORIGNAL GAME
  STATE EXACTLY AS BEFORE ENABLING THE DEADCITY MOD"* (after a disable he *"CANT USE RYDME AND ALSO NOT
  SCOOTERBROS"* — two terms that stayed unidentified; the fixes below are the two confident ones).
  **(1) The reset bug, root-caused:** `applyAll()` (the re-enable path) did `g_clearWant = 0` — which
  **cancels the clear the disable had queued** (`handBack` → `wantClear`, the v3.8 deferred clear that
  runs when the worker is quiet) — and `g_restoreUntil = 0`, which cancels the restore window's re-clear
  net. So when a disable landed while a spawn job was in flight (the common case: `jobBusy()` is true
  most of the time because the sync `spawn*T` wrappers wait between frames), the queued clear was thrown
  away, the previous session's spawns **and** its memories survived the re-enable, the counts read as
  met, and no fresh prefill ran. **Fix — a `g_resetPending` gate:** `applyAll()` now computes `dirty`
  (any spawn list, either memory store, or `g_clearWant` non-empty); if dirty it queues
  `wantClear(kClearAll)` (`clearZoms` in the mask clears both memory stores), sets `g_resetPending` +
  `g_resetAt`, and **skips `prefillStart()`**; if not dirty it clears the flag. The tick (right after
  `clearWantPass`) completes the reset once `spawnsEmpty()` (all four spawn lists + `g_recs` + `g_vrecs`
  empty) **and** the async create queue has drained (`g_pending.empty()`, with a `kResetMax` 30 s safety
  valve so a create that never lands cannot block the reset forever) — then `prefillStart()`. While
  `g_resetPending`: `managerPass` is gated (no spawning / recall / waves into a half-cleared city), the
  collector **deletes** landing creates instead of adopting them, parked-car adoption in `sweepAmbient`
  is gated (it would re-fill `g_cars` and stall `spawnsEmpty()`), and `shotCheck`'s `maybeWave` is
  gated. `handBack`, init and shutdown all clear `g_resetPending`. **(2) The adopted-car leak:** *Keep
  Original Parked Cars* ADOPTS the game's own parked cars — `keepCar` makes them mission entities with
  the engine and both fire types off, `dressCar` damages them, `openRandomDoor` flings a door open — and
  "releasing" one (`clearCars`, the distance cull, the toggle-off path, shutdown) used to just FORGET
  it, so all of that stuck around forever after the mod was disabled (the game could no longer take the
  car back, and it was never repaired). **Fix — a `releaseAdopted(v, openDoor)` helper** reverts it
  everywhere a car is handed back: `SET_VEHICLE_DOOR_SHUT` (the flung door), `SET_VEHICLE_FIXED` (the
  dress damage), the engine / petrol-tank fires re-enabled, and `SET_ENTITY_AS_MISSION_ENTITY(v, FALSE,
  FALSE)` (no delete — the game simply owns it again, left where it stands). The engine is left off (a
  parked car's engine is off). All four release sites (clear / cull / toggle-off / shutdown) call it.
  Version **0.3.12**; both builds rebuilt clean first try, `dumpbin /exports` clean (3 names), both
  binaries carry `0.3.12` and the new reset strings; only `DeadCity.asi` shipped to the game folders
  (`G:\Vodka-v0.8.1\mods\`, `G:\Larp-v1.4-rc.2-windows\mods\`), the standalone stays a release artifact
  in `output\`. **Not fixed this round (owner deferred):** the spawn throughput — the async pipeline IS
  active but the game's own create system still stalls under load (creates go "late", the drown gate
  stops issuing, traffic reads 14→8 alive of 150); that is game-side, not a Dead City bug.
- **The load-safe disable + the spawn throttle (v0.3.13)**: two owner reports on the 0.3.11/0.3.12
  install (Vodka 0.8.1, ViceHook 0.20.0): *"LOADING A SAVE GAME AFTER ENABLE/DISABLE THE DEADCITY MOD
  IT CRASHES ... WITHOUT IT WORKS"* (the A/B test: DeadCity loaded but DISABLED still crashed on load;
  remove `DeadCity.asi` and loads work) and *"when i drive like 2 kilometers away nothing spawns
  again"*. **(1) The crash, root-caused:** `ViceHook-crash.txt` (2026-12-20) caught the exact sequence
  — a world-release burst (`SET_ALL_VEHICLE_GENERATORS_ACTIVE`, `ENABLE_AMBIENT_ROAD_POPULATION`,
  `SET_RANDOM_TRAINS/BOATS` = `releaseWorld` + `policeGive`) then the load-gate probes then an
  `0x80000003` assert in game script code. The mechanism: the 20 s restore window (`handBack` arms
  `g_restoreUntil = now + 20`, `restorePass` re-fires `releaseWorld` + `policeGive` every second) races
  the save-load world teardown — teardown can start before the loading screen appears, so the v0.3.10
  load gate misses it and the release natives fire into a dying world. "Crashes even when disabled" =
  the master is off but the restore window is still active. **Fix, two layers:** (a) an **idle
  early-return** at the top of `deadCityTick` — `if (!g_masterOn && g_pending.empty() &&
  g_restoreUntil <= g_tNow && g_clearWant == 0) { drainMsgs(); return; }` — so a disabled-and-idle Dead
  City calls **zero** game natives (`drainMsgs` only reaches the Kerosene/ViceHook log, never the game);
  (b) `restorePass` **no longer re-fires `releaseWorld`** (it keeps `policeGive` — player-scoped, safe —
  and the straggler `wantClear` net), so the world/generator native burst no longer fires per-second in
  the post-disable window; `handBack`'s one-shot `releaseWorld` stays. Traffic re-populates from the
  one-shot release + the game's own reseeding, and loading a save restores the world outright. **(2) The
  spawn stall, root-caused:** a burst of creates all stalled at once the moment the owner started driving
  (the game's create system competes with road streaming for the same frames), every one went late past
  `kLateSec` 20 s, and the v0.3.11 **hard** drown gate (`g_lateNow >= kLateBackoff` 8 = issue NOTHING)
  silenced the whole pipeline for `kLateMax` 75 s — repeat. **Fix — the drown gate is a throttle:** new
  `kTrickleMax` 3; `createCapFull()` now uses `cap = (g_lateNow >= kLateBackoff) ? kTrickleMax :
  kCreateMax`, so a late list throttles issuance down to a trickle (the game keeps being fed a few
  creates at a time and recovers the moment the player eases off) and only a deep-drown list
  (`g_lateNow >= kLateBackoff * 3` = 24) stops issuing entirely. **(3) The bands moved in toward ~100 m
  (owner: *"it says 40 but i cant see them ... it should SPAWN 100M AWAY"*):** the steady zombie ring
  (`spawnZomBatch`) and the discovery / regrowth knots (`memoryPass`) moved from 230-270 m to **100-150
  m** — out at 250 m the ped models never streamed while driving (the peds counted but stayed invisible)
  and the creates stalled; 100-150 m is far enough that nothing pops in at the player's feet (the v0.3.11
  forward ring bias keeps them ahead) yet close enough to load and be seen. The traffic inner edge
  (`trafBandLo`) moved 150 → **120 m** for the same reason (models stream better up close). The parked
  (150-200) and roadblock (150-200) bands are unchanged. The memory radii (`kRecSleepR` 330 /
  `kRecWakeR` 280 / `kDiscoverR` 280 / `kRecPopR` 80) still bound a 100-150 m ring, and the v3.5 fix
  means living zombies no longer suppress discovery, so the move is safe. Version **0.3.13**; both builds
  rebuilt clean first try, `dumpbin /exports` clean (3 names), both binaries carry `0.3.13`; only
  `DeadCity.asi` shipped to the game folders (`G:\Vodka-v0.8.1\mods\`,
  `G:\Larp-v1.4-rc.2-windows\mods\`), the standalone stays a release artifact in `output\`.

- **The per-script ped-ownership cap (v0.3.14)**: the owner's 0.3.13 session — *"now it crashed short
  after enabling, maybe to much / fast spawn at the beginning? check logs i thknk its just because to
  much zombies spawning at once"*. The logs proved it and ViceHook 0.27.0 named it: the create
  refusals decode to **"this script already owns 143 peds, the most the game lets one script own"**
  (then 148). GTA VI stops a **single script** at the peds it owns as mission entities — ViceHook's own
  SDK (`main.h`) documents the stop at ~120 owned peds / 98 vehicles on this build (300+/180 only after
  releasing with `SET_PED_AS_NO_LONGER_NEEDED`) — and Dead City issues **every** create from one script
  thread (the worker fiber), so that per-thread cap is the binding limit. The owner's Zombie Count of
  150 (+ up to 25 corpses) sits past it.
  - **What 0.3.13 did wrong:** the creates were refused at the cap, and the collector counted every
    refusal against the model (`noteFail` → 3-strike blacklist). `noteFail`'s congestion window
    (`kRefuseWindow` 5 s since the last good spawn) does **not** cover this — something else (a car) is
    always landing during the enable prefill, so the window keeps refreshing and the refusals look like
    the model's own problem. All **three** zombie models were blacklisted within ~20 s and the recall
    path discarded the memories ("recall: ag_beuz_* refused 3x — memory forgotten"). Two crashes
    (`0x80000003` at the same `larp-image` offset) landed at **123** and **148** owned mission peds,
    both minutes into the enable fill with 100 mission vehicles — the crash class tracks the owned-ped
    count, and the ped pool was **not** full at crash (207/600), so ownership — not the pool — is the
    limit. Slowing the enable burst alone was not enough (the 14:14 crash was at 2m21s with 123 peds):
    the **total** had to be capped.
  - **The fix:** new `kPedOwnBudget` **110** and `ownedPeds()` (= `aliveZoms() + g_zomsDown +
    pendingZoms()` — living + corpses + creates still in flight; pure list arithmetic, no natives, safe
    on the hot path; a forward declaration sits above the collector because it reads `ownedPeds()`).
    110 sits comfortably under the documented ~120 stop and the observed ~123 crash. **Every** zombie
    spawn path checks it before issuing: `spawnZomBatch` / `spawnWaveBatch` (outer + inner crowd loops)
    and `recallBatch`'s cap check all gained `ownedPeds() < kPedOwnBudget` (in-flight creates count
    because they become owned peds the moment they land, so no double-count is needed). A refusal while
    the script is near the budget (`ownedPeds() >= kPedOwnBudget - 8`) is **the game's cap, not the
    model's**: the collector's refusal branch skips `noteFail` for the three ped kinds (`pedCap`), and
    the three synchronous `spawnPedT` fallbacks (fresh / wave / recall) only count `m->fails` when
    `ownedPeds() < kPedOwnBudget - 8`. The async recall path already re-inserts its record on a refusal
    (`g_recs.push_back(p.zrec)`), so a memory is never lost to a capacity refusal — it is kept for a
    later pass. The Zombie Count setting still caps the **living** count; this caps what the one script
    may own, so the status can read *110 of 150* — the game's limit, documented as a known limitation.
    110 is still far beyond what a zombie game needs (leonida-undead runs 16, Kerosene's Zombie Mode 40).
  - **Not pursued:** raising the cap by releasing ownership (`SET_PED_AS_NO_LONGER_NEEDED`, which the
    ViceHook docs say lifts it to 300+) — its interaction with mission-entity status is unproven and
    risky; the budget is the safe, sufficient fix. Spreading creates across multiple script threads was
    also considered and rejected as too large a change for the benefit.
  - Version **0.3.14**; both builds rebuilt clean first try, `dumpbin /exports` clean (3 names on the
    addon, none on the standalone), both binaries carry `0.3.14`; only `DeadCity.asi` shipped to the
    game folders (`G:\Vodka-v0.8.1\mods\`, `G:\Larp-v1.4-rc.2-windows\mods\`), the standalone stays a
    release artifact in `output\`.

- **The ped-ownership leak, the proactive throttle, noise-spawned waves (v0.3.15)**: the owner's
  0.3.14 session — *"ok it gezs better no crash.. but now he stuck in loading screen after
  enable/disable deadcity.. but no crash"*, *"traffic says always 0 only parked cars"*, *"whe i drive
  away some cars spawn but like 10m in front of my while driving and i hit the car/roadblock because of
  this"*, *"NO ZOMBIES I SEE 0 ZOMBIES WHEN I DRIVE AWAY MAKE DURE THEY DO NOT SPAWN IN WATER"* and
  *"MAKE SURR WHEN THR PKAYER MAKES NOISE LIKE SHOOTING HONK DRIVING, SPAWN ZOMBIES OUT OF SIGHT AND
  THEY SHOUKD MOVE TOWARDS THE SOUND LOCATION"*. Five fixes, all in `src/deadcity.cpp`:
  - **"0 zombies when I drive away" — the owned-ped estimate was UNDERCOUNTING (root cause).** 0.3.14's
    `ownedPeds()` = `aliveZoms() + g_zomsDown + pendingZoms()` trusted `g_zoms` to hold every owned ped,
    but both cull paths (the v2.4 memory cull and the legacy distance cull) **erased the ped from
    `g_zoms` without calling `deleteEntity`** — a zombie that slept into a memory record or was culled by
    distance stayed owned by the script forever while the estimate no longer saw it. The estimate ran
    ~40 low, the game hit its real cap anyway (ViceHook 0.27.0's *"this script already owns 148 peds"*),
    the refusals were misread as model failures and all three zombie models were blacklisted — the horde
    drained to **0**. **Fix:** both cull paths now `deleteEntity(was)` before the erase (the memory
    respawns a fresh ped at the recorded spot on recall, so memory and the ownership count agree), and
    `kPedOwnBudget` drops **110 → 96** for margin under the ~120 stop / ~123 crash.
  - **Cars popping in ~10 m in front while driving — a landing-distance guard.** A fresh vehicle is
    issued 120 m+ out, but its create task streams for seconds while the player (biased *forward* by
    v0.3.11's ring bias) closes the gap, so it landed on top of him. **Fix:** the collector deletes a
    fresh `CK_CAR_FRESH` / `CK_TRAF_FRESH` that lands inside the player's runway
    (`8 + g_playerSpeed * 2` m) instead of adopting it; the batch re-issues later. Recalls and roadblocks
    keep their own spot logic (a recall lands where you drove back to — that is the memory; a roadblock
    stands where it was built).
  - **Zombies spawning in water.** The steady zombie refiller (`spawnZomBatch`'s inline ring) now
    rejects water with `!inWater(x, y, gz)` like every other placement (`zomSpot` already did) — no more
    dead standing on the sea surface.
  - **Noise now SPAWNS the dead, not just steers them** (the owner's explicit ask). Gunshots
    (`shotCheck`) and detection already called `maybeWave`; the **horn** (`hornPass`) and the **engine**
    (`enginePass`) now call it too — gated on `g_wavesOn && !g_resetPending`, and the **global** Wave
    Cooldown (default 20 s, all sources share `g_nextWave`) throttles it whatever the source, so driving
    or honking cannot flood. A wave spawns fresh dead out of sight (55–110 m, mostly behind) that run to
    the sound location. The stale "does not call Dynamic Waves" comments (the `kHorn` constant, the
    `onWaves` notify, both UI descriptions) were corrected to match.
  - **The spawn throttle is PROACTIVE (the loading-screen hang fix).** The v0.3.13 drown gate was
    reactive: `createCapFull()` only dropped to a trickle once `kLateBackoff` (8) creates had *already*
    stalled and pinned. The 0.3.14 log showed **14** late/pinned creates piled up before it reacted —
    and a save-load landing on that pile could catch the game's loader on create tasks that never
    complete, so the world never settled (**stuck on the loading screen, no crash**; the owner's log
    ends on `load/transition detected - going silent` with the world never settling). **Fix:** the
    trickle trigger is now `g_lateNow >= 1` — the moment even ONE create goes late, issuance drops to
    `kTrickleMax` (3) instead of waiting for eight, so the pile stays small; the enable prefill is
    unaffected (its creates complete in frames while standing still, so nothing goes late and the cap
    stays `kCreateMax`). The mod already issues nothing during a load/transition (v0.3.10's `g_loading`
    gate). **Honest status: improved, needs owner verification** — the remaining suspect if a load still
    hangs is how ViceHook pins those create tasks across a world teardown, which is outside this mod.
  - **Zombie rates are relative weights, normalised internally.** `pickZom()` already summed the three
    weights and rolled inside the total, so the rates never had to add up to 100 — the picker was NOT
    rewritten, only documented. Defaults changed **40/40/20 → 50/50/5** (the fat `ag_beuz_m_01` kept
    rare) in `g_zomRate` init, `resetDefaults`, the Kerosene `regSaved` defaults + descriptions, the
    standalone `iniGet` defaults and the F5 `nit` descriptions; the descriptions now say "relative
    weights, normalised internally to 100%, so any values you type work" (50/50/5 rolls ~48/48/5 %,
    70/80/30 rolls ~39/44/17 %). The owner's saved `values.ini` overrides the new defaults — press
    **Reset Dead City Settings** (or delete `mods\Kerosene\addons\local.deadcity\`) once to pick them up.
  - Version **0.3.15** (`kDeadCityVersion`); both builds rebuilt clean first try, `dumpbin /exports`
    clean (3 names on the addon, none on the standalone), both binaries carry `0.3.15` and no stale
    `0.3.14`; only `DeadCity.asi` shipped to the game folders (`G:\Vodka-v0.8.1\mods\`,
    `G:\Larp-v1.4-rc.2-windows\mods\`), the standalone stays a release artifact in `output\`. All copies
    MD5-verified identical.
- **The 500 m earshot, silent waves, regrowth on by default (v0.3.16)**: the owner's 0.3.15 session —
  *"okok its getting better !!! now pls increasr shoot honk zombie hear range to like 500m so it detects
  more or less all arpund and remove the message fully 'The dead are cpming' after i shoot / dynamic
  wave, and enable zombie regrow slso by default"*. Three tuning changes, all in `src/deadcity.cpp`:
  - **Noise Radius 250 → 500 m** (slider max 300 → 500): the gunshot **and** horn earshot (both read
    `g_noiseRadius`), so a sound anywhere around the player already draws the dead. The engine (180 m)
    and running (100 m) radii are unchanged — the owner asked only for shoot/honk — and the volume
    ladder keeps its order (run < engine < shot/horn). Defaults changed in the `g_noiseRadius` init,
    `resetDefaults`, the Kerosene `regSaved` default + range + description, the standalone `iniGet`
    default and the F5 `nit` range + description. **Gotcha:** a 0.3.15 "Reset Dead City Settings" press
    persisted Noise Radius = 250 into `values.ini` (the reset pushes defaults through `item_set_int`,
    which persists), so the 500 default needs another Reset (or the slider) after the update.
  - **The "Dead City: the dead are coming" corner notify is REMOVED** from `maybeWave` — waves still
    spawn and still run at the noise (gunshot / horn / engine / a spot), silently. The stale
    "announces each wave" wording in both UI descriptions and the dynamic-waves section comment was
    corrected to match.
  - **Zombie Regrowth starts ON** (was opt-in): the `g_zomRegrow` default flipped false → true in the
    global init, `resetDefaults`, the Kerosene `regFeat` registration default + description, the
    standalone `iniGet` default and the F5 `tog` description; the Reset button and master-switch
    descriptions no longer list regrowth among the features that come back off. The `onEffectsOff`
    line (`g_zomRegrow = false`) is deliberately UNCHANGED — that is the explicit "Turn Everything
    Off" action, not a default.
  - **Stale-description sweep found on the way:** three menu/comment strings still quoted the old
    230-270 m zombie ring (v0.3.13 moved it to 100-150 m): the Zombie Memory description, the prefill
    comments and the refiller comment — corrected to 100-150 m in the same build (both builds rebuilt
    after the string fixes so the shipped binaries carry the corrected text).
  - Version **0.3.16** (`kDeadCityVersion`); both builds rebuilt clean, `dumpbin /exports` clean
    (3 names on the addon, none on the standalone), both binaries carry `0.3.16`, no stale `0.3.15`
    and no "the dead are coming" string; only `DeadCity.asi` shipped to the game folders
    (`G:\Vodka-v0.8.1\mods\`, `G:\Larp-v1.4-rc.2-windows\mods\`), the standalone stays a release
    artifact in `output\`. All copies MD5-verified identical.

- **The vehicle-ownership budget, the landing overlap check, the wider bands (v0.3.17)**: the owner's
  0.3.16 session — *"when dead city is enabled loading a game crashed again, some cars sometimes spawn
  inside cars glitching them, and increase the range so roadblocks and cars spawn further away and never
  like 10m in front, BUT WITH EXCEPTION FOR INITIAL ENABLE THERE THEY CAN SPAWN CLOSE"*. Four changes,
  all in `src/deadcity.cpp`:
  - **The vehicle-ownership budget (`kVehOwnBudget` 90)** — the vehicle twin of the 0.3.15 ped leak.
    The 0.3.16 log caught the refusal: *"spawnVehicle: refused: this script already owns 98/100
    vehicles, the most the game lets one script own"* — parked cars + traffic + roadblock cars + the
    ADOPTED parked cars + recalls all compete for one script's ~98-vehicle allowance, and past it every
    create is refused while the sync fallbacks burn 300 frames per refusal. Worse, the refusals were
    counted as MODEL failures (the log blacklisted a recalled car: *"vehicle recall: spawnVehicle
    refused asterope2 (blacklisted)"* right after the cap refusal). New `ownedVehicles()` (= `g_cars` +
    `g_traf` + blocks-with-live-car + in-flight vehicle creates; pure list arithmetic, hot-path safe)
    caps the total at 90: every vehicle batch checks it before issuing (`spawnCarBatch`,
    `spawnTrafficBatch`, `spawnBlockBatch`, `vehRecallBatch`), and a refusal near the budget
    (`ownedVehicles() >= kVehOwnBudget - 8`) is the GAME'S cap, not the model's — the collector skips
    `noteFail` for the five vehicle kinds (`vehCap`, mirroring the ped side's `pedCap`) and every sync
    fallback's blacklist site gained the same guard (`recallCar`, `recallBlock` ×2, the fresh/traffic
    batches). The 90 sits under the documented ~98 stop with margin, like the ped side's 96.
  - **The landing overlap check** — the owner's *"some cars sometimes spawn inside cars glitching
    them, add a check befor spawn"*. The issue-time `spotFree` spacing check only knows Dead City's own
    entities and the spot cache — the game's own cars (unadopted parked, released adopted) and anything
    that moved onto a reserved spot while the create streamed are invisible to it, and a car that lands
    inside another one bursts them apart through the physics solver. The collector now re-checks every
    landed VEHICLE against the game's real nearby list (`nearPoint(lc, kSpotGap, false, true).vehs`,
    the leonida item-set pattern): another vehicle within `kSpotGap` of the landing point (other than
    the one that just landed) means the landing goes — a fresh car is deleted (its batch re-issues), a
    `CK_VEH_RECALL` record is re-inserted for a later pass. Props and zombies are not checked (the owner
    asked about cars; a prop brushing a car is cosmetic). The traffic lane-offset re-check happens
    after its 2 m shift too, so a car shifted into a neighbour's spot is caught at issue time as well.
  - **The bands moved out** — parked cars 150..200 → **180..230** (`placeCar`: `bandLo` min(180,
    bandHi·0.75), `bandHi` min(230, Car Radius·2)), roadblocks 150..200 → **180..230**
    (`kBlockSpawnLo/Hi`), traffic inner edge 120 → **150** (`trafBandLo` steady; the outer edge stays
    the Traffic Range setting, 180/200/260). The enable prefill keeps its close bands (cars/traffic
    from 25 m, roadblocks 40..140 m, zombies across 30..250 m) — the owner's explicit exception — and
    the runway guard (`8 + speed·2` m) now SPARES the prefill (`!g_prefill &&`), so the enable fill can
    still spawn close while steady-state spawns never land in the player's runway.
  - **Crash hardening (the load-save class)** — the 0.3.16 crash (`0x80000003` at
    `larp-image+0x3DDE8AD`, the same recurring game-script assert as items 48/53/55) landed with NO
    `load/transition detected` line: a save/load tears the world down BEFORE the loading screen
    appears, so the v0.3.10 probe can miss that window and Dead City's natives fire into a dying world.
    The player ped is now the SECOND transition signal: `!exists(me())` (the same proven-safe pattern
    every spawn batch uses) sets `g_pedGone`, the transition is logged once (*"Dead City: player ped
    gone - world not settled, going silent"*), and `deadCityTick` returns right after `g_tNow += dt` +
    `drainMsgs()` while `g_loading || pedGone` — no `clearWantPass`, no collector, no restore window,
    no holds: nothing touches the game's natives until the world settles. `g_tNow` still advances, so
    no timer pile-up fires when it settles. **Attribution is still unproven** (the log tail shows
    normal driving — either teardown raced ahead of the loading screen or the owner's description
    differs from the log), so this is hardening, not a confirmed fix; the A/B rename test
    (`DeadCity.asi` → `DeadCity.asi.off`) is still owed by the owner.
  - Version **0.3.17** (`kDeadCityVersion`); both builds rebuilt clean, `dumpbin /exports` clean
    (3 names on the addon, none on the standalone), both binaries carry `0.3.17`; only `DeadCity.asi`
    shipped to the game folders (`G:\Vodka-v0.8.1\mods\`, `G:\Larp-v1.4-rc.2-windows\mods\`), the
    standalone stays a release artifact in `output\`. All copies MD5-verified identical.

- **The world-restore fix, the zombie ejection, the speed-scaled forward ring (v0.3.18)** — the owner's
  three asks from the 0.3.17 session: *"when i disable the mod and enable it and disable it and play or
  load a save game no traffic no npc walking around only saw a police car so there needs to be a flag
  reset on disable"*, *"i saw zombies driving cars ... not allow zombies driving a car but they should
  still be able to drag the player out of the car"*, and *"try based on player speed and driving
  direction - detect and spawn more in front of him, maybe put the spawn range circle center forward
  based on the speed"*.
  - **World restore (the empty-world-after-load fix).** `holdRoadPopulation` disabled the vehicle
    generators in a 2000 m box around the player's position **every second** — so driving a few km and
    then disabling left the whole driven path's generators disabled, because the one-shot release at
    disable only re-enabled the box around the disable point. New `g_holdBoxes` (a `HoldBox` list, capped
    at 128, near-duplicates within 60 m skipped, cleared on the next `applyAll`) records every box, and
    `releaseWorld` re-enables **all** of them (re-enabling an already-active generator is a harmless
    no-op). On top of that a save load can leave the ambient-population state stuck, so a load **watcher**
    arms a one-shot: when a load is observed (`g_loadSeen`) and the world has **settled** for 3 s,
    `postLoadReleasePass` re-asserts `releaseWorld` + `policeGive` **exactly once** (`g_loadReleaseDone`).
    This is the SAME single release `handBack` fires on every disable — just fired later, after the world
    has verifiably settled — NOT the per-second burst that raced load teardowns in v0.3.13 (the
    0x80000003 crash class). The idle early-return path (v0.3.13, zero natives while disabled and idle)
    now runs a throttled (0.5 s) load watcher that only **READS** the two probe natives
    (`DLC::GET_IS_LOADING_SCREEN_ACTIVE`, `STREAMING::IS_LOAD_SCENE_ACTIVE`) and the player-ped existence
    — reads are safe, writes are not. The watcher globals reset in `applyAll` (fresh session), `handBack`
    (a disable is not a load — but `g_holdBoxes` is KEPT, since the post-load release re-enables those
    boxes) and `kerosene_addon_init` (a re-init starts clean).
  - **Zombie ejection (owner: "i saw zombies driving cars").** The game's ambient AI — and Dead City's own
    `TASK_WANDER_STANDARD` / `TASK_GO_TO_COORD_ANY_MEANS` tasks — can seat an ambient-model zombie ped in a
    car. `zomPass` (0.5 s) now ejects any riding zombie: `PED::GET_VEHICLE_PED_IS_USING` (the same verified
    native `myVehicle()` uses, deadcity.cpp:817) non-zero → `TASK::TASK_LEAVE_ANY_VEHICLE` (corroborated,
    natives.h:6398). Ejection is from ANY vehicle including the player's — the owner's drag-out is an
    attack from OUTSIDE, never riding. The zombie's own task is re-issued later in the same pass (0.5–2 s),
    overriding an ambient re-entry; if it climbs back in, the next pass ejects it again. `SET_PED_CONFIG_FLAG`
    was deliberately NOT used (flag ids unverified on VI — item 38's lesson: documented ≠ proven). Leonida
    has no ejection pattern (its empty world has no cars); DeadCity's abandoned traffic is what lets the
    game's ambient AI seat zombie peds.
  - **Speed-scaled forward ring (owner: "put the spawn range circle center forward based on the speed").**
    `ringAngle` now takes an out-param `shift` and writes `min(g_playerSpeed * 1.6, 110)` for the **biased
    60%** picks (0 for the uniform 40%, the prefill and standing still); new `ringCenter(c, shift)` shifts
    the ring's centre forward along the facing. Wired into the **four** fresh-placement ring sites:
    `roadSpot` (traffic + roadblocks), `placeCar`'s pass-2 bare-ground fallback, `spawnZomBatch`'s inline
    ring (the refiller) and `zomSpot` (discovery / regrowth / enable-fill knots). The shift applies ONLY to
    the biased picks, so the no-pop-in band holds for every spawn (a biased pick at the cone edge is
    `sqrt(d² + shift² + shift·d)` from the player, ≥ d ≥ lo). Recall batches (recorded positions) and the
    prefill (uniform, `g_prefill` → shift 0) are untouched.
  - Version **0.3.18** (`kDeadCityVersion`); both builds rebuilt clean, `dumpbin /exports` clean
    (3 names on the addon, none on the standalone), both binaries carry `0.3.18` and the new
    `load settled - world release re-asserted` string; only `DeadCity.asi` shipped to the game folders
    (`G:\Vodka-v0.8.1\mods\`, `G:\Larp-v1.4-rc.2-windows\mods\`), the standalone stays a release artifact
    in `output\`. All copies MD5-verified identical.

- **Roadblock props remember their rotation + sit flat on the road (v0.3.19)** — the owner's two asks:
  *"store the rotation pos when respawning them after player revisits"* and *"some float tiny bit above
  the road ... spawn them directly without offset (think cars have a height offset)"*.
  - **Prop rotation memory.** `VRec` (the vehicle-memory record) already stored `propPos[6]` /
    `propModel[6]` for a roadblock's props but not their rotation. New `Vector3 propRot[6]`;
    `rememberBlock` now reads `ENTITY::GET_ENTITY_ROTATION(b.props[k], 2)` per prop. On recall the
    rotation is written back with `ENTITY::SET_ENTITY_ROTATION(e, rot, 2, TRUE)` — the SAME matched
    GET/SET pair ViceHook's own `flipVehicle` menu uses on this build (units param `2` on both sides),
    so the units cancel and the round-trip is exact. This sidesteps the item-15 "rotation units are
    runtime-learned" trap entirely: that trap was about *deriving* a rotation from a heading, and this
    is a pure round-trip of a value the game itself reported. Only *recalled* props get their saved
    rotation back — fresh roadblocks are still spawned un-rotated (the barrier row spans the road, the
    car does the angling) — so a roadblock the player knocked over comes back the way they left it.
    Both recall paths are covered: the async path carries the rotation on a new `Pending.propRot` field
    (set in `vehRecallBatch`, applied in `adoptBlockRecallProp` behind an `exists()` guard, since
    `adoptPropInto` deletes a prop when the row is full and the local handle stays non-zero); the sync
    fallback applies it right after `placeProp` in `recallBlock`.
  - **Props sit flat on the road.** `propSpot` used to place a fresh prop at `gz + 0.05` above the
    probed collision ground — and a dormant prop spawned far from the player is never simulated down
    onto the tarmac, so the whole barrier row hovered a few centimetres. Props are placement objects
    with a bottom pivot, so the origin now goes exactly ON the collision ground (`out.z = gz`, no
    lift). Cars keep `kSpawnLift` (0.6 m) because they are meant to drop and settle under physics; a
    barrier is not. (Recalled props already used their recorded position with no snap, so they were
    never affected by the offset.)
  - Version **0.3.19** (`kDeadCityVersion`); both builds rebuilt clean, `dumpbin /exports` clean
    (3 names on the addon, none on the standalone), both binaries carry `0.3.19`; only `DeadCity.asi`
    shipped to the game folders (`G:\Vodka-v0.8.1\mods\`, `G:\Larp-v1.4-rc.2-windows\mods\`), the
    standalone stays a release artifact in `output\`. All copies MD5-verified identical.

- **The standalone menu key is rebindable (v0.3.20)** — owner, 2026-12-22: *"can you add a .ini near
  the .asi file (standalone version) to rebind F5 to like F3"*. `DeadCity.ini` — already the
  standalone's settings file beside the `.asi` — gains a `menukey=` entry:
  - **Parsing.** New `parseMenuKey` (standalone section, above `dcStandaloneBootLine`) accepts
    `F1`–`F12` by name, the common keys `INSERT`/`DELETE`/`HOME`/`END`/`PAGEUP`/`PAGEDOWN`/
    `BACKSPACE`/`SPACE`/`TAB`/`ENTER` (short forms `INS`/`DEL`/`PGUP`/`PGDN`/`BKSP`), or a raw
    virtual-key code in decimal or `0x` hex (8–254) via `wcstoul` base 0. Case-insensitive,
    whitespace-trimmed. An unknown value logs once and falls back to `F5` — never a broken mod.
  - **Wiring.** `g_menuKey` / `g_menuKeyName` (standalone-only globals); `loadConfig` reads
    `menukey=` (default `F5`); `handleKeys` compares against `g_menuKey` instead of `VK_F5`;
    `dcStandaloneBootLine`, the menu's close hint and the nav hint all display `g_menuKeyName`;
    `saveConfig` writes the entry back canonically through a new `iniSetStr` helper, so an edited
    value normalises itself on the first settings save.
  - **Scope.** Standalone only — the Kerosene build's menu key is Kerosene's own (`F4`); no Kerosene
    page row (the ini is the standalone's user surface, and a menu row would need a key-capture UI).
  - Version **0.3.20** (`kDeadCityVersion`); both builds rebuilt clean, `dumpbin /exports` clean
    (3 names on the addon, none on the standalone), both binaries carry `0.3.20`; `DeadCity.asi`
    shipped to all three game folders (`G:\Vodka-v0.8.1\mods\`, `G:\Larp-v1.4-rc.2-windows\mods\`,
    `G:\Vodka-v0.9.0-rc4\mods\`), the standalone stays a release artifact in `output\`. All copies
    MD5-verified identical.

- **Roadblock props land ON the road (v0.3.21)** — owner, 2026-12-22: *"make sure you place the
  concrete / barrels etc AT THE ROAD NOT IN THE AIR … currently almost ALL concrete barriers are
  like 1m in the air"* + *"trigger a physics trigger so they fall down via gravity"*.
  - **Root cause.** `propSpot`'s 3 m sanity band was REJECTING a correct ground probe whenever the
    road node's z was stale: `groundZ` found the real tarmac, `fabsf(gz - at.z) < 3.f` failed
    against the stale node, and the prop fell back to `node.z` — which sits ~1 m above the road on
    those nodes — and a dormant prop spawned far out is never simulated down (the v0.3.19 comment
    says exactly this), so the whole row hovered. Cars were unaffected because `roadSpot` runs them
    through `surfaceZ` (15 m band) and cars have gravity.
  - **Fix, two layers.** (1) `propSpot` now probes from `at.z + 5.f` and uses the same generous
    **15 m band** `surfaceZ` uses, so a correct probe always beats a stale node — at every prop
    placement (sync `spawnProp` and the async issue path, which ground-snaps at ISSUE time since
    v0.3.9). (2) Every spawned prop is now a **physics object with gravity**: `placeProp` (sync
    fresh + sync recall) and `adoptPropInto` (async fresh + async recall, via the collector) both
    set `SET_ENTITY_DYNAMIC(e, TRUE)` + `SET_ENTITY_HAS_GRAVITY(e, TRUE)` — both natives verified
    present for build 1794606036 in the ScriptHook VI NativeDB — so anything still airborne drops
    onto the tarmac the moment it simulates near the player. The owner's suggestion, verbatim.
  - **v0.3.19 rotation memory kept.** Recalled props still get their exact saved rotation
    (`SET_ENTITY_ROTATION` after `adoptPropInto` / `placeProp`) — gravity is on, but a prop recorded
    standing or lying is already at rest at its recorded spot, so it settles in place with the
    rotation the player left it with. A prop recorded mid-knock (rare) now falls to rest instead of
    hovering — an improvement, not a regression.
  - Version **0.3.21** (`kDeadCityVersion`); both builds rebuilt clean, `dumpbin /exports` clean
    (3 names on the addon, none on the standalone), both binaries carry `0.3.21` and no stale
    `0.3.20`. `DeadCity.asi` (338,944 bytes, md5 `70fe75a824fb006456b9358660c27487`) shipped to
    `output\`, `G:\Vodka-v0.8.1\mods\`, `G:\Larp-v1.4-rc.2-windows\mods\` AND the promoted
    **`G:\Vodka-v0.9.0\mods\`** (the owner's installs moved on: `Vodka-v0.9.0-rc4\mods` is gone —
    rc4 was promoted to the `Vodka-v0.9.0` final install, ViceHook 0.28.1; `DeadCity.asi` and
    `DensityBoost.asi` 1.1 were copied there, ProneUnlock 1.0 was already present); the standalone
    (381,952 bytes, md5 `11bc63f360cb548292043d105f46ab16`) stays a release artifact in `output\`.
    All copies MD5-verified identical.
  - **DensityBoost scan re-checked against the new `vodka.exe`** (Conventions rule: a new VODKA
    build means re-running the thunk-shape check): `G:\Vodka-v0.9.0\vodka.exe` (40,726,528 bytes,
    SizeOfImage 0x5034000) gives **exactly 5 hits** with the expected 1 single-hit + 2 pair SCALE
    grouping (hits at raw 0xB20–0xC10 — the same layout as 0.9.0-rc4; 0.8.1 was 0xA90–0xB80), all
    ORIG slots in-image. The thunk shape did not change — DensityBoost 1.1 works on 0.9.0 as-is.

- **The worker that stops faulting + the barriers that really land (v0.3.22)** — owner, 2026-12-22:
  *"its still spawning sometimes in the AIR"* + *"after driving FAR away nothing spawns anymore???"*.
  Two independent bugs, both fixed.
  - **The AV that killed the city (the "nothing spawns" bug).** `Block::nProps` had **no default
    initializer** (a bare `int nProps;`), so `recallBlock`'s `Block b;` — a *default*-initialized
    local — left `nProps` **indeterminate**, and `b.props[b.nProps]` / `b.pmodel[b.nProps]` wrote
    through a garbage index, off the stack: an access violation. Proven from the owner's
    `ViceHook-crash.txt` (12:02:10, `DeadCityStandalone.asi+0x1663B`, `mov [rsp+rax*8+64h],rsi` —
    the prop-row write, fault address `0xCB7CDE5464`) + the disassembly (the faulting function is
    `recallBlock`, reached from `vehRecallBatch`'s synchronous fallback when the create pipeline is
    full). **Why it stopped EVERY spawn:** ViceHook's `scriptEntry` (core.cpp:401-406) marks a
    faulted script `dead = true` and parks its fiber **forever** (`for(;;) SwitchToFiber`) — it is
    never restarted — and the standalone's `workerFiber` had **no SEH guard**, so the one AV killed
    the worker for the rest of the session. The menu (main fiber) and the sweep kept running, which
    is exactly why the owner's status row moved while the world stayed empty. **Fix, three layers:**
    (1) `Block::nProps` now defaults to `0` (every `Block b;` starts safe); (2) `recallBlock` uses
    `Block b{}` (value-init); (3) the standalone `workerFiber` runs each job through
    `runJobGuarded` — a bare `__try/__except` helper (no C++ objects in its frame, so C2712 is
    avoided; `g_jobs` now stores raw `void(*)(void*)` pointers instead of `std::function` so the
    `__try` is legal) — a faulted job is caught, logged (*"a job faulted — caught, the worker keeps
    running"*) and the worker continues. This is the standalone parity of Kerosene's own `guarded`
    job wrapper (its *"faulted in job"* log line, item 30).
  - **The barriers that still flew (the "spawning in the AIR" bug).** The v0.3.21 gravity only helps
    once the game *simulates* the prop — which it does **not** do for a far dormant one. A prop whose
    ground probe failed at issue time (the collision is not loaded 150-230 m out) spawns at the road
    node's z (~1 m up) and hovers until the player is close. **Fix:** a settle pass
    (`settleBlockProps`, called from `blockPass`'s live-block branch, 0.5 s cadence) snaps any prop
    of a block **whose car is within 80 m** (a live car nearby means the collision there is loaded,
    so the probe is trustworthy) and **within 60 m of the player** down onto the probed ground —
    down-only with a **0.45 m threshold**, so a prop already on the road, or left lying (its pivot on
    the ground, v0.3.19 rotation memory), is never touched. The snap is `SET_ENTITY_COORDS_NO_OFFSET`
    (the GravityGun hold's proven shape) + `SET_ENTITY_VELOCITY(0)`; the prop's gravity keeps it
    there. Fail-safe throughout (a failed probe or missing car/prop skips).
  - Version **0.3.22** (`kDeadCityVersion`); both builds rebuilt clean first try, `dumpbin /exports`
    clean (3 names on the addon, none on the standalone), both binaries carry `0.3.22` and no stale
    `0.3.21`; the job-guard string is standalone-only (correct — the Kerosene build uses Kerosene's
    own guard). `DeadCity.asi` (**340,992 bytes, md5 `D75D8767…`**) shipped to `output\`,
    `G:\Vodka-v0.8.1\mods\`, `G:\Larp-v1.4-rc.2-windows\mods\` AND `G:\Vodka-v0.9.0\mods\` (all
    MD5-verified identical); `DeadCityStandalone.asi` (**381,952 bytes, md5 `BF57570B…`**) stays a
    release artifact in `output\`. **Note:** the owner's last session ran the **standalone** in
    `G:\Vodka-v0.9.0\mods` (the crash report + the F5 screenshot), but the folder now holds only
    `DeadCity.asi` — if the owner goes back to the standalone, the 0.3.22 one must be copied from
    `output\`.

---

## License

Dead City is released under the **MIT License** — the same license Kerosene uses — see
[`../LICENSE.md`](../LICENSE.md); the third-party parts keep their own licenses and are listed in
[`../CREDITS.md`](../CREDITS.md) (Kerosene MIT, ViceHook SDK MIT, NativeDB data CC BY 4.0,
leonida-undead techniques credited MIT).

GTA VI is a trademark of Rockstar Games / Take-Two Interactive. This project is not affiliated with
Rockstar, Take-Two, or the authors of any tool above. It is for offline story-mode play only.