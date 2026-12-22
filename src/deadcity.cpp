// Dead City — a Kerosene addon: empty the streets, park driverless cars, leave abandoned traffic
// on the streets, loose wandering zombies.
//
// Install: copy DeadCity.asi next to Kerosene.asi, press Insert in game (or restart), then open the
// menu > Addons > Dead City. The first switch, "Enable Dead City", is the master: off, everything
// from this addon is off and the rest of the page is hidden. Every feature also sits behind its own
// switch (all on by default; night and fog are the optional mood, off by default); your settings
// (counts, radii, states) are kept between sessions. "Turn
// Everything Off", switching the addon off or deleting the file all undo what it applied.
//
// No police response: the parked police cars are loot only — while the addon is enabled the wanted
// level is kept at zero and random cops never spawn. And the spawns belong to an empty city:
// switching Parked Cars, Abandoned Traffic, Police Roadblocks, Wandering Zombies or Dynamic Waves
// on turns Empty Streets on automatically, so no live drivers or pedestrians share the streets.
//
// v0.3.18: the world-restore fix + zombie ejection + the speed-scaled forward ring (owner, 0.3.17
// session: "when i disable the mod and enable it and disable it and play or load a save game no
// traffic no npc walking around only saw a police car so there needs to be a flag reset on disable",
// "i saw zombies driving cars ... not allow zombies driving a car but they should still be able to
// drag the player out of the car", "try based on player speed and driving direction - detect and
// spawn more in front of him maybe put the spawn range circle center forward based on the speed").
// (1) THE WORLD RESTORE: holdRoadPopulation disabled the vehicle generators in a 2000 m box around
// the player's position EVERY SECOND — driving a few km and disabling left the whole driven path's
// generators disabled, because the one-shot release at disable only re-enabled the box around the
// disable point. Every box is now remembered (g_holdBoxes, capped, cleared on the next enable) and
// releaseWorld re-enables ALL of them. On top of that, a save load can leave the ambient-population
// state stuck, so once a load is OBSERVED and the world has SETTLED (3 s), the release is re-asserted
// exactly once (postLoadReleasePass) — the same single release handBack fires on every disable, just
// fired later, once, after the world has verifiably settled (NOT the per-second burst that raced load
// teardowns in v0.3.13; the idle load watcher only READS the two probe natives every 0.5 s).
// (2) ZOMBIE EJECTION: the game's ambient AI (and the wander/go-to-noise tasks) can seat an
// ambient-model zombie ped in a car — the owner saw zombies DRIVING. zomPass now ejects any riding
// zombie every pass (GET_VEHICLE_PED_IS_USING -> TASK_LEAVE_ANY_VEHICLE); the zombie's own task is
// re-issued right after, so it does not simply climb back in. It attacks the player's car from
// OUTSIDE (that is how the player gets dragged out of it), never rides in one.
// (3) THE FORWARD RING: the biased 60% of fresh spawns now ALSO shift the ring's CENTER forward by a
// speed-scaled offset (ringAngle writes the pick's shift, ringCenter applies it) — the faster the
// player drives, the further ahead the city stocks up. The shift applies ONLY to the biased picks, so
// the no-pop-in band holds for every spawn; the uniform 40%, the prefill and standing still are
// unchanged. Recall batches (recorded positions) are untouched.
//
// v0.3.17: the vehicle-ownership budget + the landing overlap check + the wider bands (owner, 0.3.16
// session: "when dead city is enabled loading a game crashed again check the logs, and some cars
// sometimes spawn inside cars glitching them, add a check befor spawn. and incrrase the range little
// bit so roadblocks and cars spawn further away and never like 10m in front, BUT WITH EXCEPTION FOR
// INITIAL ENABLE THERE THEY CAN SPAWN CLOSE"). (1) THE VEHICLE BUDGET: the 0.3.16 log caught the
// vehicle twin of the 0.3.15 ped leak — "spawnVehicle: refused: this script already owns 98/100
// vehicles, the most the game lets one script own" (ViceHook's SDK documents the stop at ~98). Parked
// (100) + traffic (150) + roadblock cars + ADOPTED cars (mission entities) + recalls all compete for
// the one script's allowance; past it every create is refused, the sync fallbacks burn 300 frames per
// refusal, and the refusals were counted as MODEL failures ("vehicle recall: spawnVehicle refused
// asterope2 (blacklisted)"). ownedVehicles() now mirrors ownedPeds(): every car the script holds +
// vehicle creates in flight stays at or below kVehOwnBudget (90), and a refusal near the budget is
// the game's cap, not the model's. (2) THE LANDING OVERLAP CHECK: the issue-time spotFree only knows
// Dead City's own entities — the game's own cars (unadopted parked, released adopted) and anything
// that moved onto a reserved spot while a create streamed are invisible to it, and a car that lands
// inside another bursts them apart. Every landed VEHICLE is now checked against the game's real
// nearby list: another vehicle within kSpotGap means the landing goes (fresh cars re-issue, recalls
// go back to the record list). The traffic lane offset is re-checked after the 2 m shift too (two
// cars on adjacent nodes can lean into each other). (3) THE BANDS: parked 150..200 -> 180..230,
// traffic inner 120 -> 150, roadblocks 150..200 -> 180..230 (owner: "spawn further away"), and the
// runway guard now SPARES the enable prefill (owner: "EXCEPTION FOR INITIAL ENABLE THERE THEY CAN
// SPAWN CLOSE"). (4) CRASH HARDENING: the 0.3.16 crash (0x80000003, same game-script assert as
// 0.3.10/0.3.11, no load transition in the log — normal driving, right after the ownership-refusal
// storm) gets a second transition signal: the player ped itself. A save/load tears the world down
// BEFORE the loading screen appears (the v0.3.13 mechanism), so the loading-screen probe can miss
// the window; during teardown the player ped is gone and Dead City goes silent for the frame.
//
// v0.3.16: the owner's tuning pass (0.3.15 session: "okok its getting better !!! now pls increasr shoot
// honk zombie hear range to like 500m so it detects more or less all arpund and remove the message
// fully 'The dead are cpming' after i shoot / dynamic wave, and enable zombie regrow slso by default").
// Three changes: (1) the Noise Radius (gunshot AND horn earshot) default 250 -> 500 m, slider max 300 ->
// 500 — a sound anywhere around you already draws the dead; (2) the "Dead City: the dead are coming"
// corner notify on every wave is REMOVED — waves still spawn and run at the noise, silently; (3) Zombie
// Regrowth now starts ON (was opt-in): a cleared area slowly gets new dead (1-3 per 2 min while nothing
// is remembered within 280 m) unless the owner switches it off.
//
// v0.3.15: the ped-ownership leak + the spawn-quality pass (owner, 0.3.14 session: "NO ZOMBIES I SEE
// 0 ZOMBIES WHEN I DRIVE AWAY", "some cars spawn but like 10m in front of my while driving and i hit
// the car/roadblock", "MAKE DURE THEY DO NOT SPAWN IN WATER", "when the player makes noise like
// shooting honk driving, spawn zombies out of sight and they should move towards the sound"). THE LEAK:
// the game stops a single script at the peds it owns (~120 on this build); 0.3.14 budgeted for it, but
// ownedPeds() UNDERCOUNTED — the zombie-memory sleep transition and the legacy distance cull erased far
// peds from g_zoms WITHOUT deleting them, so every zombie the player drove away from stayed owned by the
// script while the estimate no longer saw it ("this script already owns 148 peds" against a 110 budget).
// The undercount defeated the budget, the game refused creates, the refusal cascade blacklisted all three
// models and the horde drained to 0. Both cull paths now DELETE the ped (the recall respawns a fresh one
// at the recorded spot, so memory and the ownership count agree), and the budget drops 110 -> 96 for
// margin. Plus: fresh parked/traffic vehicles now have a speed-scaled LANDING-DISTANCE guard (the
// collector deletes one that landed inside the player's runway instead of popping in on top of him);
// the steady zombie refiller rejects water like every other placement; the three zombie rates are
// RELATIVE weights normalized internally to 100% (defaults 50/50/5 — any values the owner types work);
// and the HORN and the ENGINE now call Dynamic Waves too, so honking and driving spawn fresh dead out of
// sight that run to the sound (the global Wave Cooldown keeps it from flooding) — previously only
// gunshots and detection did.
//
// v0.3.12: the fresh reset + the adopted-car hand-back (owner, 0.3.11 session: enable -> disable ->
// enable "SHOULD RESET EVERYTHING NOTHING REMEMBERED NOTHING SPAWNED LIKE A FRESH ENABLE", and
// "WHEN I DISABLE IT ... RESTORE THE ORIGINAL GAME STATE EXACTLY AS BEFORE ENABLING"). Two fixes.
// (1) THE RESET: a disable that landed while a spawn job was in flight QUEUED its clear (handBack ->
// wantClear) instead of running it, and applyAll() then CANCELLED that queue (g_clearWant = 0) — so
// the previous session's spawns AND its memories survived the re-enable, the counts read as met and no
// fresh prefill ran. Now a re-enable with anything still around queues the FULL clear and sets
// g_resetPending: the tick applies it the moment the worker is quiet, the collector reaps any create
// that lands meanwhile (it deletes instead of adopting), the reset also waits for the async create
// queue to drain (kResetMax safety valve), and the prefill + managerPass stay gated until every spawn,
// memory and in-flight create is gone — a genuinely fresh enable. (2) THE HAND-BACK: "Keep Original
// Parked Cars" ADOPTS the game's own parked cars (mission entity, engine off, fires off, dressed, a
// door flung open); "releasing" one used to just FORGET it, so all of that stuck around forever after
// the mod was disabled. releaseAdopted() now reverts it everywhere a car is released (clear, distance
// cull, toggle-off, shutdown): door shut, body repaired, the game's fires back on, and the
// mission-entity flag cleared (delete = FALSE) so the game simply owns it again.
//
// v0.3.11: the dynamic-spawn fix + the driving-direction bias (owner, 0.3.10 session: "traffic spawns
// now -> but little SLOW and to close to the player ... BUT ONLY AT THE BEGINNING -> when i continue
// driving further away .. nothing spawns again???"). The 0.3.10 log proved the async create pipeline
// JAMMED: the 24-deep enable prefill saturated the game's create system the moment he started driving,
// ~24 tasks stalled and went late, and a late task is only given up after kLateMax — 600 s, i.e. NEVER
// in a session this short. They pinned g_pending at the hard total cap, createCapFull() stayed true and
// EVERY spawn kind died for the rest of the session (the streets drained to 0 while he drove). Three
// fixes: concurrency halved (kCreateMax 24 -> 12, so the prefill no longer floods the system into a
// stall), late tasks drained ~8x faster (kLateMax 600 -> 75 s, so a stall self-heals instead of lasting
// the session), and a DROWN GATE — once kLateBackoff (8) tasks are stalled the create system is not
// serving, so the mod stops issuing into it entirely instead of forcing more creates and hitting the
// cap. Plus the owner's "maybe you can also focus at the driving direction": 60% of fresh spawns now
// form in a ~120 deg cone around the way he is facing (ringAngle), so the city stocks up AHEAD as he
// drives into it; the other 40% stays uniform and the enable prefill is still all-around.
//
// v2.5: the cars belong to places too. Fresh vehicles spawn out of view (180..230 m since v0.3.17; was 150..200) — never at your feet,
// so none pops into view when the camera turns — and anything culled for distance is remembered
// (spot, heading, model, damage, burst tyre, open door, and every roadblock prop) and restored
// exactly where it stood on the way back (Vehicle Memory, the zombie memory's recipe applied to
// vehicles). Every kill now drops the zombie properly — ragdoll is re-enabled at the moment of
// death, not half a second after it (the ragdoll inconsistency). And the game's criminal-profile
// "temperament" — the psychometer that walks you towards Psycho with every kill — can be pinned
// where it was while Dead City runs (Lock Psychometer, on by default).
//
// v2.6: enabling now FILLS the area around the player — four close knots (20..70 m, pre-aged so
// they appear at once) plus two far knots — and fresh knots form on the ~150 m circle while you
// drive (discovery and regrowth rings moved to 120..180 m, as did the legacy refiller's ring).
// The memories are unchanged: the dead you left are still where they fell. And switching Dead
// City off now re-asserts the world release for a few seconds (the per-area generator disable
// gets its inverse, and the release is repeated) so the normal traffic and pedestrians really
// come back — the owner's "no normal traffic is coming" report (2026-12-18).
//
// v2.7: cars no longer spawn on top of each other. The road-node snap stacked several cars on one
// node (random ring points snap to the SAME nearest node) and a recalled car could be overlapped by
// a fresh one — the physics solver then burst them apart. Every placement now checks a 3.5 m
// spot-occupancy gap (spotFree): a live car, the player's own vehicle, or a remembered car on its
// way back to that spot all block the spot, for fresh spawns AND recalls alike.
//
// v2.8: the "zombie bugs over the car" fix. The anti-knockdown setup (leonida: small impacts never
// drop a zombie) means a car hit that does not kill leaves the zombie standing — shoved up onto the
// bonnet or the roof, where it stands there ALIVE until something puts it down. The old run-over
// net was too narrow to catch those (a 4 m circle around the car centre, and only above 4 m/s):
// below 14 km/h a bumped-survivor kept riding the car, and a zombie shoved past the 4 m edge was
// missed entirely. The net is now a box in the vehicle's OWN space — the whole car plus a metre of
// reach, bonnet and roof included — and any car faster than a crawl (1.5 m/s) puts every zombie in
// reach down the leonida way; a zombie riding a stopped car is put down too. Wave and normal spawns
// were verified identical (same keepZom); only their speed and approach differ.
//
// v2.9: the spawn QoL pass (owner: "improve the roadblocks/policecar/traffic/parked car spawns to
// make it more QoL / userfriendly and smooth"). Three changes: (1) spotFree now also treats live and
// remembered roadblock PROPS (barriers, cones, barrels) as obstacles at a 2.5 m clip gap, so no car
// spawns through a barrier row and no barrier spawns through a car; (2) roadblocks keep a 14 m
// distance from each other (blockFree) — fresh spawns AND recalls — so two barrier rows never pile
// into one confused mess; (3) a new Traffic Range setting (Tight/Normal/Wide) controls how far the
// abandoned traffic extends (150-180 / 150-200 / 150-260 m) — the inner edge never moves, so
// nothing pops in at your feet whatever the range.
//
// v0.3.20: the standalone menu key is rebindable (owner, 2026-12-22: "can you add a .ini near the
// .asi file (standalone version) to rebind F5 to like F3"). DeadCity.ini — already the standalone's
// settings file, written beside the .asi — gains a menukey= entry: F1-F12 by name, a few common keys
// (INSERT/DELETE/HOME/END/PAGEUP/PAGEDOWN/BACKSPACE/SPACE/TAB/ENTER), or a raw virtual-key code in
// decimal or 0x hex; anything unknown logs once and falls back to F5. The boot line and both menu
// hints show the bound key, and saveConfig writes the canonical name back so an edited entry
// normalises itself. The Kerosene build is untouched (its menu key is Kerosene's own).
//
// v0.3.21: roadblock props land ON the road (owner, 2026-12-22: "make sure you place the concrete /
// barrels etc AT THE ROAD NOT IN THE AIR ... currently almost ALL concrete barriers are like 1m in the
// air"). Root cause: propSpot's 3 m sanity band REJECTED a correct ground probe whenever the road
// node's z was stale, so the prop fell back to node.z + the car lift (~1 m up) and a dormant prop never
// fell. Two-layer fix: (1) propSpot probes from higher and uses the same generous 15 m band surfaceZ
// uses, so a correct probe always beats a stale node; (2) every spawned prop (fresh AND recalled, sync
// AND async) is now a physics object with gravity (SET_ENTITY_DYNAMIC + SET_ENTITY_HAS_GRAVITY), so
// anything still airborne drops onto the tarmac the moment it simulates near the player.
//
// v0.3.22: the worker that stops faulting + the barriers that really land (owner, 2026-12-22: "its
// still spawning sometimes in the AIR" + "after driving FAR away nothing spawns anymore???"). Two
// fixes. (1) THE AV THAT KILLED THE CITY: Block::nProps had no default initializer, so recallBlock's
// `Block b;` (default-init) left it INDETERMINATE and `b.props[garbage]` wrote off the stack — an
// access violation. In the STANDALONE the worker fiber had no SEH guard, and ViceHook parks a
// faulted script's fiber forever (core.cpp scriptEntry: dead = true, never restarted), so that one AV
// stopped EVERY spawn for the rest of the session (the menu and the sweep kept running, which is why
// the status moved but the world stayed empty). nProps now defaults to 0, recallBlock value-inits its
// Block, and the standalone worker runs each job through runJobGuarded (a bare __try helper) — a
// faulted job is caught and logged, the worker keeps going (Kerosene's own worker already guards
// jobs the same way). (2) THE BARRIERS THAT STILL FLEW: the v0.3.21 gravity only helps once the game
// simulates the prop, which it does not for a far dormant one — a prop whose ground probe failed at
// issue time (the collision is not loaded 150-230 m out) spawns at the node's z and hovers. blockPass
// now snaps any prop of a block whose car is near the player down onto the probed ground (down-only,
// 0.45 m threshold), so a barrier that spawned in the air lands on the tarmac once you are close.
//
// v3.5: the cap counts the LIVING, and the living are always topped up (owner, 2026-12-19: "make
// sure it always spawns up to 100 regardless how many are remembered -> and when driving back -> the
// current ones get out of range (remembered) and the old ones if you drive there should
// spawn/get visible"). The owner saw 13 zombies and 47 cars alive with 86/111 "remembered" and
// suspected the memories counted against the max — they never did (the caps count living only), but
// the living count still stalled: with Zombie Memory ON there was NO refiller at all and the
// discovery gate self-blocked (the few zombies trailing you keep the area "known"), and fresh
// vehicle spawns stood aside entirely while a memory was pending (v2.5), leaving the slow recall as
// the only source. Now: the zombie refiller always runs (memory on or off) and tops the living count
// up to the cap on the 230-270 m ring; BOTH the zombies and each vehicle kind RESERVE slots for the
// memories they have in range (fresh spawns fill the cap minus the reservation, the recall job claims
// the reservation) so the city is always near the cap AND the specific dead and cars you left behind
// still return to their exact spots when you drive back; discovery/regrowth now gate on records only,
// so trailing zombies no longer suppress them.
//
// v3.8: the smooth-everywhere pass (2026-12-19, the owner driving with v3.7: "when i enable it it should
// PREFILL the area around the player (250m range or whats set) with cars/zombies roadblock etc",
// "when i drive far away almost nothing spawns anymore", "i see parked cars in extreme LOW POLSY ->
// when i hit them they disapear", "is there a way you do only remove TRAFFIC and not PARKED CARS from
// the original game??"). Four things, all from the same session's ViceHook.log:
//  * THE TICK WAS QUADRATIC. Every tick, every vehicle record asked spotFree(), and spotFree asked
//    exists()/coords() for every live car: 200 records x 300 cars = the "tick took 120.6 ms" lines
//    (8 fps). A spot-occupancy CACHE (g_spot, rebuilt from the entity lists at most every 0.2 s,
//    appended to as a batch places cars) makes every placement probe pure arithmetic, and the tick's
//    "is a record near" tests use the records' stored positions, no natives.
//  * THE JOB ACCESS VIOLATIONS. Two "addon local.deadcity faulted in job" in the log, one 200 ms
//    after the master switch went off: a job waiting inside the game's create task holds g_blocks.back()
//    / a g_recs element while the tick's cull or handBack() empties that vector. Jobs now announce
//    themselves (JobGuard/jobBusy) and the tick's structural passes — prunes, culls, sweeps, clears —
//    keep off the lists while one is in flight; clears asked for by the menu or the restore window are
//    QUEUED (wantClear/clearWantPass) and applied the moment the worker is quiet. Records are copied
//    into the recall helpers instead of referenced.
//  * THE LOW-POLY GHOSTS. A ViceHook spawn task that times out at 300 frames completes LATER: the car
//    appears untracked, undressed and half-streamed, and vanishes when hit — nothing owns it. The cure
//    is not to flood a queue that is already 300 frames deep: spawns now back OFF while the game
//    stalls (one entity per batch, 1.5 s between jobs), halve while driving fast, and the enable
//    PREFILL fills the neighbourhood close-in (cars/traffic from 25 m to the radius, roadblocks
//    40..140 m, the dead across 30..250 m) for the first 20 s, then the no-pop-in bands return.
//  * KEEP ORIGINAL PARKED CARS (on by default): only the TRAFFIC goes. The game keeps its own parked
//    density and Dead City ADOPTS the empty parked cars around you (mission entity, dressed, counted
//    toward Parked Car Count) — already streamed, zero spawn tasks, the cheapest full street there is.
//    The sweep radius came down 1500 -> 700 m with a far early-out for the same reason.
//
// v3.7: the spawn stall no longer kills the models (2026-12-19, owner: "drive away like 1 or 2
// kilometer -> nothing spawns after few minutes" + the logs). ViceHook's spawn task waits up to 300
// frames for the game's async create; when the game's spawn system stalls — and this build stalls
// constantly while driving ("not done after 300 frames" all over ViceHook.log) — that wait returns
// FALSE exactly like a genuine model refusal, so the 3-strike blacklist killed every model on stalls
// alone: all three zombie models blacklisted within minutes, the recall job consuming its memories
// one by one ("recall: ag_beuz_m_00 refused 3x"), the waves giving up ("no spawnable zombie model
// left") and the living count stuck at zero. The spawn wrappers now TIME the call (QueryPerformance
// Counter): a genuine refusal returns in about a frame (the task completes with an error object), a
// stall burns the full 300 frames — a slow FALSE sets g_spawnStalled and the failure branch skips
// the strike, so the model keeps its count and a memory keeps its record. A blacklisted model now
// also stops being attempted by the recall job (its record is forgotten once, silently, instead of
// re-failing and re-logging every pass).
//
// v3.6: the owner's tuning + quality-of-life pass (2026-12-19). (1) New defaults: Abandoned Traffic
// Count 150, Car Radius 200 m, Zombie Count 150 (Parked Car Count stays 100). (2) The master switch
// is NO LONGER SAVED — Dead City always starts DISABLED at every game launch and the owner enables it
// manually (Kerosene: Addons > Dead City; standalone: its menu key, F5 by default); an "enabled" key
// in an old DeadCity.ini or
// values.ini is ignored. (3) "Car Count"/"Traffic Count" are renamed "Parked Car Count"/"Abandoned
// Traffic Count" — Car Count is the parked, lootable cars only, NOT the total. (4) Spawn refills are
// faster: bigger batches (cars 6->10, traffic 4->8, roadblocks 2->3, zombies/recalls 7->12) and the
// zombie/recall job pace drops 0.5 s -> 0.25 s — the owner found the old pace "way to slow" refilling
// after a drive. (5) Disabling hands the world back (a superset of leonida's release), but the game's
// ambient population reseeds on its own schedule and can look empty for a while — LOADING YOUR LAST
// SAVE is the reliable, instant way to get the living city back (now recommended in the README).
//
// v3.4: the random street scenes get swept too (owner, 2026-12-19: "there are still random events
// happening like, cop pulled over npc, bikergang, npc walking with dog etc.. we already disable
// pedestrians but is there a way to disable these events"). Those scenes — a cop pull-over, a biker
// gang, a person walking a dog — are spawned by the game's own event scripts as population type 0,
// and the Empty Streets sweep only removed the game's random types 1..5 (every other type was kept
// to spare other mods' script-spawned peds), so the scenes stood forever. A new "Sweep Random
// Events" toggle (on by default) makes the sweep remove EVERY ped except yours, Dead City's spawns
// and a story mission's characters (type 7) — the parity rule leonida (zombie.cpp:1518) and
// Kerosene (world.cpp:146) both use — so the scenes go as well. Switch it off for the old,
// conservative behaviour. The vehicles a scene left behind stay as loot, per the parked-cars rule.
//
// v3.3: the dead close on the earshot + lane-correct traffic + the roadblock that clears its own
// props (owner, 2026-12-19: "they should spawn around 250m the player + hear range should be the
// same so if HONK/Shoot they should already try to go the last sound location", "the car is placed
// on the concrte barrier/barrels and jump when i come close", "you spawn the traffic in the MIDDLE
// of the street ... right lane should be in same direction all cars", "open much more doors"). Four
// things: (1) the zombie ring moves out to ~250 m (230-270) and the earshot with it — Noise Radius
// (gunshot AND the horn) defaults to 250, Engine 180, Run 100, so a sound anywhere in the spawn
// ring already draws the dead; the memory/cull radii follow so nothing at 250 m is culled or
// re-slept on sight, and the HORN (control 0xFF97CCAD = joaat("input_vehicle_horn"), fails safe)
// now lures like a gunshot. (2) Abandoned traffic stands in the LANE to the right of its own
// direction of travel instead of the middle of the road, so every car facing the same way shares a
// side. (3) The roadblock car stands 5.5 m off the barrier line (was 3) and the cones flank wider,
// so the car can no longer rest on the barriers and jump when the game activates it near you.
// (4) Far more cars get a door, bonnet or trunk left open (75 %, cabin-door weighted) so the street
// reads as people who left in a hurry.
//
// v3.2: the roadblock that can no longer orphan its props + the disable that says so (owner,
// 2026-12-19: "after DISABLING deadcity again the roadblocks and props stay - and no NORMAL traffic
// appears"). The roadblock build pushed its block to g_blocks only at the END of each iteration, so
// an access violation mid-build (the one in the owner's log) skipped that push and left the car and
// the props already spawned in no list at all — untrackable, undeletable, standing in the dead city
// forever. The block is now pushed at the START and every spawn is recorded into g_blocks.back() the
// moment it lands (spotFree grew a skipBlock so a block's own barrier row still does not block its
// own cones). The disable notify now also tells the owner the city reseeds on its own schedule.
//
// v3.1: the disable that really disables + the lift above the tarmac (owner, 2026-12-19: "when i
// disable the DeadCity mod the zombies are still around etc ... ENable = SPAWN ... WHEN I DISABLE IT
// -> clear all and RESTORE the old original gta6 traffic/npcs/police", and "make sure to spawn them
// a TINY bit above the road to prevent CLIPPING and PHYSICS glitches"). Two fixes: (1) a spawn job
// that was already running when the master went off finished its current spawn AFTER handBack() had
// cleared everything (the ViceHook spawn task waits between frames, so the menu callback lands
// mid-batch) and the straggler stood in the dead city forever — every batch now re-checks the master
// switch on every iteration, the restore window re-clears anything that still slipped through, and
// shutdown pauses the addon so in-flight jobs stop; (2) street spawns (parked cars, traffic,
// roadblock cars, recalled cars) now take their z from the collision-ground probe at the spot plus a
// 0.6 m lift instead of the road node's own z — node heights are unreliable, a stale-low node spawned
// the car inside the tarmac and the physics solver shoved it; the lift makes it drop and settle.
//
// v3.0: the city follows you (owner, 2026-12-18: "when i enable the mod it works very well, but
// when i drive away there is almost nothing that spawn — mostly only in the area where i enable the
// addon", and "as soon i disable the main checkbox the original traffic pedestrians etc should be
// restored, a live city but for me ... no new driving traffic"). Three fixes: (1) zombie discovery
// is responsive again — the move-from gate drops 250 -> 150 m and a discovery now forms up to TWO
// knots, so fresh dead actually appear on the streets ahead while you drive instead of the city
// draining into memories; (2) a job-fault watchdog — a job whose body faults (the owner's log
// recorded one access violation) never clears its pending flag, which would silently kill that
// spawn kind for the rest of the session; any flag pending longer than 90 s is now cleared and the
// kind posted again; (3) the world-release restore window after switching off grows 8 -> 20 s, so
// the game's population system has time to re-populate the streets after a long hold.
//
// Built on the Kerosene addon API (include\kerosene_addon.h, API 1.1, by NaVAWU, PR #30) and the
// ViceHook SDK (sdk\vicehook, MIT — see LICENSE and NOTICE.md next to it). Natives: GTA VI
// NativeDB via ScriptHook VI (CC BY 4.0), as generated into the SDK's natives.h for build 1.0.2.1.
//
// Patterns borrowed (and credited) from:
//   - leonida-undead (ssyst3mfr, MIT): zombie spawn/combat/ragdoll setup, ground snapping, the
//     DELETE_* by-reference trick, the itemset argument-order probe, facing-the-player heading.
//   - Kerosene (ACDevkit, MIT): per-frame density holds and the police-preset native, deleteEntity,
//     population-type protection (1..5 random ambient, 7 story), TASK::TASK_WANDER_STANDARD and
//     TASK::TASK_GO_TO_COORD_ANY_MEANS argument patterns, the 0.75 s cop hold, and the road-node
//     snapping of autodrive.cpp (GET_CLOSEST_VEHICLE_NODE_WITH_HEADING).
//   - Model keys: low 64 bits of MurmurHash3_x64_128 (seed 0) of the lower-case model name — the
//     game's own scheme. Verified offline by tools\hashcheck against 21 keys published in
//     Kerosene's data\vehicles.txt and leonida's tables.

#define NOMINMAX  // windows.h (through the SDK) would turn std::min/std::max into macros
#include "kerosene_addon.h"

#include <algorithm>
#include <atomic>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>

#include "natives.h"  // ViceHook SDK: pulls in nativecaller.h (vh::invoke) and main.h (spawnPed & co)
#include <xinput.h>   // XINPUT_GAMEPAD_Y — the whistle button, read through ViceHook's getPadState
#include <intrin.h>   // __readgsqword — the async create pipeline reads the game's TLS block (0.3.9)

#ifdef DC_STANDALONE
#include <deque>       // the standalone worker fiber's job queue
#include <functional>  // std::function for the same
#endif

namespace {

const KeroseneApiV1* g_api = nullptr;
void* C = nullptr;  // api->context, cached
double g_tNow = 0;

// One version for BOTH builds (item 42 — one source, two builds): the Kerosene addon reports it in
// kerosene_addon_info (Kerosene menu > Addons > Dead City), the standalone prints it to ViceHook.log
// and in the F5 menu title. Bump here only — everything else reads this.
// NUMBERING (owner, 2026-12-20: "change the version to not like 3.x add a 0 in front like v0.3.x"):
// the mod is pre-1.0, so 3.8 became 0.3.8 and the next one is 0.3.9. The "v3.x" markers in the
// comments below are the OLD numbers of the same work: v3.8 == 0.3.8, v3.7 == 0.3.7, and so on.
const char kDeadCityVersion[] = "0.3.22";

// ---------------------------------------------------------------- Kerosene / standalone plumbing
// The whole city simulation below is identical in both builds; only the plumbing differs. Built as a
// Kerosene addon (no DC_STANDALONE), g_api is set and these forward to it. Built standalone
// (/DDC_STANDALONE — DllMain + two script fibers + an F5 menu instead of Kerosene), g_api stays
// null: notifications go to ViceHook's showNotification, log lines to ViceHook.log, and the spawn
// jobs to this build's own worker fiber. kerosene_addon.h stays included either way — it is
// header-only (typedefs and constants, no functions), so the KEROSENE_* names compile in both.
#ifndef DC_STANDALONE
inline void dcNotify(const char* m) { if (g_api) g_api->notify(C, m); }
inline void dcLog(int level, const char* text) { if (g_api) g_api->log(C, level, text); }
inline bool postJob(const char* name, void (*fn)(void*)) {
    return g_api && g_api->post_job(C, name, fn, nullptr) == KEROSENE_OK;
}
#else
inline void dcNotify(const char* m) { showNotification(m); }
inline void dcLog(int, const char* text) { logLine(text); }
// v0.3.22: raw function pointers, not std::function — the worker runs each one through runJobGuarded
// (a bare __try helper), which a std::function call inside __try would not allow (C2712).
std::deque<void (*)(void*)> g_jobs;  // the standalone worker fiber runs these (it may wait)
inline bool postJob(const char* name, void (*fn)(void*)) {
    (void)name;
    g_jobs.push_back(fn);
    return true;
}
#endif

// Lines a job (worker fiber) wants logged: the API belongs to the UI fiber, so jobs queue and the tick drains.
struct JobMsg { char text[160]; int level; };
JobMsg g_msgQ[8];
std::atomic<int> g_msgN{0};
void queueMsg(int level, const char* fmt, ...) {
    const int i = g_msgN.fetch_add(1);
    if (i >= 8) { g_msgN.fetch_sub(1); return; }
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(g_msgQ[i].text, sizeof g_msgQ[i].text, fmt, ap);
    va_end(ap);
    g_msgQ[i].level = level;
}
void drainMsgs() {
    const int n = g_msgN.exchange(0);
    for (int i = 0; i < n && i < 8; ++i) dcLog(g_msgQ[i].level, g_msgQ[i].text);
}

// ---------------------------------------------------------------- menu settings
bool g_masterOn = true;  // the Enable Dead City switch: off, nothing from this addon runs
bool g_emptyStreets = false;
bool g_sweepEvents = true;  // v3.4: the Empty Streets sweep also removes the game's random street
                            // scenes (cop pull-overs, biker gangs, dog walkers — spawned by the game's
                            // own scripts as population type 0), not just the random traffic/pedestrians
bool g_keepParked = true;   // v3.8: only the TRAFFIC goes, the game's parked cars stay (owner,
                            // 2026-12-19: "is there a way you do only remove TRAFFIC and not PARKED
                            // CARS from the original game?"). ON = the parked-vehicle density is left
                            // to the game, and Dead City ADOPTS its empty parked cars (already
                            // streamed, already on the street) instead of deleting them and spawning
                            // its own — dense, correct-looking loot at zero spawn cost
bool g_night = false;
bool g_carsOn = false;
bool g_trafficOn = false;   // abandoned traffic: stopped cars left on the streets near you
bool g_blocksOn = false;    // police roadblocks: driverless cars + barrier props, never a cop
bool g_zombiesOn = false;
bool g_wavesOn = false;  // dynamic waves: noise or detection calls a wave
bool g_vehMemory = true;   // vehicle memory (v2.5): distant vehicles sleep as records and return on approach
bool g_lockPsych = true;   // lock psychometer (v2.5): the criminal-profile score stops moving while enabled
bool g_zomMemory = true;   // zombie memory (v2.4): distant zombies sleep as records (spot + model + fell?) and return on approach
bool g_zomRegrow = true;  // zombie regrowth (v2.4; v0.3.16 default ON, owner): a depleted area slowly gets new dead
bool g_fogOn = false;    // foggy weather, locked
bool g_policeCars = true;
bool g_hearShots = true;
bool g_hearEngines = true;  // driving is noise: a moving vehicle draws the horde like a gunshot does
bool g_hearRuns = true;     // running on foot is noise: the faster the feet, the further it carries
bool g_zomVision = true;    // zombies spot you by line of sight: walls and vehicles block their view
int g_carCount = 100;     // 5..200 — owner, 2026-12-18: "increase the max cars ... set to 100 by default"
int g_carRadius = 200;    // metres, 60..300 — owner, 2026-12-19: default 200
int g_trafficCount = 150; // 4..200 abandoned cars sitting on the streets near you — owner, 2026-12-19: default 150
int g_trafficRange = 1;   // 0 Tight, 1 Normal, 2 Wide — how far the abandoned traffic extends (v2.9)
int g_blockCount = 3;     // 1..8 police roadblocks on the streets near you
int g_zombieCount = 150;  // 5..200, in crowds of 1..7 per spawn spot — owner, 2026-12-19: default 150
int g_aggroRadius = 15;   // metres, 5..50
int g_noiseRadius = 500;  // metres, 30..500 — gunshot AND horn earshot (v3.3: 120 -> 250; v0.3.16:
                          // -> 500, owner: "increasr shoot honk zombie hear range to like 500m so it
                          // detects more or less all arpund" — a sound anywhere nearby draws the dead)
int g_engineRadius = 180; // metres, 30..300 — how far the sound of an engine carries (v3.3: 100 -> 180)
int g_runRadius = 100;    // metres, 10..150 — how far the sound of running carries (v3.3: 40 -> 100)
int g_whistleRadius = 50; // metres, 10..200 — how far a whistle carries
int g_policeRarity = 50;  // one parked car in N is a police car, 5..500
int g_carState = 0;       // 0 Mixed, 1 Pristine, 2 Wrecked
int g_zombieSpeed = 1;    // 0 Shamble, 1 Slow, 2 Walk
int g_fogType = 1;        // 0 Fog, 1 Thick Fog, 2 Sea Fog, 3 Misty
int g_waveSize = 8;       // zombies per wave, 2..20
int g_waveCooldown = 20;  // seconds between waves, 5..60
int g_psyWho = 0;         // psychometer lock (v2.5): 0 Auto (both characters), 1 Jason, 2 Lucia
char g_psyManual[16] = {};  // optional manual lock score (decimal, the game's -100..+10 band); empty = the current one
// Psychometer lock capture state (v2.5): what the lock holds, and whether it captured yet.
double g_nextPsy = 0;
float g_psyScore[2] = {0.f, 0.f};  // the locked score per character (0 Jason, 1 Lucia)
int g_psyCond[2] = {0, 0};         // the locked condition per character (3 = Irredeemable, 0 = none)
bool g_psyCap = false;             // captured? re-captured whenever the lock (re-)engages
bool g_psyHasManual = false;       // a manual Lock Score is set
float g_psyManualScore = 0.f;
bool g_psyWarned = false;          // the missing-natives warning is logged once
const float kZombieSpeeds[] = {0.55f, 0.8f, 1.0f};

KeroItem g_itMaster = 0, g_itEmpty = 0, g_itNight = 0, g_itCars = 0, g_itTraffic = 0, g_itBlocks = 0, g_itZombies = 0, g_itWaves = 0, g_itFog = 0;
KeroItem g_itZomMemory = 0, g_itZomRegrow = 0;  // zombie memory + regrowth feature toggles (v2.4)
KeroItem g_itVehMemory = 0;                            // vehicle memory feature toggle (v2.5)
KeroItem g_itPsych = 0, g_itPsyWho = 0, g_itPsyManual = 0;  // psychometer lock (v2.5)

// Every item on the page except the master switch, so switching it off can hide them all at once.
std::vector<KeroItem> g_pageItems;
// The Reset button's table: every item on the page that goes back to a factory value, with that
// default. Filled during registration, walked by onReset. kind: 0 toggle, 1 int, 2 list.
struct ResetItem { KeroItem it; int kind; int def; };
std::vector<ResetItem> g_reset;

// ---------------------------------------------------------------- model keys (MurmurHash3 x64_128, seed 0, lo64)
uint64_t rotl64(uint64_t x, int r) { return (x << r) | (x >> (64 - r)); }
uint64_t fmix64(uint64_t k) {
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdULL;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ULL;
    k ^= k >> 33;
    return k;
}
uint64_t modelKey(const char* name) {
    const uint8_t* data = reinterpret_cast<const uint8_t*>(name);
    const size_t len = strlen(name);
    const size_t nblocks = len / 16;
    uint64_t h1 = 0, h2 = 0;
    const uint64_t c1 = 0x87c37b91114253d5ULL, c2 = 0x4cf5ad432745937fULL;
    for (size_t i = 0; i < nblocks; ++i) {
        uint64_t k1, k2;
        memcpy(&k1, data + i * 16, 8);
        memcpy(&k2, data + i * 16 + 8, 8);
        k1 *= c1; k1 = rotl64(k1, 31); k1 *= c2; h1 ^= k1;
        h1 = rotl64(h1, 27); h1 += h2; h1 = h1 * 5 + 0x52dce729;
        k2 *= c2; k2 = rotl64(k2, 33); k2 *= c1; h2 ^= k2;
        h2 = rotl64(h2, 31); h2 += h1; h2 = h2 * 5 + 0x38495ab5;
    }
    const uint8_t* tail = data + nblocks * 16;
    uint64_t k1 = 0, k2 = 0;
    switch (len & 15) {
    case 15: k2 ^= uint64_t(tail[14]) << 48; [[fallthrough]];
    case 14: k2 ^= uint64_t(tail[13]) << 40; [[fallthrough]];
    case 13: k2 ^= uint64_t(tail[12]) << 32; [[fallthrough]];
    case 12: k2 ^= uint64_t(tail[11]) << 24; [[fallthrough]];
    case 11: k2 ^= uint64_t(tail[10]) << 16; [[fallthrough]];
    case 10: k2 ^= uint64_t(tail[9]) << 8; [[fallthrough]];
    case 9:  k2 ^= uint64_t(tail[8]);
             k2 *= c2; k2 = rotl64(k2, 33); k2 *= c1; h2 ^= k2; [[fallthrough]];
    case 8:  k1 ^= uint64_t(tail[7]) << 56; [[fallthrough]];
    case 7:  k1 ^= uint64_t(tail[6]) << 48; [[fallthrough]];
    case 6:  k1 ^= uint64_t(tail[5]) << 40; [[fallthrough]];
    case 5:  k1 ^= uint64_t(tail[4]) << 32; [[fallthrough]];
    case 4:  k1 ^= uint64_t(tail[3]) << 24; [[fallthrough]];
    case 3:  k1 ^= uint64_t(tail[2]) << 16; [[fallthrough]];
    case 2:  k1 ^= uint64_t(tail[1]) << 8; [[fallthrough]];
    case 1:  k1 ^= uint64_t(tail[0]);
             k1 *= c1; k1 = rotl64(k1, 31); k1 *= c2; h1 ^= k1; break;
    default: break;
    }
    h1 ^= len; h2 ^= len; h1 += h2; h2 += h1;
    h1 = fmix64(h1); h2 = fmix64(h2); h1 += h2;
    return h1;
}

// The game's own 32-bit name hash (weather names, weapons): Kerosene's util::joaat, verbatim.
uint32_t joaat(const char* s) {
    uint32_t h = 0;
    for (; *s; ++s) {
        char c = *s;
        if (c >= 'A' && c <= 'Z') c = char(c + 32);
        h += static_cast<uint8_t>(c);
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    h += h << 15;
    return h;
}

struct Model { const char* name; uint64_t key; uint32_t preset; int fails; };

// ---------------------------------------------------------------- spawn stall vs refusal (v3.7)
// ViceHook's spawn task waits up to 300 frames for the game's async create to finish. When the
// game's spawn system stalls — and this build stalls constantly while driving ("not done after
// 300 frames" in ViceHook.log) — that wait comes back FALSE exactly like a genuine model refusal,
// and the 3-strike blacklist then kills the model for the rest of the session on stalls alone
// (owner, 2026-12-19: "nothing spawns after few minutes" — all three zombie models blacklisted
// from timeouts, the dead drained into memories, the waves gave up). A genuine refusal returns in
// about a frame (the task completes with an error object); a stall burns the full 300 frames
// (5-15 s on this build). Time the call: a slow FALSE sets g_spawnStalled so the failure branch
// skips the strike — the model keeps its count and a memory keeps its record. A fast FALSE is a
// refusal and counts as before. The wrappers below return true only when the entity is in out.
bool g_spawnStalled = false;

double qpcSeconds() {
    static uint64_t freq = 0;
    if (!freq) { LARGE_INTEGER q; QueryPerformanceFrequency(&q); freq = q.QuadPart ? (uint64_t)q.QuadPart : 1000; }
    LARGE_INTEGER c; QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)freq;
}

const double kStallSec = 4.0;  // a refusal is ~1 frame; a stall is 300 frames (5-15 s here)
// v3.8: a stall also makes the whole mod BACK OFF for a few seconds (see "adaptive spawn rate"
// below) — declared here because the wrappers set it.
const double kBackoffSec = 4.0;
double g_spawnBackoffUntil = 0;

bool spawnPedT(uint64_t key, Vector3 pos, float heading, Ped* out) {
    const double t0 = qpcSeconds();
    const bool ok = spawnPed(key, pos, heading, out);
    g_spawnStalled = !ok && (qpcSeconds() - t0) >= kStallSec;
    if (g_spawnStalled) g_spawnBackoffUntil = g_tNow + kBackoffSec;  // v3.8: back off, see below
    else if (ok) g_spawnBackoffUntil = 0;                            // the game served one: full rate again
    return ok && out->valid();
}
bool spawnVehicleT(uint64_t key, Vector3 pos, float heading, Vehicle* out) {
    const double t0 = qpcSeconds();
    const bool ok = spawnVehicle(key, pos, heading, out);
    g_spawnStalled = !ok && (qpcSeconds() - t0) >= kStallSec;
    if (g_spawnStalled) g_spawnBackoffUntil = g_tNow + kBackoffSec;
    else if (ok) g_spawnBackoffUntil = 0;
    return ok && out->valid();
}
bool spawnObjectT(uint64_t key, Vector3 pos, Object* out) {
    const double t0 = qpcSeconds();
    const bool ok = spawnObject(key, pos, out);
    g_spawnStalled = !ok && (qpcSeconds() - t0) >= kStallSec;
    if (g_spawnStalled) g_spawnBackoffUntil = g_tNow + kBackoffSec;
    else if (ok) g_spawnBackoffUntil = 0;
    return ok && out->valid();
}

// ---------------------------------------------------------------- adaptive spawn rate (v3.8)
// v3.7 stopped the stalls from BLACKLISTING the models, but the mod still hammered the game at the
// same rate whether or not it could keep up: up to 12 spawns per job every 0.25 s while the spawn
// system was already burning 300 frames per create. ViceHook gives up on a task at 300 frames, but
// the task stays in the game's queue and finishes LATER — a car appears that no Dead City list ever
// got, was never made a mission entity, and was never dressed (owner, 2026-12-19: parked cars in
// "extreme LOW POLY" that "disappear like leftovers from the cleaning" when hit). Those are exactly
// those orphans: unstreamed proxies the game's own cleanup deletes on contact. So: when a spawn
// stalls, the whole mod backs off for a few seconds (one spawn per job, jobs paced far apart) and
// returns to full rate the moment the game serves one again. While the player drives fast the rate is
// halved too — at speed the streaming system is the bottleneck and every car dumped into it is a
// candidate ghost. Fewer, well-spawned cars is what the owner actually sees.
// (kBackoffSec / g_spawnBackoffUntil are declared above the spawn wrappers, which set them.)
bool spawnThrottled() { return g_tNow < g_spawnBackoffUntil; }

// ---------------------------------------------------------------- the enable prefill (v3.8)
// On enable the owner wants the neighbourhood FILLED, not an empty circle with a thin ring of cars
// 150 m out ("when i enable it it should PREFILL the area around the player (250m range or whats set)
// with cars/zombies roadblock etc"). So the first stretch after Enable runs in prefill mode: every
// spawn band starts CLOSE (25..40 m) and reaches the configured radius, so the dead city is around you
// immediately. When the counts are met, or after kPrefillSec, prefill ends and the bands go back to the
// no-pop-in steady ones (180..230 m parked/roadblocks, 150+ m traffic, 100..150 m zombies; v0.3.17) — the rule that
// keeps a car from appearing in front of the camera while driving (item 30) stays exactly as it was
// for everything that happens later.
// v0.3.9: 20 -> 120 s. The async create pipeline fills far faster than the old synchronous spawns,
// so the counts are usually met well inside the window — but a slow stream (the game still has to
// build what was asked for) should not cut the prefill short while the block is still empty. The
// window is a CAP, not a fixed duration: the moment carsDone && trafDone && zomDone, prefill ends.
const double kPrefillSec = 120.0;
bool g_prefill = false;
double g_prefillUntil = 0;
void prefillStart() { g_prefill = true; g_prefillUntil = g_tNow + kPrefillSec; }
void prefillStop() { g_prefill = false; }

// The player's own speed, once per managerPass (a native call, not per spawn). Fast = over ~70 km/h.
float g_playerSpeed = 0.f;
bool playerFast() { return g_playerSpeed > 20.f; }

// A batch budget under the throttle: 1 while backing off, half while driving fast, else the full ask.
int spawnBudget(int n) {
    if (spawnThrottled()) return 1;
    if (playerFast()) return n > 2 ? (n + 1) / 2 : n;
    return n;
}
// The gap between jobs of one kind under the throttle: 1.5 s backing off, double while fast.
double spawnPace(double s) {
    if (spawnThrottled()) return 1.5;
    if (playerFast()) return s * 2.0;
    return s;
}
// A recall job that brought NOTHING back (everything in range is waiting out of sight, or the caps
// are full) waits this long before it is posted again (v3.8). Without it the tick reposted a full-scan
// job four times a second for records that cannot be recalled yet.
const double kRecallIdle = 2.0;

// ---------------------------------------------------------------- jobs vs. the tick (v3.8)
// Kerosene runs one worker fiber for jobs and the tick on the main fiber, SAME thread, switching only
// at WAIT (jobs.cpp). A spawn job therefore gets preempted in the middle of a ViceHook spawn task, and
// until now the tick (or a menu callback) could clear or prune the very vectors the job is about to
// write into — v3.2's roadblock builder writes through g_blocks.back(), which is undefined behaviour on
// a vector someone else just emptied. That is the "addon local.deadcity faulted in job (access
// violation)" the owner's log shows twice in the 22:16 session (once 200 ms after the master switch
// went off, exactly when handBack() clears). Fix: every job announces itself, and every pass that
// STRUCTURALLY changes g_cars/g_traf/g_blocks/g_zoms/g_recs/g_vrecs — the tick's prune/cull/recall/
// memory housekeeping, the straggler net, handBack, the Clear button — waits for a quiet moment.
// The busy flag is time-capped: if a job ever faults without clearing it, housekeeping resumes by
// itself after kJobBusyMax instead of freezing the mod for the session.
const double kJobBusyMax = 20.0;
bool g_jobBusy = false;
double g_jobBusyAt = 0;
bool jobBusy() { return g_jobBusy && (g_tNow - g_jobBusyAt) < kJobBusyMax; }
struct JobGuard {
    JobGuard() { g_jobBusy = true; g_jobBusyAt = g_tNow; }
    ~JobGuard() { g_jobBusy = false; }
};

// Deferred clearing: what the menu asked for, applied by the tick when no job is in flight.
const int kClearCars = 1, kClearTraf = 2, kClearBlocks = 4, kClearZoms = 8;
const int kClearZomRecs = 16, kClearVehRecs = 32;
const int kClearAll = kClearCars | kClearTraf | kClearBlocks | kClearZoms;
int g_clearWant = 0;
void wantClear(int bits) { g_clearWant |= bits; }
void clearWantPass();  // defined with the clear functions; runs first thing in the tick
// v0.3.12 — the fresh-reset gate. enable -> disable -> enable must be a FULL reset (owner: "SHOULD
// RESET EVERYTHING NOTHING REMEMBERED NOTHING SPAWNED LIKE A FRESH ENABLE"). A disable that landed
// while a spawn job was in flight QUEUED its clear (handBack -> wantClear) instead of running it; the
// old applyAll() CANCELLED that queue (g_clearWant = 0), so the previous session's spawns AND its
// memories survived the re-enable, the counts read as met and no fresh prefill ran. Now a re-enable
// with anything still around sets this flag: the tick finishes the queued clear first, reaps any
// in-flight create that lands (the collector deletes instead of adopting while it is set), and only
// then starts the prefill. managerPass is gated on it, so nothing spawns into a half-cleared city.
// The reset also waits for the async create queue (g_pending) to drain — creates issued by the last
// session are reaped (deleted, not adopted) as they land while g_resetPending is set — so a quick
// enable -> disable -> enable never lets the previous prefill's in-flight cars pop into the fresh
// city. kResetMax is the safety valve: a create that never lands (the create system drowning) must
// not block the reset forever, so after kResetMax the reset completes on the spawns alone.
bool g_resetPending = false;
double g_resetAt = 0;
const double kResetMax = 30.0;

// Plain traffic-looking cars. Names are taken from Kerosene's data\vehicles.txt (the game's own
// validated model lists): Coupes & Sedans, SUVs & Pickups, Muscle, Vans & Buses. Police-only bases
// (buffalo, buffalo6, apc, riot, ...) live in the police table below instead. A model the game
// refuses is blacklisted after 3 failures (leonida's pattern) — nothing hard-fails.
Model g_civilians[] = {
    {"akane", modelKey("akane"), 0, 0},           {"animus", modelKey("animus"), 0, 0},
    {"arcturus", modelKey("arcturus"), 0, 0},     {"asterope2", modelKey("asterope2"), 0, 0},
    {"blista2", modelKey("blista2"), 0, 0},       {"bogan", modelKey("bogan"), 0, 0},
    {"chavosxs", modelKey("chavosxs"), 0, 0},     {"cypher", modelKey("cypher"), 0, 0},
    {"dominator7", modelKey("dominator7"), 0, 0},{"drafter", modelKey("drafter"), 0, 0},
    {"emperor", modelKey("emperor"), 0, 0},       {"feroci", modelKey("feroci"), 0, 0},
    {"fr36", modelKey("fr36"), 0, 0},             {"futo", modelKey("futo"), 0, 0},
    {"greta", modelKey("greta"), 0, 0},           {"grouse", modelKey("grouse"), 0, 0},
    {"hermes", modelKey("hermes"), 0, 0},         {"hustler", modelKey("hustler"), 0, 0},
    {"impaler5", modelKey("impaler5"), 0, 0},     {"intruder", modelKey("intruder"), 0, 0},
    {"jubilee", modelKey("jubilee"), 0, 0},       {"lowline", modelKey("lowline"), 0, 0},
    {"meritlx", modelKey("meritlx"), 0, 0},       {"paragon", modelKey("paragon"), 0, 0},
    {"penumbra", modelKey("penumbra"), 0, 0},     {"primo", modelKey("primo"), 0, 0},
    {"raiden", modelKey("raiden"), 0, 0},         {"schafter3", modelKey("schafter3"), 0, 0},
    {"schafters", modelKey("schafters"), 0, 0},  {"vstr", modelKey("vstr"), 0, 0},
    {"schutzen", modelKey("schutzen"), 0, 0},     {"slamvan", modelKey("slamvan"), 0, 0},
    {"stanier", modelKey("stanier"), 0, 0},       {"stanierg2", modelKey("stanierg2"), 0, 0},
    {"sugoi", modelKey("sugoi"), 0, 0},           {"sultan", modelKey("sultan"), 0, 0},
    {"tailgater2", modelKey("tailgater2"), 0, 0},{"toros", modelKey("toros"), 0, 0},
    {"vectre", modelKey("vectre"), 0, 0},         {"vigero3", modelKey("vigero3"), 0, 0},
    {"willard", modelKey("willard"), 0, 0},       {"windsor2", modelKey("windsor2"), 0, 0},
    {"zion2", modelKey("zion2"), 0, 0},
    {"aleutian", modelKey("aleutian"), 0, 0},     {"allander", modelKey("allander"), 0, 0},
    {"astron", modelKey("astron"), 0, 0},         {"baller2", modelKey("baller2"), 0, 0},
    {"baller8", modelKey("baller8"), 0, 0},       {"bison", modelKey("bison"), 0, 0},
    {"bison3800", modelKey("bison3800"), 0, 0},   {"bison900", modelKey("bison900"), 0, 0},
    {"bobcatxl", modelKey("bobcatxl"), 0, 0},     {"cavalcade3", modelKey("cavalcade3"), 0, 0},
    {"contender", modelKey("contender"), 0, 0},   {"declasse500", modelKey("declasse500"), 0, 0},
    {"dorado", modelKey("dorado"), 0, 0},         {"dubsta", modelKey("dubsta"), 0, 0},
    {"ganado", modelKey("ganado"), 0, 0},         {"granger", modelKey("granger"), 0, 0},
    {"hellion", modelKey("hellion"), 0, 0},       {"kamacho", modelKey("kamacho"), 0, 0},
    {"landstalker2", modelKey("landstalker2"), 0, 0},{"montagne", modelKey("montagne"), 0, 0},
    {"picador", modelKey("picador"), 0, 0},       {"rancher", modelKey("rancher"), 0, 0},
    {"rebel", modelKey("rebel"), 0, 0},           {"reblagts", modelKey("reblagts"), 0, 0},
    {"reclaimer", modelKey("reclaimer"), 0, 0},   {"riata", modelKey("riata"), 0, 0},
    {"sandking_4dr", modelKey("sandking_4dr"), 0, 0},{"sandkingxt", modelKey("sandkingxt"), 0, 0},
    {"walton", modelKey("walton"), 0, 0},         {"xls", modelKey("xls"), 0, 0},
    {"yosemite", modelKey("yosemite"), 0, 0},     {"yosemite1500", modelKey("yosemite1500"), 0, 0},
    {"buccaneer", modelKey("buccaneer"), 0, 0},   {"chino", modelKey("chino"), 0, 0},
    {"deviant", modelKey("deviant"), 0, 0},       {"dominator", modelKey("dominator"), 0, 0},
    {"dominator9", modelKey("dominator9"), 0, 0},{"phoenix", modelKey("phoenix"), 0, 0},
    {"ruiner", modelKey("ruiner"), 0, 0},         {"stallion", modelKey("stallion"), 0, 0},
    {"tulip", modelKey("tulip"), 0, 0},           {"vamos", modelKey("vamos"), 0, 0},
    {"burrito", modelKey("burrito"), 0, 0},       {"boxville", modelKey("boxville"), 0, 0},
    {"journey", modelKey("journey"), 0, 0},       {"minivan", modelKey("minivan"), 0, 0},
    {"moocher", modelKey("moocher"), 0, 0},       {"rumpo", modelKey("rumpo"), 0, 0},
    {"speedo", modelKey("speedo"), 0, 0},         {"taco", modelKey("taco"), 0, 0},
    {"youga2", modelKey("youga2"), 0, 0},
};

// Police vehicles: base model + the police preset the game itself lists for it (Kerosene's
// data\vehicles.txt "Police & Service"; the apply-native was checked in game by Kerosene's
// vehpresets). Cop cars and military cars ONLY (owner, 2026-12-18: a coast-guard boat and a
// "massive long iron thing" turned up in a roadblock) — boats (rhode), the trucks/tanks
// (brigade, riot, apc), helicopters, taxis, the ambulance and the three bodyless presets
// (0x526BC3A0, 0x6459677B, 0x691E2C3B — Kerosene vehpresets.cpp) are excluded. Every key below
// was re-verified against Kerosene's vehicles.txt on 2026-12-18 (murmur3 x64_128 lo64 of the
// name; patriot3's "Military Patriot" row lists the same key explicitly, presets 0x17F1455E).
Model g_police[] = {
    {"buffalo6", 0x006FB8715D528CAEULL, 0x845C4327u, 0},
    {"buffalo", 0x4A107770FE63D53AULL, 0x1FD2CC6Cu, 0},
    {"gauntlet4", 0x1E4C5B339626C217ULL, 0x087D0BC4u, 0},
    {"granger", 0x1226EFAFEE3CCE80ULL, 0xF6263CCAu, 0},
    {"lowline", 0xE72C86983FEF4C16ULL, 0x25A217E7u, 0},
    {"montagne", 0xAB8A9425D879B1C4ULL, 0xB6213FB3u, 0},
    {"landstalker2", 0x0969E976D376E60BULL, 0x82D4A58Cu, 0},
    {"stanierg2", 0xBF0A70C52349C98FULL, 0x8BDE041Cu, 0},
    {"bison1800", 0x090032E09079F6FEULL, 0x272B583Fu, 0},
    {"blast", 0xFDA9BEA1D416F987ULL, 0x825481B7u, 0},
    {"coquette4", 0x96F79E5E3405B7E9ULL, 0x5E3E0034u, 0},
    {"tempesta", 0xC5DFEB180225A12AULL, 0xAA5C6802u, 0},
    {"patriot3", 0x4F973E5E23201EB3ULL, 0x17F1455Eu, 0},  // Military Patriot — variant key from vehicles.txt
};

// Roadblock props: barriers, cones/drums and barrels, every name verified in game by Kerosene's
// data\objects.txt (the "Roadworks & Barriers" and "Crates, Bins & Containers" categories, read
// from a running 1.0.2.1 and confirmed with IS_MODEL_VALID). Owner, 2026-12-18: concrete,
// plastic, barricades, barrels and the usual roadblock stuff ONLY — the metal barrier and the
// impact barrier came out after a "massive long iron thing" turned up in a roadblock. Props are
// not rotated (see the roadblock section): the barrier row spans the road instead of relying on
// each prop's yaw.
Model g_barriers[] = {
    {"prop_am_barrier_concrete_01a", modelKey("prop_am_barrier_concrete_01a"), 0, 0},
    {"prop_am_barrier_concrete_02a", modelKey("prop_am_barrier_concrete_02a"), 0, 0},
    {"prop_am_barrier_concrete_03a", modelKey("prop_am_barrier_concrete_03a"), 0, 0},
    {"prop_am_barrier_plastic_01a", modelKey("prop_am_barrier_plastic_01a"), 0, 0},
    {"prop_am_trafficbarricade_01a", modelKey("prop_am_trafficbarricade_01a"), 0, 0},
    {"prop_am_trafficbarricade_02a", modelKey("prop_am_trafficbarricade_02a"), 0, 0},
};
Model g_coneProps[] = {
    {"prop_am_roadcone_01a", modelKey("prop_am_roadcone_01a"), 0, 0},
    {"prop_am_roadcone_02a", modelKey("prop_am_roadcone_02a"), 0, 0},
    {"prop_am_trafficdrum_01a", modelKey("prop_am_trafficdrum_01a"), 0, 0},
    {"prop_am_barrel_metal_01a", modelKey("prop_am_barrel_metal_01a"), 0, 0},
    {"prop_am_barrel_plastic_01a", modelKey("prop_am_barrel_plastic_01a"), 0, 0},
};

// Zombie peds: the three "Arcade Zombie" models leonida-undead ships (keys checked against its
// tables; the same names are in Kerosene's peds.txt under "Arcade Games", "Beat 'Em Up: Zombie").
// ag_beuz_m_01 ("Male 2") is the fat, hulk-like one — it gets the lowest spawn rate. The table is
// in the order of the three rate settings below (Male 1, Female 1, Male 2 fat).
struct ZModel { const char* name; uint64_t key; int fails; };
ZModel g_zombieModels[] = {
    {"ag_beuz_m_00", 0xFBC06C02C6060292ULL, 0},
    {"ag_beuz_f_00", 0xCF33E8150110E5C8ULL, 0},
    {"ag_beuz_m_01", 0x45AB7E764CE674A0ULL, 0},
};
// Relative weights (NOT absolute percents): pickZom normalizes them internally to 100%, so any values
// work — 50/50/5 means ~48% male / ~48% female / ~5% fat, 70/80/30 means ~39%/~44%/~17% (owner,
// 2026-12-20: "internal it shoukd recalc and output 100% ... when i do like 70,80,30 internal
// recalculate it to be usable"). Defaults 50/50/5: the fat ag_beuz_m_01 kept rare.
int g_zomRate[3] = {50, 50, 5};  // Male 1 / Female 1 / Male 2 (the fat one)

uint32_t g_rng = 0x243F6A88u;
uint32_t rnd() { g_rng ^= g_rng << 13; g_rng ^= g_rng >> 17; g_rng ^= g_rng << 5; return g_rng; }
int rndInt(int lo, int hi) { return lo + (int)(rnd() % (uint32_t)(hi - lo + 1)); }
float rndF(float lo, float hi) { return lo + (hi - lo) * ((float)(rnd() >> 8) / 16777216.0f); }

// ---------------------------------------------------------------- game helpers
bool exists(const Entity& e) { return e.valid() && ENTITY::DOES_ENTITY_EXIST(e) != 0; }
Vector3 coords(const Entity& e) { return ENTITY::GET_ENTITY_COORDS(e, FALSE); }
float dist(const Vector3& a, const Vector3& b) {
    const float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}
Ped me() { return PLAYER::PLAYER_PED_ID(); }
Vehicle myVehicle() { return PED::GET_VEHICLE_PED_IS_USING(me(), FALSE); }

// The DELETE_* natives take the address of a reference and clear it (Kerosene game.cpp, leonida).
bool deleteEntity(Entity& e) {
    if (!exists(e)) { e = Entity{}; return true; }
    if (e == me()) return false;  // never the player
    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(e, TRUE, TRUE);
    Entity ref = e;
    if (ENTITY::IS_ENTITY_A_PED(ref)) PED::DELETE_PED(reinterpret_cast<Any>(&ref));
    else if (ENTITY::IS_ENTITY_A_VEHICLE(ref)) VEHICLE::DELETE_VEHICLE(reinterpret_cast<Any>(&ref));
    else ENTITY::DELETE_ENTITY(reinterpret_cast<Any>(&ref));
    if (exists(e)) {
        ref = e;
        ENTITY::DELETE_ENTITY(reinterpret_cast<Any>(&ref));
    }
    const bool gone = !exists(e);
    if (gone) e = Entity{};
    return gone;
}

bool groundZ(float x, float y, float fromZ, float* z) {
    Vector3 at;
    at.x = x; at.y = y; at.z = fromZ;
    alignas(16) float found[4] = {};
    alignas(16) float normal[4] = {};
    if (!MISC::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD(at, reinterpret_cast<Any>(found), reinterpret_cast<Any>(normal)))
        return false;
    *z = found[0];
    return found[0] == found[0];  // NaN check (leonida)
}

// A spot counts as water when its ground sits at or below the local water surface. GET_WATER_HEIGHT_NO_WAVES
// (the SDK's WATER namespace, the same native Kerosene's teleport.cpp waterAt uses — h[0] is the
// surface) reports the surface height where there is water; over dry land it reports nothing or a
// level far below the ground, so the comparison fails open — a pier deck or a bridge road over the
// sea stays valid (its ground is ABOVE the surface). This is what keeps the placement probes out of
// the ocean: a car (or zombie) placed where the ground is submerged floats or wades (owner,
// 2026-12-18: cars spawning in the water). The waterline band catches the ground probe reporting
// the sea surface itself — a car placed exactly there still wades, so it counts as water too.
bool inWater(float x, float y, float gz) {
    Vector3 at;
    at.x = x; at.y = y; at.z = gz;
    alignas(16) float h[4] = {};
    if (!WATER::GET_WATER_HEIGHT_NO_WAVES(at, reinterpret_cast<Any>(h))) return false;
    const float w = h[0];
    if (!(w == w) || w < -20.f || w > 300.f) return false;  // NaN-safe + Kerosene's sanity band
    return w > gz + 0.3f || fabsf(w - gz) <= 0.3f;  // submerged, or right at the waterline
}

// ---------------------------------------------------------------- nearby entities (item sets)
// leonida's nearPoint: _GET_ENTITIES_NEAR_POINT fills an item set; the argument order of
// GET_INDEXED_ITEM_IN_ITEMSET is not documented, so both are tried and the working one cached.
int g_itemOrder = 0;
struct Found { std::vector<Entity> peds, vehs; };

void collectType(int set, int type, const Vector3& c, float r, std::vector<Entity>& into) {
    ENTITY::_GET_ENTITIES_NEAR_POINT(c, r, set, type);
    const int size = ITEMSET::GET_ITEMSET_SIZE(set);
    for (int i = 0; i < size && i < 800; ++i) {  // 800, as leonida's nearPoint caps its item-set loop
        Entity e{};
        if (g_itemOrder) {
            const int item = g_itemOrder == 1 ? ITEMSET::GET_INDEXED_ITEM_IN_ITEMSET(i, set)
                                              : ITEMSET::GET_INDEXED_ITEM_IN_ITEMSET(set, i);
            e = type == 2 ? MISC::_GET_VEHICLE_FROM_INDEXED_ITEM(item) : MISC::_GET_PED_FROM_INDEXED_ITEM(item);
        } else {
            for (int order : {1, 2}) {
                const int item = order == 1 ? ITEMSET::GET_INDEXED_ITEM_IN_ITEMSET(i, set)
                                            : ITEMSET::GET_INDEXED_ITEM_IN_ITEMSET(set, i);
                e = type == 2 ? MISC::_GET_VEHICLE_FROM_INDEXED_ITEM(item) : MISC::_GET_PED_FROM_INDEXED_ITEM(item);
                if (exists(e)) { g_itemOrder = order; break; }
            }
        }
        if (e.valid() && exists(e) && dist(coords(e), c) <= r && into.size() < 800) into.push_back(e);
    }
}

Found nearPoint(const Vector3& c, float r, bool wantPeds, bool wantVehs) {
    Found out;
    if (wantPeds) {
        const int set = ITEMSET::CREATE_ITEMSET(TRUE);
        if (set > 0) { collectType(set, 1, c, r, out.peds); ITEMSET::DESTROY_ITEMSET(set); }
    }
    if (wantVehs) {
        const int set = ITEMSET::CREATE_ITEMSET(TRUE);
        if (set > 0) { collectType(set, 2, c, r, out.vehs); ITEMSET::DESTROY_ITEMSET(set); }
    }
    return out;
}

// ---------------------------------------------------------------- the game's own nearby lists
// GET_PED_NEARBY_PEDS / _VEHICLES don't fill the buffer you pass: they write a pointer to the game's own
// managed array into its first cell (Kerosene's game.cpp, seen in game on 1.0.2.1: the array object is
// {type, ?, count, ?, element type, then 16-byte entity references from qword 5}). Every reference is
// re-checked before use, and if the array isn't there on this build the scan simply finds nothing — the
// item-set query stays the primary source, so this can only add catches, never miss what it caught before.
bool readablePtr(uint64_t p, size_t n) {
    if (p < 0x10000 || p + n < p) return false;
    MEMORY_BASIC_INFORMATION mi;
    for (uint64_t q = p & ~0xFFFull; q < p + n; q += 0x1000)
        if (!VirtualQuery(reinterpret_cast<void*>(q), &mi, sizeof(mi)) || mi.State != MEM_COMMIT ||
            (mi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) || !(mi.Protect & 0xEE))
            return false;
    return true;
}

template <typename Fill, typename Accept>
bool scanManaged(Fill fill, Accept accept) {
    alignas(16) uint64_t buf[8] = {};
    fill(reinterpret_cast<Any>(buf));
    const uint64_t arr = buf[0];
    if (!readablePtr(arr, 0x30)) return false;
    const uint64_t* q = reinterpret_cast<const uint64_t*>(arr);
    const uint64_t count = q[2];
    if (count > 512) return false;
    if (count == 0) return true;
    if (!readablePtr(arr + 0x28, (size_t)count * 16)) return false;
    for (uint64_t i = 0; i < count; ++i) {
        Entity e;
        e.a = q[5 + i * 2];
        e.b = q[6 + i * 2];
        if (e.valid()) accept(e);
    }
    return true;
}

// ---------------------------------------------------------------- spawn tracking
// Every vehicle spawn now carries the model it came from and its exact dress state (Car State
// health, burst tyre, open door) — the Vehicle Memory records (v2.5) restore all of it, so the
// car that left is the car that comes back.
struct Car {
    Vehicle v;
    bool police;
    Model* m = nullptr;
    bool fixed = true;
    int burstTyre = -1;
    int openDoor = -1;
    bool adopted = false;  // v3.8: the game's own parked car, taken over in place (not spawned by us)
};
// An abandoned car sitting on a street: no driver, no engine, no drive task. Its velocity is zero
// only because nothing moves it — never locked — so full physics stay: a hit sends it rolling.
struct Traf {
    Vehicle v;
    Model* m = nullptr;
    bool fixed = true;
    int burstTyre = -1;
    int openDoor = -1;
};
// One police roadblock: a police car angled across the road plus a row of barrier props and cones
// — no cops, no peds, engines off (owner: "just the cars/props"). Mission entities like every
// other spawn, so the sweep and the game's cleanup leave them alone.
struct Block {
    Vehicle car;
    Model* m = nullptr;
    bool fixed = true;
    int burstTyre = -1;
    int openDoor = -1;
    Entity props[6];
    Model* pmodel[6] = {};
    int nProps = 0;  // v0.3.22: was a bare `int nProps;` — a default-initialized `Block b;` (recallBlock)
                     // left it INDETERMINATE, and `b.props[garbage]` wrote off the stack (the AV that
                     // killed the standalone worker fiber). Now every `Block b;` starts it at 0.
    int tag = 0;  // v3.8: stable identity for the spot cache (a block never blocks its own build)
    double bornAt = 0;  // 0.3.9: when the record was pushed (issue time) — an EMPTY block whose
                        // creates were refused or are still in flight is erased after a grace period
                        // (blockPass); a late create re-creates it through blockEnsure.
};
struct Zom {
    Ped p;
    ZModel* m = nullptr;  // the model this zombie is — saved into its record when it sleeps (v2.4)
    int state;            // 0 wander, 1 alert (running to the noise), 2 fight
    double nextTask;
    bool dead = false;    // a killed zombie: its body stays on the ground
    double diedAt = 0;    // when it fell, for the corpse cap (oldest first out)
    Vector3 noisePos;
    Vector3 lastSeen;       // where it last saw the player: the target when it loses sight of you
    double lastSeenAt = 0;  // when it last saw you (two seconds of blindness drops it out of the fight)
    double notifiedAt = 0;  // when it was last alerted (shot, engine, sighting): the 10 s give-up clock
};

// Bodies stay on the ground, but not forever: past this many corpses the oldest are removed, and
// any body older than kCorpseAge goes regardless of count. Leonida clears its dead after 6 s;
// Dead City keeps them longer for the atmosphere, but never forever — lying bodies are peds too.
const int kMaxCorpses = 25;
const double kCorpseAge = 90.0;
// Hard ceiling on living zombies. This build does NOT take hundreds of active peds: with 300
// wandering in a tight 25..80 m ring the game crashed within seconds of enabling (owner,
// 2026-12-17). Both references stay far lower — leonida-undead (a zombie game on this exact
// build) caps alive-at-once at 16 (zombie.cpp g_maxAlive, paced one spawn per 0.45..1.6 s) and
// Kerosene's Zombie Mode at 40 (sandbox.cpp) — so the Zombie Count setting tops out at 200 and
// the ceiling must never sit below the setting's max. v2.5 raised 100 -> 200 on the owner's ask
// for a livelier city (2026-12-18): the paced arrival and the wider ring of v2.3 are what hold.
const int kZomHardCap = 200;
// v0.3.14: the game's PER-SCRIPT ped-ownership ceiling — the real limit on how many zombies Dead City
// can keep. Every create Dead City issues comes from ONE script thread (the worker fiber), and the game
// stops a single script at the peds it owns as mission entities. ViceHook 0.27.0 refuses past it with
// "this script already owns 143/148 peds, the most the game lets one script own" (owner's 2026-12-20
// log), and its SDK (main.h) documents the stop at ~120 owned peds / 98 vehicles on this build. The
// owner's Zombie Count of 150 (+ up to 25 corpses) sits past that ceiling: the creates get refused, the
// refusals were counted as MODEL failures (blacklisting all three zombie models and discarding the
// memories — "recall: ag_beuz_* refused 3x — memory forgotten"), and the two 0x11E63C4 crashes (123 and
// 148 owned mission peds, both ~2-3 min into the enable prefill, 100 mission vehicles) track the
// owned-ped count. So Dead City now keeps its TOTAL owned peds — living + corpses + creates in flight —
// at or below this budget. The Zombie Count setting still caps the LIVING count; this caps what the one
// script may own. (Owner, 2026-12-20: "crashed short after enabling ... to much zombies spawning at once".)
// v0.3.15: 110 -> 96. The 0.3.14 session proved 110 was correct arithmetic on a WRONG count: ownedPeds()
// undercounted by ~40 because sleeping/culled peds were erased from g_zoms WITHOUT being deleted, so they
// stayed owned by the script while the estimate no longer saw them ("this script already owns 148 peds"
// against a 110 budget). The leak is fixed this release (sleepers and culled peds are now deleted — they
// were never reclaimed anyway, the recall respawns a fresh ped). 96 keeps a wide margin under the ~120
// stop and the ~123 crash against any residual estimate gap (a corpse pruned out of the list, a ped the
// game deleted under us between passes) while still being far beyond leonida's 16 / Kerosene's 40.
const int kPedOwnBudget = 96;
// v0.3.17: the same per-script ceiling on the VEHICLE side (owner's 2026-12-20 17:22 log: "spawnVehicle:
// refused: this script already owns 98/100 vehicles, the most the game lets one script own" — the vehicle
// twin of the ped leak above; ViceHook's SDK documents the stop at ~98 owned vehicles). Parked (100) +
// traffic (150) + roadblock cars + ADOPTED cars (they are mission entities too) + recalls all compete for
// the one script's ~98-vehicle allowance; past it every create is refused, the sync fallbacks burn 300
// frames per refusal, and the refusals were counted as MODEL failures ("vehicle recall: spawnVehicle
// refused asterope2 (blacklisted)"). Dead City now keeps its TOTAL owned vehicles — every car it holds +
// vehicle creates in flight — at or below this budget. The Car/Traffic Count settings still cap their own
// kinds; this caps what the one script may own in total (the status can read "90 of 100" — the game's
// limit, exactly like the zombie budget's "96 of 150").
const int kVehOwnBudget = 90;
// ---------------------------------------------------------------- zombie memory (v2.4)
// The dead belong to places, not to the player (owner, 2026-12-17): "track / store the last
// position + model of each zombie that's too far away -> disable it, and if the player comes
// back they get enabled/shown again." A ped beyond kRecSleepR is deactivated into a record —
// where it was, which model, whether it fell there — and a record within kRecWakeR is
// re-enabled at that exact spot, out of sight if possible. The two radii hysteresis the
// boundary so a zombie standing at the edge does not flicker between ped and record.
const float kRecSleepR = 330.f;    // metres: past this a zombie's ped sleeps into a record (v3.3: was
                                   // 250 — the spawn ring moved out to 230-270, so anything nearer
                                   // than this must NOT be culled the moment it spawns)
const float kRecWakeR = 280.f;     // metres: within this a record is re-enabled (paced, out of sight)
                                   // (v3.3: was 200 — a knot formed at 230-270 must wake immediately)
// Discovery: the city is not refilled at your feet — move kDiscoverMove metres with nothing
// known (ped or record) within kDiscoverR and fresh knots form ahead on the ~100-150 m ring
// (owner 2026-12-20: "it should SPAWN 100M AWAY"; was the 230..270 m circle, v3.3 — out there the
// ped models never streamed while driving and the dead counted but stayed invisible). The enable
// fill (four close knots, 20..70 m, pre-aged) is the exception: it fills the area around the player
// the moment the switch is flipped.
// v3.0 (owner, 2026-12-18: "when i drive away there is almost nothing that spawn — mostly only
// in the area where i enable the addon"): 250 -> 150 m, and discovery now forms up to TWO knots
// (memoryPass). The old gate made a new knot a rare event — one small knot per 250 m — so the
// city drained into memories and the streets ahead stayed empty.
const float kDiscoverMove = 150.f;
const float kDiscoverR = 280.f;  // v3.3: was 200 — a knot formed at 230-270 must count as "known"
const double kRegrowEvery = 120.0;  // seconds between regrowth knots (Zombie Regrowth toggle, default on since v0.3.16)
const int kMaxRecs = 300;           // dormant records remembered; past this the farthest is forgotten
// The out-of-sight gate is BOUNDED (v2.5 fix, owner 2026-12-18: "no zombies are coming"). A record
// only waits for its line of sight to be blocked while it is close enough to notice (kRecPopR) AND
// fresh (slept within kRecWaitMax): on an open street nothing ever blocks the line, so an unbounded
// gate held every record forever and the city emptied into memories that never came back. Beyond
// the pop radius a re-enabled zombie is a speck — it can materialise in view without being seen.
const float kRecPopR = 80.f;
const double kRecWaitMax = 15.0;
struct ZRec {
    Vector3 pos{};        // where the zombie was when its ped slept — or where the body fell
    ZModel* m = nullptr;  // the exact model: the fat one that fell is the fat one that is re-laid
    bool dead = false;    // a corpse record: re-laid as a body, exactly where it fell
    double diedAt = 0;
    double sleptAt = 0;   // when the record was created (the bounded-gate clock)
};
std::vector<ZRec> g_recs;
Vector3 g_lastDiscover{};   // where the last knot was discovered/seeded: the move-from point
bool g_hasDiscover = false; // the first knots of the session have been seeded
double g_lastRegrow = 0;    // when the last regrowth knot formed
std::vector<Car> g_cars;
std::vector<Traf> g_traf;
std::vector<Block> g_blocks;
std::vector<Zom> g_zoms;
int g_carsAlive = 0, g_trafAlive = 0, g_blocksAlive = 0, g_zomsAlive = 0, g_zomsDown = 0;

// ---------------------------------------------------------------- vehicle memory (v2.5)
// The cars belong to places too (owner, 2026-12-18 — "cars pop in when I rotate the camera"):
// every fresh vehicle spawns 180..230 m out (traffic 150+; v0.3.17), never at your feet, and anything culled for distance
// is disabled into a record — its spot, heading, model, damage state, burst tyre, open door, and
// for roadblocks every prop's spot and model — then restored EXACTLY where it stood when the
// player comes back within kVehWakeR, out of sight if possible. The zombie memory's recipe
// (hysteresis between the sleep and wake radii, a paced recall job, the pointSeen gate, the
// fail-safe 3x blacklist) applied to vehicles. A vehicle that fell out of the world — destroyed —
// is NOT remembered: destroyed stays destroyed.
const float kVehWakeR = 250.f;  // metres: within this a record is recalled (paced, out of sight)
const int kMaxVRecs = 200;      // dormant vehicle records remembered; past this the farthest is forgotten
// The cull radii live here because the memory is defined by them: a vehicle is remembered at the
// moment it is culled for distance. Traffic and roadblocks share the same 300 m.
const float kTrafCull = 300.f;   // abandoned traffic recycled beyond this
const float kBlockCull = 300.f;  // roadblocks recycled beyond this

// v3.1 (owner, 2026-12-19): "when you spawn parked cars/empty cars on streets -> make sure to spawn
// them a TINY bit above the road to prevent CLIPPING and PHYSICS glitches". Street spawns place the
// car kSpawnLift above the REAL ground (surfaceZ — the node's z is a hint, not the tarmac), so it
// drops the last few centimetres and settles instead of intersecting the road mesh and being shoved
// out by the physics solver. Recalled cars get the same lift: their recorded spot is where they
// settled, so the lift only means they fall back into exactly the same place.
const float kSpawnLift = 0.6f;
// The vehicle out-of-sight gate is bounded the same way the zombie one is (v2.5): only close
// records (kVehPopR — a car is bigger than a zombie, so the radius is smaller) wait for a blocked
// line of sight, and only while fresh (kRecWaitMax). An unbounded gate never fired on an open
// street: remembered cars and roadblocks waited forever and the city drained into memories.
const float kVehPopR = 60.f;
struct VRec {
    Vector3 pos{};       // where the vehicle stood when it was culled for distance
    float heading = 0.f;
    Model* m = nullptr;  // the car's model — the roadblock's police car
    uint8_t kind = 0;    // 0 parked car, 1 traffic car, 2 roadblock
    bool fixed = true;   // its dress state: pristine, or battered with the same burst tyre
    int8_t burstTyre = -1;
    int8_t openDoor = -1;  // the door, bonnet or trunk left hanging open, if any
    uint8_t nProps = 0;    // roadblock only: the barrier row and cones, exactly as they stood
    Vector3 propPos[6];
    Model* propModel[6] = {};
    // v0.3.19 (owner: "store the rotation pos when respawning them after player revisits"): each
    // prop's EXACT rotation as it stood when it was culled — read with GET_ENTITY_ROTATION(e, 2) and
    // written back with SET_ENTITY_ROTATION(e, rot, 2, TRUE), the same matched pair ViceHook's own
    // menu uses on this build, so the units cancel and the round-trip is exact (no degrees/radians
    // guess — the item-15 "props are not rotated" trap was about setting rotation FROM a heading,
    // which this is not). A prop the player knocked over comes back over the way it fell.
    Vector3 propRot[6];
    double sleptAt = 0;    // when the record was created (the bounded-gate clock)
};
std::vector<VRec> g_vrecs;

// The city forgets its farthest vehicle memory past kMaxVRecs — the same rule as trimRecs.
void trimVrecs(const Vector3& pc) {
    while ((int)g_vrecs.size() > kMaxVRecs) {
        size_t worst = 0;
        float worstD = -1.f;
        for (size_t i = 0; i < g_vrecs.size(); ++i) {
            const float d = dist(g_vrecs[i].pos, pc);
            if (d > worstD) { worstD = d; worst = i; }
        }
        g_vrecs.erase(g_vrecs.begin() + (long)worst);
    }
}
// Writes one vehicle record from a live car at the moment it is culled for distance: the spot,
// the heading it actually ended up with, the model and the exact dress state. A destroyed car
// (health at or below zero — a burnt hull) is NOT remembered: destroyed stays destroyed.
void rememberCar(const Vehicle& v, Model* m, int kind, bool fixed, int burstTyre, int openDoor) {
    if (!m || !exists(v)) return;
    if (ENTITY::GET_ENTITY_HEALTH(v) <= 0) return;
    VRec r;
    r.pos = coords(v);
    r.heading = ENTITY::GET_ENTITY_HEADING(v);
    r.m = m;
    r.kind = (uint8_t)kind;
    r.fixed = fixed;
    r.burstTyre = (int8_t)burstTyre;
    r.openDoor = (int8_t)openDoor;
    r.sleptAt = g_tNow;
    g_vrecs.push_back(r);
    trimVrecs(coords(me()));
}
// A whole roadblock into one record: the car as it stands, plus every prop's live position and
// model (the props may have been shoved since the spawn — the record keeps what is actually there).
// A burnt-out car is remembered without the car (the barrier row survives as debris worth keeping);
// a record with no car and no props is not worth a slot.
void rememberBlock(const Block& b) {
    if (!exists(b.car) && b.nProps == 0) return;
    VRec r;
    r.kind = 2;
    if (exists(b.car) && ENTITY::GET_ENTITY_HEALTH(b.car) > 0) {
        r.pos = coords(b.car);
        r.heading = ENTITY::GET_ENTITY_HEADING(b.car);
        r.m = b.m;
        r.fixed = b.fixed;
        r.burstTyre = (int8_t)b.burstTyre;
        r.openDoor = (int8_t)b.openDoor;
    }
    for (int k = 0; k < b.nProps && k < 6; ++k) {
        if (!b.pmodel[k] || !exists(b.props[k])) continue;
        if (r.nProps == 0 && !r.m) r.pos = coords(b.props[k]);  // debris-only: the wake check needs a spot
        r.propPos[r.nProps] = coords(b.props[k]);
        r.propModel[r.nProps] = b.pmodel[k];
        r.propRot[r.nProps] = ENTITY::GET_ENTITY_ROTATION(b.props[k], 2);  // v0.3.19: the exact rotation it stood at
        ++r.nProps;
    }
    if (!r.m && r.nProps == 0) return;  // nothing left to remember
    r.sleptAt = g_tNow;
    g_vrecs.push_back(r);
    trimVrecs(coords(me()));
}
// Clears one kind's records — called by the feature's own clear (toggle off, Clear My Spawns,
// hand-back): like the zombie memories, what is cleared is forgotten.
void discardVrecs(int kind) {
    g_vrecs.erase(std::remove_if(g_vrecs.begin(), g_vrecs.end(),
                                 [kind](const VRec& r) { return r.kind == (uint8_t)kind; }),
                  g_vrecs.end());
}
int vrecsOf(int kind) {
    int n = 0;
    for (const VRec& r : g_vrecs)
        if (r.kind == (uint8_t)kind) ++n;
    return n;
}
// The spot-occupancy gap (v2.7, the owner's "multiple cars spawn at the same location in each
// other and burst them out"): two cars closer than this overlap and the physics solver bursts them
// apart. Cars are ~2 m wide; 3.5 m centre-to-centre keeps every fresh spawn and every recall off a
// spot that is already taken — by a live car, by the player's own, or by a remembered car that is
// on its way back to that exact spot.
const float kSpotGap = 3.5f;
// v2.9: a roadblock barrier, cone or barrel this close to a car centre clips it — the props are not
// cars, so the car checks below miss them and a fresh car could spawn straight through a barrier.
// 2.5 m keeps every spawned car clear of every prop, live and remembered.
const float kPropGap = 2.5f;

// ---------------------------------------------------------------- the async create pipeline (0.3.9)
// One in-flight entity create. The batches below ISSUE these (fire the game's create native, pin the
// task, queue it — no waiting); the tick's collectCreates() reaps the finished ones and adopts or
// deletes them. The struct carries everything an adoption needs (the model, the spot, the dress, the
// memory record to re-insert if the game refuses) so nothing has to be looked up later.
enum {
    CK_CAR_FRESH,      // a parked car (spawnCarBatch)
    CK_TRAF_FRESH,     // an abandoned traffic car (spawnTrafficBatch)
    CK_BLK_FRESH_CAR,  // a roadblock's police car (spawnBlockBatch)
    CK_BLK_FRESH_PROP, // a roadblock barrier / cone (spawnBlockBatch)
    CK_ZOM_FRESH,      // a wandering zombie (spawnZomBatch)
    CK_ZOM_WAVE,       // a wave zombie running at the noise (spawnWaveBatch)
    CK_ZOM_RECALL,     // a remembered zombie re-enabled (recallBatch)
    CK_VEH_RECALL,     // a remembered car re-enabled (vehRecallBatch, kinds 0/1)
    CK_BLK_RECALL_CAR, // a remembered roadblock's car (vehRecallBatch, kind 2)
    CK_BLK_RECALL_PROP // a remembered roadblock prop (vehRecallBatch, kind 2)
};
struct Pending {
    int kind = 0;
    Model* model = nullptr;  // ZModel* for the zombie kinds (both carry name/key/fails)
    Vector3 pos{};
    float heading = 0.f;
    Vector3 propRot{};      // v0.3.19 CK_BLK_RECALL_PROP: the prop's saved rotation, restored on landing
    // Per-kind payload — only the fields the kind reads are meaningful:
    Vehicle replace{};      // CK_CAR_FRESH: the ambient car deleted when the new one lands
    bool police = false;    // CK_CAR_FRESH: the police roll (preset + Car.police)
    int blockTag = 0;       // CK_BLK_*: the block record this part belongs to
    Vector3 noise{};        // CK_ZOM_WAVE: where the noise was
    bool wasDead = false;   // CK_ZOM_RECALL: re-lay the body exactly where it fell
    uint8_t recKind = 0;    // CK_VEH_RECALL: 0 parked / 1 traffic
    bool fixed = true;      // recall dress state
    int burstTyre = -1;
    int openDoor = -1;
    ZRec zrec{};            // CK_ZOM_RECALL: the record — re-inserted if the game refuses
    VRec vrec{};            // CK_VEH_RECALL / CK_BLK_RECALL_*: the same
    // Engine state:
    uint64_t task = 0;        // the create native's return — the game's task object
    uint64_t holder[4] = {};  // the strong-handle holder (holder[0] = the handle, 0 = unpinned)
    double issuedAt = 0;
    double lateAt = 0;        // > 0: still running past kLateSec — on the late list
};
std::vector<Pending> g_pending;

// ---------------------------------------------------------------- spot occupancy cache (v3.8)
// spotFree() used to walk the live lists with a native call per entity (exists() + coords() are both
// natives) — about 800 calls per query. That is fine once per spawn, but managerPass asked it twice
// more per frame: vehPendingCount() ran it for every in-range record, three kinds per tick, and the
// recall-post check did the same. With ~150 records in range that is over 100 000 native calls PER
// FRAME, and the owner's 22:16 log shows the result: "tick took" climbing from 5 ms to 120 ms as the
// session filled up — an 8 fps stutter that starves the streaming and spawn systems, which is the
// other half of "nothing spawns after driving around". The cache holds one (x, y) per occupied spot,
// rebuilt from the live lists at most every kSpotCacheSec and appended to in place whenever something
// spawns, so a query is pure arithmetic. Records need no cache: a VRec already stores its position.
// A 0.2 s-old position is good enough for spacing decisions — cars that move on their own were hit.
struct SpotPt {
    float x, y;
    uint8_t prop;  // 1 = a roadblock prop (enforces kPropGap), 0 = a car (enforces the caller's minDist)
    int tag;       // the owning block's tag (0 = not a block) so a block never blocks its own build
};
std::vector<SpotPt> g_spot;
double g_spotAt = -1e9;
bool g_spotDirty = true;
int g_tagSeq = 0;
const double kSpotCacheSec = 0.2;

void spotRebuild() {
    g_spot.clear();
    for (const Car& c : g_cars)
        if (exists(c.v)) { const Vector3 p = coords(c.v); g_spot.push_back({p.x, p.y, 0, 0}); }
    for (const Traf& t : g_traf)
        if (exists(t.v)) { const Vector3 p = coords(t.v); g_spot.push_back({p.x, p.y, 0, 0}); }
    for (const Block& b : g_blocks) {
        if (exists(b.car)) { const Vector3 p = coords(b.car); g_spot.push_back({p.x, p.y, 0, b.tag}); }
        for (int k = 0; k < b.nProps; ++k)
            if (exists(b.props[k])) {
                const Vector3 p = coords(b.props[k]);
                g_spot.push_back({p.x, p.y, 1, b.tag});
            }
    }
    const Vehicle mv = myVehicle();
    if (mv.valid() && exists(mv)) { const Vector3 p = coords(mv); g_spot.push_back({p.x, p.y, 0, 0}); }
    const Vehicle lv = PLAYER::GET_PLAYERS_LAST_VEHICLE();
    if (lv.valid() && exists(lv)) { const Vector3 p = coords(lv); g_spot.push_back({p.x, p.y, 0, 0}); }
    // v0.3.9: in-flight creates reserve their spots too. The entity does not exist yet (the create
    // task is still running), so a rebuild from the live lists would drop the reservation and a
    // fresh spawn could take the spot out from under a car that is still streaming — the two would
    // then land on top of each other and burst apart (the v2.7 problem, reborn).
    for (const Pending& p : g_pending) {
        const bool prop = (p.kind == CK_BLK_FRESH_PROP || p.kind == CK_BLK_RECALL_PROP);
        g_spot.push_back({p.pos.x, p.pos.y, static_cast<uint8_t>(prop ? 1 : 0), p.blockTag});
    }
    g_spotAt = g_tNow;
    g_spotDirty = false;
}
// Something appeared that the next query must see (a spawn the lists already hold, or a car adopted
// from the game's fleet): push its spot straight into the cache instead of rebuilding it.
void spotPush(const Vector3& at, bool prop = false, int tag = 0) {
    g_spot.push_back({at.x, at.y, static_cast<uint8_t>(prop ? 1 : 0), tag});
}
// Something vanished (deleted, cleared, culled): the cache may hold a ghost spot. Rather than hunt the
// entry down, mark it for a rebuild — rebuilds are ~800 native calls, so they stay rare by policy.
void spotInvalidate() { g_spotDirty = true; }

// Is this spot clear of every car Dead City knows about? Live cars of all three kinds, the player's
// current and last vehicle (a recall must never land on the car you are sitting in), every pending
// vehicle RECORD — so a fresh spawn never takes the spot a remembered car is coming back to, and a
// recall never lands on a fresh car that got there first — and, v2.9, every roadblock PROP both live
// and remembered (kPropGap).
// ignoreIdx (v3.8: an INDEX, was a pointer into g_vrecs): the record whose spot is being tested — its
// own position and its own barrier row must not reject its own recall. The recall batches work from a
// COPY of the record now (they WAIT inside a spawn task, and a reference into a vector across a WAIT
// is the dangling-reference class of access violation), so they can only name it by index. The tick
// never touches g_vrecs while a job runs (see JobGuard), so the index stays the right record.
// skipBlock (v3.2): the block currently under construction — identified through its tag, so the
// builder's own row and cones never reject each other while every OTHER block still counts.
bool spotFree(const Vector3& pos, float minDist, int ignoreIdx = -1, const Block* skipBlock = nullptr) {
    if (g_spotDirty || g_tNow - g_spotAt > kSpotCacheSec) spotRebuild();
    const int skipTag = skipBlock ? skipBlock->tag : 0;
    for (const SpotPt& s : g_spot) {
        if (s.tag != 0 && s.tag == skipTag) continue;
        const float dx = s.x - pos.x, dy = s.y - pos.y;
        const float need = s.prop ? kPropGap : minDist;
        if (dx * dx + dy * dy < need * need) return false;
    }
    for (size_t k = 0; k < g_vrecs.size(); ++k) {
        if ((int)k == ignoreIdx) continue;
        const VRec& r = g_vrecs[k];
        const float dx = r.pos.x - pos.x, dy = r.pos.y - pos.y;
        if (dx * dx + dy * dy < minDist * minDist) return false;
        for (int j = 0; j < r.nProps; ++j) {  // v2.9: a remembered roadblock's props block too
            const float px = r.propPos[j].x - pos.x, py = r.propPos[j].y - pos.y;
            if (px * px + py * py < kPropGap * kPropGap) return false;
        }
    }
    return true;
}
// v2.9: roadblocks keep their distance from each other. A barrier row spans ~5.4 m and the cones
// reach ~3.6 m to the sides, so two blocks less than kBlockGap apart overlap into one confused
// pile. Checked against live blocks AND pending roadblock records (a recall must not land inside
// another block either).
const float kBlockGap = 14.f;
bool blockFree(const Vector3& pos, int ignoreIdx = -1) {  // ignoreIdx: see spotFree
    for (const Block& b : g_blocks) {
        if (exists(b.car) && dist(coords(b.car), pos) < kBlockGap) return false;
        for (int k = 0; k < b.nProps; ++k)
            if (exists(b.props[k]) && dist(coords(b.props[k]), pos) < kBlockGap) return false;
    }
    for (size_t k = 0; k < g_vrecs.size(); ++k)
        if ((int)k != ignoreIdx && g_vrecs[k].kind == 2 && dist(g_vrecs[k].pos, pos) < kBlockGap) return false;
    return true;
}
// v3.5 (owner 2026-12-19: "make sure it always spawns up to 100 regardless how many are
// remembered"): how many records of this kind are within wake range, inside its keep radius, and
// still hold a clear spot — i.e. how many the recall job can actually bring back right now. The
// fresh-spawn jobs RESERVE that many slots (up to kRecallReserve) for the memories instead of
// standing aside entirely (the old v2.5 rule): fresh spawns keep flowing up to the cap minus the
// reservation, so the city is ALWAYS topped up, while the reserved slots are what let remembered
// vehicles return to their exact spots when you drive back. (The pointSeen gate is deliberately NOT
// part of this question: an in-view record still counts — the recall job takes it the moment it is
// out of sight. v2.7: a record whose spot is TAKEN — the player parked over it, a fresh car landed
// on it — does NOT count, or one blocked spot would stall the reservation; its spot stays protected
// by the g_vrecs check in spotFree.)
const int kRecallReserve = 8;  // slots kept free for recall per kind; past this fresh spawns win
// Pure arithmetic on purpose (v3.8): a VRec already stores its position, so this is a distance loop
// with no native calls. It used to call spotFree() per record — which itself walked every live car
// with natives — and that is what turned the tick into 120 ms frames. A record whose spot the player
// happens to have parked on now reserves one slot it will not use: harmless, the reservation is
// capped at kRecallReserve and vehRecallBatch checks the spot properly before bringing anything back.
int vehPendingCount(int kind, const Vector3& c) {
    const float keep = kind == 0 ? (float)g_carRadius * 2.2f : kTrafCull;  // blocks cull at kTrafCull too
    int n = 0;
    for (const VRec& r : g_vrecs) {
        if (r.kind != (uint8_t)kind) continue;
        const float dx = r.pos.x - c.x, dy = r.pos.y - c.y;
        const float d2 = dx * dx + dy * dy;
        if (d2 <= kVehWakeR * kVehWakeR && d2 <= keep * keep) ++n;
    }
    return n;
}
// v3.5: the zombie counterpart of vehPendingCount — how many sleeping memories are within wake
// range, i.e. how many the recall job can bring back. The zombie refiller (which now runs with
// Zombie Memory ON too) RESERVES that many slots instead of filling the whole cap itself, so the
// specific dead the owner left behind actually return when he drives back to where they fell
// (owner: "the old ones if you drive there should spawn/get visible") instead of being starved out
// by fresh ring spawns. Capped at the count setting; the corpse cap and the out-of-sight gate are
// applied by recallBatch itself — here we only count what is in range.
int zomPendingCount(const Vector3& c) {
    int n = 0;
    for (const ZRec& r : g_recs)
        if (dist(r.pos, c) <= kRecWakeR) ++n;
    return n;
}

bool isMine(const Entity& e) {
    for (const Car& c : g_cars) if (c.v == e) return true;
    for (const Traf& t : g_traf) if (t.v == e) return true;
    for (const Block& b : g_blocks) {
        if (b.car == e) return true;
        for (int k = 0; k < b.nProps; ++k) if (b.props[k] == e) return true;
    }
    for (const Zom& z : g_zoms) if (z.p == e) return true;
    return false;
}
void prune() {
    g_cars.erase(std::remove_if(g_cars.begin(), g_cars.end(), [](const Car& c) { return !exists(c.v); }), g_cars.end());
    g_traf.erase(std::remove_if(g_traf.begin(), g_traf.end(), [](const Traf& t) { return !exists(t.v); }), g_traf.end());
    g_zoms.erase(std::remove_if(g_zoms.begin(), g_zoms.end(), [](const Zom& z) { return !exists(z.p); }), g_zoms.end());
}

// ---------------------------------------------------------------- world holds (Empty Streets)
double g_nextCops = 0, g_nextHold = 0, g_nextSweep = 0, g_nextNight = 0, g_nextSweepLog = 0;
int g_savedHour = -1, g_savedMinute = 0;

// The game's random population kinds (Kerosene world.cpp: 1..5 permanent/parked/patrol/scenario/
// ambient, 7 story/mission). Script-made entities — Kerosene's, this addon's — are never 1..5, so
// filtering on the type protects them without having to know them.
bool ambientRandom(const Entity& e) {
    const uint32_t t = (uint32_t)ENTITY::GET_ENTITY_POPULATION_TYPE(e);
    return t >= 1 && t <= 5;
}
bool protectedFromSweep(const Entity& e) {
    if (!exists(e)) return true;
    if (e == me() || e == myVehicle()) return true;
    if (e == PLAYER::GET_PLAYERS_LAST_VEHICLE()) return true;
    if (isMine(e)) return true;
    return !ambientRandom(e);
}
// v3.4: the parity sweep rule, used by sweepAmbient while "Sweep Random Events" is ON. Leonida
// (zombie.cpp:1518) and Kerosene (world.cpp:146) both remove EVERY ped except a story mission's own
// (population type 7); the game's random street scenes — a cop pulling someone over, a biker gang, a
// person walking a dog — are spawned by the game's own scripts as population type 0, so the old
// "only types 1..5" filter (kept to spare other mods' script-spawned peds) let them stand forever.
// This removes type 0 (and 6, 8..) too; type 7 stays so a mission's characters are never swept.
bool keepSweepPed(const Entity& e) {
    if (!exists(e)) return true;
    if (e == me() || e == myVehicle()) return true;
    if (e == PLAYER::GET_PLAYERS_LAST_VEHICLE()) return true;
    if (isMine(e)) return true;
    if (PED::IS_PED_A_PLAYER(e)) return true;
    return (uint32_t)ENTITY::GET_ENTITY_POPULATION_TYPE(e) == 7;  // story/mission stays; the rest goes
}

void holdWorld() {
    // Per frame while on — the multipliers only hold for the frame they are called in (Kerosene).
    VEHICLE::SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(0.f);
    VEHICLE::SET_RANDOM_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(0.f);
    // v3.8 (owner: "only remove TRAFFIC and not PARKED CARS"): with Keep Original Parked Cars on, the
    // parked fleet is left to the game — it keeps them streamed, collision-ready and correctly dressed,
    // which is exactly what zeroing the density does NOT do (the half-released parked cars were the
    // low-poly ghosts). Moving traffic is still held at zero, so nobody drives.
    if (!g_keepParked) VEHICLE::SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(0.f);
    VEHICLE::SET_AMBIENT_VEHICLE_RANGE_MULTIPLIER_THIS_FRAME(0.f);
    PED::SET_PED_DENSITY_MULTIPLIER_THIS_FRAME(0.f);
    PED::SET_SCENARIO_PED_DENSITY_MULTIPLIER_THIS_FRAME(0.f);
    PED::_SET_AMBIENT_PED_DENSITY_MULTIPLIER_THIS_FRAME(0.f);
}
void holdCopsAndTransit() {
    PED::SET_CREATE_RANDOM_COPS(FALSE);  // held every 0.75 s, as Kerosene does, in case a script flips it back
    VEHICLE::SET_RANDOM_TRAINS(FALSE);
    VEHICLE::SET_RANDOM_BOATS(FALSE);
}
// v0.3.18 — remember every generator-disable box so the release re-enables ALL of them.
// holdRoadPopulation disables the generators in a 2000 m box around the player's CURRENT position,
// every second. If the player drives a few km and then disables, a one-shot release centred on the
// disable point only re-enabled that one box — the whole driven path stayed disabled and ambient
// vehicles never respawned there (owner, 2026-12-20: after enable->disable->enable->disable->load,
// "no traffic no npc walking around only saw a police car"). The box is fully described by its
// centre (the radii are fixed), so only the centre is stored; near-duplicates are skipped and the
// list is capped. Cleared on the next enable (applyAll) so each session records its own.
struct HoldBox { float x, y, z; };
std::vector<HoldBox> g_holdBoxes;
void rememberHoldBox(const Vector3& c) {
    for (const HoldBox& b : g_holdBoxes)
        if (fabsf(b.x - c.x) < 60.f && fabsf(b.y - c.y) < 60.f) return;  // same area already recorded
    if (g_holdBoxes.size() >= 128) g_holdBoxes.erase(g_holdBoxes.begin());  // cap: forget the oldest
    g_holdBoxes.push_back(HoldBox{c.x, c.y, c.z});
}

void holdRoadPopulation() {
    // leonida's lockTraffic: stop the road population and the vehicle generators around the player.
    POPULATION::DISABLE_AMBIENT_ROAD_POPULATION(TRUE, TRUE);
    const Ped p = me();
    if (!exists(p)) return;
    const Vector3 c = coords(p);
    rememberHoldBox(c);  // v0.3.18: record it so releaseWorld re-enables this exact box later
    Vector3 lo = c, hi = c;
    const float r = 2000.f;  // leonida's lockTraffic box (vehicleRadius + 500): kills the spawn-ins far
                             // beyond the sweep, where traffic used to appear and drive in untouched
    lo.x -= r; lo.y -= r; lo.z -= 300.f;
    hi.x += r; hi.y += r; hi.z += 300.f;
    VEHICLE::SET_ALL_VEHICLE_GENERATORS_ACTIVE_IN_AREA(lo, hi, FALSE, FALSE);
}
void releaseWorld() {
    PED::SET_CREATE_RANDOM_COPS(TRUE);
    VEHICLE::SET_RANDOM_TRAINS(TRUE);
    VEHICLE::SET_RANDOM_BOATS(TRUE);
    POPULATION::ENABLE_AMBIENT_ROAD_POPULATION();
    VEHICLE::SET_ALL_VEHICLE_GENERATORS_ACTIVE();
    // The density multipliers are per-frame: simply not calling them hands density back to the game.
    //
    // The generator hold above disables generators IN AN AREA (a 2000 m box that follows the player).
    // The global re-enable may not clear that per-area state, so re-enable the generators in the
    // area around the player too — the direct inverse of holdRoadPopulation's disable (TRUE, TRUE).
    // Without this the streets can stay empty after Empty Streets / the master switch is released:
    // the owner's "no normal traffic comes back" report (2026-12-18).
    const Ped p = me();
    if (exists(p)) {
        const Vector3 c = coords(p);
        Vector3 lo = c, hi = c;
        const float r = 2000.f;
        lo.x -= r; lo.y -= r; lo.z -= 300.f;
        hi.x += r; hi.y += r; hi.z += 300.f;
        VEHICLE::SET_ALL_VEHICLE_GENERATORS_ACTIVE_IN_AREA(lo, hi, TRUE, TRUE);
    }
    // v0.3.18 — re-enable EVERY box recorded this session, not just the one around the current
    // position: a one-shot release centred on the disable point left the whole driven path's
    // generators disabled (owner: empty world after disable->load). The boxes are kept until the
    // next enable (applyAll clears them) so the post-load release (postLoadReleasePass) can use
    // them too. Re-enabling an already-active generator is a harmless no-op.
    for (const HoldBox& b : g_holdBoxes) {
        Vector3 lo{b.x - 2000.f, b.y - 2000.f, b.z - 300.f};
        Vector3 hi{b.x + 2000.f, b.y + 2000.f, b.z + 300.f};
        VEHICLE::SET_ALL_VEHICLE_GENERATORS_ACTIVE_IN_AREA(lo, hi, TRUE, TRUE);
    }
}

// After the master switch goes off, handBack() releases the world once. The game's ambient
// spawners do not always take a one-shot release (and the per-area generator disable needs its
// inverse), so for a few seconds the tick keeps re-asserting the release — the same calls, once a
// second — until the world is verifiably back. This is the "restore window": it only runs while the
// master is off, and applyAll()/onMaster cancel it the moment the addon is switched back on.
void policeGive();  // defined below; needed here for the restore window
int clearCars(), clearTraffic(), clearBlocks(), clearZoms();  // defined below; the straggler net
double g_restoreUntil = 0;
double g_nextRestore = 0;
// v0.3.18 — the post-load world release. The owner's report (2026-12-20): after enable->disable->
// enable->disable->LOAD a save, "no traffic no npc walking around only saw a police car" — the
// loaded world stayed empty. The release at disable is complete (releaseWorld re-enables every
// recorded generator box + road population), but a save load can leave the ambient-population
// state stuck, so once a load is OBSERVED and the world has SETTLED, the release is re-asserted
// exactly once. These globals track that: g_loadSeen (a load was observed), g_loadReleaseDone
// (the one-shot already fired for it), g_loadSettleSince (when the current settled stretch began).
bool g_loadSeen = false;
bool g_loadReleaseDone = false;
double g_loadSettleSince = 0;
void restorePass() {
    if (g_tNow >= g_restoreUntil) return;
    if (g_tNow < g_nextRestore) return;
    g_nextRestore = g_tNow + 1.0;
    // v0.3.13 — releaseWorld() is NOT re-asserted here anymore. The owner's crash record
    // (ViceHook-crash.txt, 2026-12-20) caught this exact burst — SET_ALL_VEHICLE_GENERATORS_ACTIVE
    // (_IN_AREA), ENABLE_AMBIENT_ROAD_POPULATION, SET_RANDOM_TRAINS/BOATS — firing every second inside
    // the 20 s window right as a save load tore the world down (0x80000003). The one-shot release in
    // handBack() already ran on the disable frame; re-firing it every second only raced the load. What
    // stays: policeGive (the player's wanted system back — player-scoped, safe) and the straggler net
    // below. Traffic re-populates from the one-shot release + the game's own reseeding, and loading a
    // save restores the world outright (the recommended way back — see the README).
    policeGive();
    // v3.1: the straggler net (owner, 2026-12-19: "when i disable the DeadCity mod the zombies are
    // still around etc"). handBack() clears every spawn — but a spawn job that was ALREADY running
    // when the master went off finishes its current spawn after the clear (the ViceHook spawn task
    // waits between frames, so the menu callback lands mid-batch) and pushes a car or a zombie into
    // a list that nothing deletes again while the addon is paused. Re-clear anything that appeared:
    // cheap, because after the first pass the lists are empty and the loops do nothing.
    // v3.8: the clear goes through the deferred queue — deleting while a job waits inside a spawn task
    // is what produced the "faulted in job (access violation)" lines; the tick applies this the moment
    // the worker is quiet (the restore window re-asks every second, so nothing is ever missed).
    if (!g_cars.empty() || !g_traf.empty() || !g_blocks.empty() || !g_zoms.empty()) wantClear(kClearAll);
}

// Sweep radii — the sweep, not the hold, is what keeps the streets truly empty (the multipliers only
// hold for the frames the script actually runs — Kerosene's Density-None note, 0.11.1, PR #111).
// v3.8: the vehicle radius drops 1500 -> 700 m. Leonida's 1500 m was written for a mod that does
// nothing else in its sweep; here it made every 2 s pass enumerate (and price with natives) every
// vehicle in a 7 km² disc — the single biggest cost in the tick, on top of the traffic it barely
// found (the log's sweeps delete 1-22 entities). 700 m still catches ambient cars long before they
// reach the player (the 2000 m generator disable + the per-frame density hold cover beyond it), and it
// is a fifth of the area. Peds stay at leonida's 300 m.
const float kSweepPedR = 300.f;
const float kSweepVehR = 700.f;

// The vehicle dress helpers live below (with the spawners); the v3.8 parked-car adoption in
// sweepAmbient uses them, so they are declared here.
void keepCar(Vehicle& v);
void dressCar(const Vehicle& v, bool* fixed, int* burstTyre);
int openRandomDoor(Vehicle& v);

void sweepAmbient() {
    // Remove the random ambient that still appeared. Two sources, as both references use: the
    // spatial item-set query, plus the game's own nearby lists — from the player, and one hop out
    // from up to 16 living zombies (leonida's sweep): the lists catch entities the spatial query
    // misses (doorways, interior edges).
    const Ped p = me();
    if (!exists(p)) return;
    // v3.8: the sweep deletes entities and adopts parked cars into g_cars, so it is housekeeping and
    // keeps off while a spawn job waits inside the game's create task (see JobGuard). Its 2 s slot is
    // just skipped; the next one runs normally, the streets do not fill up in 2 seconds.
    if (jobBusy()) return;
    const Vector3 pc = coords(p);
    const Vehicle mine = myVehicle();
    std::vector<Entity> peds, vehs;
    peds.reserve(256);
    vehs.reserve(256);
    auto add = [](std::vector<Entity>& into, const Entity& e) {
        if (!e.valid() || !exists(e) || into.size() >= 800) return;
        for (const Entity& o : into)
            if (o == e) return;
        into.push_back(e);
    };
    const Found fp = nearPoint(pc, kSweepPedR, true, false);
    const Found fv = nearPoint(pc, kSweepVehR, false, true);
    for (const Entity& e : fp.peds) add(peds, e);
    for (const Entity& e : fv.vehs) add(vehs, e);
    scanManaged([&](Any buf) { PED::GET_PED_NEARBY_PEDS(p, buf, -1); },
                [&](const Entity& e) { add(peds, e); });
    scanManaged([&](Any buf) { PED::GET_PED_NEARBY_VEHICLES(p, buf); },
                [&](const Entity& e) { add(vehs, e); });
    int hops = 8;  // leonida sweeps the lists of its own zombies too; v3.8: 16 -> 8 (each hop is two
                   // more list scans plus a coords call, and the player's own lists already cover most
                   // of what a zombie 200 m away can see)
    for (const Zom& z : g_zoms) {
        if (hops <= 0) break;
        if (z.dead || !exists(z.p) || dist(coords(z.p), pc) > kSweepPedR) continue;
        --hops;
        scanManaged([&](Any buf) { PED::GET_PED_NEARBY_PEDS(z.p, buf, -1); },
                    [&](const Entity& e) { add(peds, e); });
        scanManaged([&](Any buf) { PED::GET_PED_NEARBY_VEHICLES(z.p, buf); },
                    [&](const Entity& e) { add(vehs, e); });
    }
    int n = 0;
    // v3.8: "Keep Original Parked Cars" — how many of the game's parked cars this pass may adopt
    // (see the furniture branch below). Capped so a sweep can never spend a long stretch dressing
    // cars: 10 per 2 s pass fills a 200 m neighbourhood within a few sweeps.
    int adopted = 0;
    const int kAdoptPerSweep = 10;
    for (Vehicle v : vehs) {
        if (!exists(v)) continue;
        // The vehicle rule (owner, 2026-12-17 — "cars with drivers DRIVING AROUND"): you, your
        // ride, your last vehicle, Dead City's own and story/mission vehicles (population type 7,
        // as leonida and Kerosene spare) stay. EVERYTHING else that moves or carries someone is
        // traffic and goes — whatever population type it reports. The old "only types 1..5 are
        // swept" filter was the second half of the bug: a traffic car reporting any other type
        // stood in the road forever. Stationary, empty vehicles are still spared (furniture rule
        // below), which also leaves other addons' parked spawns alone.
        if (v == mine || v == PLAYER::GET_PLAYERS_LAST_VEHICLE() || isMine(v)) continue;
        if ((uint32_t)ENTITY::GET_ENTITY_POPULATION_TYPE(v) == 7) continue;  // story vehicle
        // v3.8 cost cut: beyond the ped radius a vehicle only needs one question — is it moving?
        // Parked furniture stays wherever it is (the furniture rule below), so the four seat reads and
        // the protected-rider check are skipped for the parked cars filling the outer ring — that is
        // where the sweep's cost actually was. Anything out there that moves is traffic and goes; a
        // rider goes with the car (leonida's rule) and the ped sweep takes anyone left standing.
        if (dist(coords(v), pc) > kSweepPedR) {
            if (ENTITY::GET_ENTITY_SPEED(v) < 0.5f) continue;
            if (deleteEntity(v)) ++n;
            continue;
        }
        bool hasPlayer = false, occupied = false, keptRider = false;
        for (int s = -1; s < 3; ++s) {
            const Ped o = VEHICLE::GET_PED_IN_VEHICLE_SEAT(v, s);
            if (!exists(o)) continue;
            if (o == p || PED::IS_PED_A_PLAYER(o)) { hasPlayer = true; break; }
            if (!isMine(o)) {
                occupied = true;
                // A protected ped rides along (another mod's guard, a story character): the vehicle
                // stays with them, as Kerosene's Clear Area keeps vehicles carrying kept peds.
                if (protectedFromSweep(o)) keptRider = true;
            }
        }
        if (hasPlayer || keptRider) continue;
        // World furniture stays (owner, 2026-12-16): a vehicle that is not moving and has no one
        // in it — a parked car, boat or helicopter — is left where it is for the player to take.
        // Anything with a driver, or moving on its own, is traffic: it goes. (Dead City's own
        // bodies don't count as occupants — a corpse lying in a parked car must not sweep it.)
        if (!occupied && ENTITY::GET_ENTITY_SPEED(v) < 0.5f) {
            // v3.8 (owner: "is there a way you do only remove TRAFFIC and not PARKED CARS from the
            // original game??"): with "Keep Original Parked Cars" ON, Dead City does not merely spare
            // the game's parked fleet — it ADOPTS it. The car is made a mission entity (so the game's
            // own cleanup cannot take it back mid-session), dressed like our own spawns (Car State,
            // the open-door rule) and counted toward the Parked Car Count. It is already streamed,
            // already has its real model, textures and collision, and cost NO spawn task at all —
            // which is precisely the resource the game runs out of while you drive (the timed-out
            // ViceHook tasks behind the low-poly ghosts). Adopted cars are not remembered by Vehicle
            // Memory (their model key is unknown — rememberCar needs it); with the parked density left
            // to the game there is always another parked car where that one was.
            if (g_keepParked && g_carsOn && !g_resetPending && adopted < kAdoptPerSweep &&  // v0.3.12: no adoption mid-reset (it would re-fill g_cars and stall spawnsEmpty)
                (int)g_cars.size() < g_carCount && dist(coords(v), pc) <= (float)g_carRadius) {
                ++adopted;
                keepCar(v);
                bool fixed = true;
                int burstTyre = -1;
                dressCar(v, &fixed, &burstTyre);
                Car c;
                c.v = v;
                c.police = false;
                c.m = nullptr;  // adopted: no model key, so no memory (see above)
                c.fixed = fixed;
                c.burstTyre = burstTyre;
                c.openDoor = openRandomDoor(v);
                c.adopted = true;
                g_cars.push_back(c);
                spotPush(coords(v));
            }
            continue;
        }
        // leonida: the occupants go with the car — a deleted vehicle can otherwise leave its peds
        // behind, standing in the street. Dead City's own peds in the car are left be.
        for (int s = -1; s < 3; ++s) {
            Ped o = VEHICLE::GET_PED_IN_VEHICLE_SEAT(v, s);
            if (exists(o) && !PED::IS_PED_A_PLAYER(o) && !isMine(o) && deleteEntity(o)) ++n;
        }
        if (deleteEntity(v)) ++n;
    }
    for (Ped e : peds) {
        if (!exists(e)) continue;
        // v3.4: with "Sweep Random Events" ON, remove every ped except yours / Dead City's / a story
        // mission's (type 7) — the parity rule that also catches the game's type-0 street scenes.
        // OFF keeps the old conservative filter (only the game's random types 1..5 go).
        if (g_sweepEvents ? keepSweepPed(e) : protectedFromSweep(e)) continue;
        if (mine.valid()) {  // leonida: never touch a ped riding in the player's own vehicle
            bool inMine = false;
            for (int s = -1; s < 3; ++s) inMine = inMine || VEHICLE::GET_PED_IN_VEHICLE_SEAT(mine, s) == e;
            if (inMine) continue;
        }
        if (deleteEntity(e)) ++n;
    }
    // v0.3.10: log the FOUND counts too (not just the deletions), every 10 s whether or not anything
    // went — the owner's "i still see cars driving around" needs to know if the sweep is not FINDING
    // the moving traffic (a collection problem) or finding it and keeping it (a rule problem).
    if (g_tNow >= g_nextSweepLog) {
        g_nextSweepLog = g_tNow + 10.0;
        char msg[128];
        snprintf(msg, sizeof msg, "Empty Streets: found %d peds / %d vehs, removed %d (%.0f m peds, %.0f m vehs)",
                 (int)peds.size(), (int)vehs.size(), n, kSweepPedR, kSweepVehR);
        dcLog(KEROSENE_LOG_INFO, msg);
    }
}

// ---------------------------------------------------------------- no police response
// Dead City parks police cars for you to loot — the law itself never comes while the addon is
// enabled. This is leonida's holdNoPolice set, re-held every 250 ms (leonida: 200 ms): max wanted
// level capped at 0 (the game's value saved for the hand-back), wanted disabled, police ignore the
// player, and a safety-net clear if stars ever appear — plus the Kerosene random-cop hold. All of
// it is handed back when the addon is switched off (Enable switch, "Turn Everything Off",
// shutdown), like leonida's releaseWorld.
double g_nextPolice = 0;
double g_nextFire = 0;
int g_savedMaxWanted = -1;  // the game's max wanted level before we capped it, for the hand-back
void policeHold() {
    if (g_tNow < g_nextPolice) return;
    g_nextPolice = g_tNow + 0.25;
    PED::SET_CREATE_RANDOM_COPS(FALSE);  // held like Kerosene does, in case a script flips it back
    const Ped p = me();
    if (!exists(p)) return;
    if (g_savedMaxWanted < 0) g_savedMaxWanted = PLAYER::GET_MAX_WANTED_LEVEL();  // remember for the hand-back
    PLAYER::SET_MAX_WANTED_LEVEL(0);            // no stars can be earned (leonida)
    PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL(p, TRUE);
    PLAYER::SET_POLICE_IGNORE_PLAYER(p, TRUE);  // patrols walk past you (leonida)
    if (PLAYER::GET_PLAYER_WANTED_LEVEL(p) > 0) {  // the safety net, should the above not stick
        PLAYER::CLEAR_PLAYER_WANTED_LEVEL(p);
        queueMsg(KEROSENE_LOG_INFO, "police: wanted level cleared — Dead City keeps the law away");
    }
}
void policeGive() {  // once, immediate: the player's wanted system back (leonida's releaseWorld)
    const Ped p = me();
    if (exists(p)) {
        PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL(p, FALSE);
        PLAYER::SET_POLICE_IGNORE_PLAYER(p, FALSE);
    }
    if (g_savedMaxWanted >= 0) {
        PLAYER::SET_MAX_WANTED_LEVEL(g_savedMaxWanted > 0 ? std::min(g_savedMaxWanted, 5) : 5);
        g_savedMaxWanted = -1;
    }
}

// v0.3.18 — the one-shot post-load world release. Called ONLY when the world is settled (the
// caller has already returned during a load/teardown) and a load has been observed (g_loadSeen).
// After 3 s of continuous settling it re-asserts releaseWorld + policeGive exactly once, so a
// save load whose ambient-population state got stuck does not leave the owner's city empty. This
// is the SAME single release handBack() fires on every disable (proven safe) — just fired later,
// once, after the world has verifiably settled — NOT the per-second burst that raced load
// teardowns in v0.3.13. Master-off only; one-shot per observed load.
void postLoadReleasePass() {
    if (!g_loadSeen || g_loadReleaseDone) return;
    if (g_loadSettleSince == 0) { g_loadSettleSince = g_tNow; return; }
    if (g_tNow - g_loadSettleSince < 3.0) return;  // let the world sit still first
    releaseWorld();
    policeGive();
    dcLog(KEROSENE_LOG_INFO,
          "Dead City: load settled - world release re-asserted once so the loaded save's traffic/peds are not blocked by leftover hold flags");
    g_loadReleaseDone = true;
    g_loadSettleSince = 0;
}

// No fire department (owner, 2026-12-18): every fire still burning near the player is put out once
// a second — the same STOP_FIRE_IN_RANGE call Kerosene's world clear uses (world.cpp:142). There
// are no fire trucks in any Dead City table (grep-verified); what the owner saw were the fires
// themselves: world fires, wreck fires, and the engine/petrol-tank fires this build's own cars used
// to catch once in a while (keepCar now switches those two off at spawn). Gated with Empty
// Streets: the fires belong to the living world, so turning Empty Streets off brings them back.
void firePass() {
    if (g_tNow < g_nextFire) return;
    g_nextFire = g_tNow + 1.0;
    const Ped p = me();
    if (!exists(p)) return;
    FIRE::STOP_FIRE_IN_RANGE(coords(p), 400.f);
}

// ---------------------------------------------------------------- psychometer lock (v2.5)
// The "psychometer" is the game's criminal profile: a temperament score per character, -100 (Psycho)
// to +10 (Professional), that walks down with every kill and crime, plus the Irredeemable condition
// on top of it. The game moves it constantly; while Dead City is on and the lock is engaged, both
// are pinned to what they were at engagement (or to the manual Lock Score): every movement is undone
// within a second. This is Kerosene's criminal.cpp recipe verbatim — the five temperament natives
// below are its verified hashes (its #35/#55 research, checked in game by Kerosene during a
// rampage), called through raw vh::invoke because the vendored SDK has no TEMPERAMENT wrappers.
const uint64_t kPsyGetScore = 0xDBC5FD94E329B1B7ull;  // (character) -> float score
const uint64_t kPsySetScore = 0x4FA3A918D3A62600ull;  // (character, float score)
const uint64_t kPsyGetCond = 0x8E7E5529D775CC9Full;   // (character) -> int condition (3 = Irredeemable)
const uint64_t kPsySetCond = 0xB99BA0E3611EFFBBull;   // (character, condition)
const uint32_t kPsyKey[2] = {0x257E5BACu, 0x2FE5AF54u};  // joaat("jason"), joaat("lucia")

float psyScore(int who) { return vh::invoke<float>(kPsyGetScore, kPsyKey[who]); }
int psyCond(int who) { return vh::invoke<int>(kPsyGetCond, kPsyKey[who]); }
bool psyWanted(int who) { return g_psyWho == 0 || g_psyWho == who + 1; }  // 0 Auto = both, 1 Jason, 2 Lucia

void psyLockPass() {
    if (!g_lockPsych) return;
    if (g_tNow < g_nextPsy) return;
    g_nextPsy = g_tNow + 1.0;
    if (nativeExists(kPsyGetScore) == 0 || nativeExists(kPsySetScore) == 0) {
        if (!g_psyWarned) {
            g_psyWarned = true;
            queueMsg(KEROSENE_LOG_WARNING,
                     "psychometer: this build lacks the temperament natives — Lock Psychometer does nothing");
        }
        return;
    }
    if (!g_psyCap) {  // (re-)engaged: capture what the characters have now (or force the manual score)
        for (int who = 0; who < 2; ++who) {
            const float s = psyScore(who);
            g_psyScore[who] = (s == s) ? s : 0.f;  // NaN-safe
            g_psyCond[who] = psyCond(who);
        }
        if (g_psyHasManual) {
            // A forced score is a fresh profile: Irredeemable goes with it (Kerosene's applyProfile).
            for (int who = 0; who < 2; ++who)
                if (psyWanted(who) && g_psyCond[who] != 0) {
                    vh::invoke<void>(kPsySetCond, kPsyKey[who], 0);
                    g_psyCond[who] = 0;
                }
            for (int who = 0; who < 2; ++who) g_psyScore[who] = g_psyManualScore;
        }
        g_psyCap = true;
        queueMsg(KEROSENE_LOG_INFO, "psychometer: criminal profile locked%s",
                 g_psyHasManual ? " at the manual score" : " where it stands");
        return;
    }
    // v3.8: the corrections are quiet. The owner's log filled with one line per second per character
    // ("psychometer: Lucia's score went 4.5 — back to 5.0"): the game nudges the profile constantly
    // and the undo is the normal state of affairs, not news. The fix still runs every second; only
    // the log line is throttled to one per character per kPsyLogEvery.
    static double psyLogAt[2] = { 0, 0 };
    const double kPsyLogEvery = 60.0;
    for (int who = 0; who < 2; ++who) {
        if (!psyWanted(who)) continue;
        const bool talk = g_tNow >= psyLogAt[who];
        const int c = psyCond(who);
        if (c != g_psyCond[who]) {
            if (talk) {
                psyLogAt[who] = g_tNow + kPsyLogEvery;
                queueMsg(KEROSENE_LOG_INFO, "psychometer: %s's condition went %d — back to %d",
                         who ? "Lucia" : "Jason", c, g_psyCond[who]);
            }
            vh::invoke<void>(kPsySetCond, kPsyKey[who], g_psyCond[who]);
        }
        const float s = psyScore(who);
        if (s == s && fabsf(s - g_psyScore[who]) >= 0.5f) {
            if (talk) {
                psyLogAt[who] = g_tNow + kPsyLogEvery;
                queueMsg(KEROSENE_LOG_INFO, "psychometer: %s's score went %.1f — back to %.1f",
                         who ? "Lucia" : "Jason", s, g_psyScore[who]);
            }
            vh::invoke<void>(kPsySetScore, kPsyKey[who], g_psyScore[who]);
        }
    }
}

// ---------------------------------------------------------------- night lock
void nightOn() {
    if (g_savedHour < 0) {
        g_savedHour = CLOCK::GET_CLOCK_HOURS();
        g_savedMinute = CLOCK::GET_CLOCK_MINUTES();
    }
    CLOCK::SET_CLOCK_TIME(0, 0, 0, FALSE);
}
void nightHold() {
    if (g_night && g_savedHour >= 0 && g_tNow >= g_nextNight) {
        g_nextNight = g_tNow + 1.0;
        CLOCK::SET_CLOCK_TIME(0, 0, 0, FALSE);  // the clock runs; re-assert midnight (leonida's pattern)
    }
}
void nightOff() {
    if (g_savedHour >= 0) {
        CLOCK::SET_CLOCK_TIME(g_savedHour, g_savedMinute, 0, FALSE);  // give the time back (leonida)
        g_savedHour = -1;
    }
}

// ---------------------------------------------------------------- fog lock
// Kerosene's weather recipe (its weather.cpp, checked in game on 1.0.2.1): SET_WEATHER_TYPE with the joaat hash
// of a weather name, now + persistent, forces it and stops the weather cycle; _SET_WEATHER_TYPE_FROZEN makes the
// game skip its weather updates; handing the weather back means clearing the persist and setting a weather that
// is in the cycle the cycle's way (now, not persistent). The fog types are from the game's own weather list
// (weather.xml, as catalogued by Kerosene); a name the game hasn't loaded does nothing, which is checked below.
const char* const kFogIds[] = {"am_fog", "am_veryfoggy", "am_seafog", "am_misty"};
const char* const kFogLabels[] = {"Fog", "Thick Fog", "Sea Fog", "Misty"};
uint32_t g_fogHash = 0;      // what we asked for
uint32_t g_fogSeen = 0;      // the type the game reports for it
uint32_t g_fogGameHash = 0;  // the game's weather before we took over, to hand back
double g_nextFog = 0;

bool fogForced() {
    uint32_t persist = 0, other = 0;
    MISC::_GET_FORCED_WEATHER(reinterpret_cast<Any>(&persist), reinterpret_cast<Any>(&other));
    return persist != 0;
}
void fogForce(bool clouds) {
    // (hash, now, persist, overTime, seconds, flags, p6); flags 2 switches the clouds over at once (Kerosene).
    MISC::SET_WEATHER_TYPE(g_fogHash, TRUE, TRUE, FALSE, 0.0f, clouds ? 2 : 0, FALSE);
}
void fogApply() {
    if (g_fogType < 0 || g_fogType >= 4) g_fogType = 1;
    g_fogHash = joaat(kFogIds[g_fogType]);
    g_fogSeen = 0;
    if (!g_fogGameHash) g_fogGameHash = MISC::GET_NEXT_WEATHER_TYPE_HASH_NAME();
    const uint32_t before = MISC::GET_NEXT_WEATHER_TYPE_HASH_NAME();
    fogForce(true);
    MISC::_SET_WEATHER_TYPE_FROZEN(TRUE);
    const uint32_t prev = MISC::GET_PREV_WEATHER_TYPE_HASH_NAME(), next = MISC::GET_NEXT_WEATHER_TYPE_HASH_NAME();
    if (prev == next && next) g_fogSeen = next;
    if (next != g_fogHash && next == before && prev == before)
        queueMsg(KEROSENE_LOG_WARNING, "fog: \"%s\" isn't a weather this game has loaded; the weather did not change",
                 kFogIds[g_fogType]);
    else
        queueMsg(KEROSENE_LOG_INFO, "fog: locked to %s (%s)", kFogLabels[g_fogType], kFogIds[g_fogType]);
    g_nextFog = g_tNow + 1.0;
}
void fogHold() {
    if (!g_fogOn || g_tNow < g_nextFog) return;
    g_nextFog = g_tNow + 1.0;
    const uint32_t prev = MISC::GET_PREV_WEATHER_TYPE_HASH_NAME(), next = MISC::GET_NEXT_WEATHER_TYPE_HASH_NAME();
    const uint32_t want = g_fogSeen ? g_fogSeen : g_fogHash;
    if (prev == want && next == want) return;
    fogForce(false);
    MISC::_SET_WEATHER_TYPE_FROZEN(TRUE);  // a mission or script changed it: put the fog back (Kerosene's Keep)
    queueMsg(KEROSENE_LOG_INFO, "fog: the weather had changed (0x%08X -> 0x%08X), put back", prev, next);
}
void fogRelease() {
    if (!g_fogHash) return;
    MISC::_SET_WEATHER_TYPE_FROZEN(FALSE);
    MISC::CLEAR_OVERRIDE_WEATHER();
    MISC::CLEAR_WEATHER_TYPE_PERSIST();
    // A forced weather that isn't in the cycle stays persistent after the clear; setting a weather that is in the
    // cycle the cycle's way ends it (Kerosene's releaseWeather).
    for (uint32_t h : {g_fogGameHash, MISC::GET_NEXT_WEATHER_TYPE_HASH_NAME()}) {
        if (!fogForced()) break;
        if (h) MISC::SET_WEATHER_TYPE(h, TRUE, FALSE, FALSE, 0.0f, FALSE, FALSE);
    }
    if (fogForced()) {  // still: a random weather of the cycle, then that one the cycle's way
        MISC::SET_RANDOM_WEATHER_TYPE(FALSE, FALSE);
        const uint32_t h = MISC::GET_NEXT_WEATHER_TYPE_HASH_NAME();
        if (h) MISC::SET_WEATHER_TYPE(h, TRUE, FALSE, FALSE, 0.0f, FALSE, FALSE);
    }
    g_fogHash = g_fogSeen = g_fogGameHash = 0;
}

// ---------------------------------------------------------------- cars
void keepCar(Vehicle& v) {
    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(v, TRUE, TRUE);  // the game won't clean it up (Kerosene/leonida)
    ENTITY::SET_ENTITY_VISIBLE(v, TRUE);                  // async creation can leave entities invisible
    VEHICLE::SET_VEHICLE_ENGINE_ON(v, FALSE, FALSE, FALSE);
    // No fire department, please (owner, 2026-12-18): the game lights engine and petrol-tank fires
    // on vehicles once in a while; both are switched off for every Dead City spawn. The ambient
    // fires that already burn around the player are handled by firePass().
    VEHICLE::SET_DISABLE_VEHICLE_ENGINE_FIRES(v, TRUE);
    VEHICLE::SET_DISABLE_VEHICLE_PETROL_TANK_FIRES(v, TRUE);
}
void dressCar(const Vehicle& v, bool* fixed, int* burstTyre) {
    const bool pristine = g_carState == 1 || (g_carState == 0 && (rnd() & 3) != 0);  // Mixed: 75% intact
    if (fixed) *fixed = pristine;
    if (burstTyre) *burstTyre = -1;
    if (pristine) {
        VEHICLE::SET_VEHICLE_FIXED(v);
        return;
    }
    VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(v, TRUE);
    const int mx = ENTITY::GET_ENTITY_MAX_HEALTH(v, FALSE);
    if (mx > 0) ENTITY::SET_ENTITY_HEALTH(v, mx / 5, Entity{}, FALSE, FALSE);
    const int tyre = rndInt(0, 3);
    VEHICLE::SET_VEHICLE_TYRE_BURST(v, tyre, TRUE, 0.f);
    if (burstTyre) *burstTyre = tyre;
}
// Puts a recalled vehicle back into the exact dress state its record kept (v2.5): pristine, or
// battered with the SAME burst tyre it left with.
void restoreDress(const Vehicle& v, bool fixed, int burstTyre) {
    if (fixed) {
        VEHICLE::SET_VEHICLE_FIXED(v);
        return;
    }
    VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(v, TRUE);
    const int mx = ENTITY::GET_ENTITY_MAX_HEALTH(v, FALSE);
    if (mx > 0) ENTITY::SET_ENTITY_HEALTH(v, mx / 5, Entity{}, FALSE, FALSE);
    if (burstTyre >= 0 && burstTyre <= 3) VEHICLE::SET_VEHICLE_TYRE_BURST(v, burstTyre, TRUE, 0.f);
}
// Doors left hanging open in the dead city. v3.3 (owner: "open much more doors/trunks/thrunks
// (driver/passenger/backdoors L/R) so it looks much more as poeple left the cars"): 75% of spawned
// cars now get one flung open (was 15%), and the id is CABIN-WEIGHTED — the driver, passenger and
// both rear doors far more often than the bonnet or trunk, because that is what reads as "people
// left in a hurry". Door ids are the game's own layout: 0..3 doors, 4 bonnet, 5 trunk. force=TRUE
// so a locked door still swings; an open door is vehicle state and stays open. Returns the id it
// opened (-1 when the car got none) so the Vehicle Memory record can restore the same door (v2.5).
int openRandomDoor(Vehicle& v) {
    if (rndInt(1, 100) > 75) return -1;
    // 8 of 10 picks are a cabin door (0..3), 1 of 10 the bonnet (4), 1 of 10 the trunk (5).
    static const int kDoorPool[10] = {0, 1, 2, 3, 0, 1, 2, 3, 4, 5};
    const int d = kDoorPool[rndInt(0, 9)];
    VEHICLE::SET_VEHICLE_DOOR_OPEN(v, d, FALSE, TRUE);
    return d;
}
// v0.3.12 — hand an ADOPTED parked car (v3.8) back to the game the way we found it. keepCar made it a
// mission entity, switched its fires off; dressCar may have battered it; openRandomDoor may have flung
// one door open. "Releasing" an adopted car used to just FORGET it, so every one of those stuck around
// forever — the game's own parked cars stayed engine-off, door-open, damaged and un-cleanup-able after
// Dead City was disabled (owner: the original state must come back exactly). This reverts the visible
// changes and returns ownership: door shut, body repaired (a parked car is pristine again), the game's
// own fires re-enabled, and the mission-entity flag cleared with delete=FALSE so the game simply owns
// it again (its normal distance-based cleanup takes it back when the player is far away). The engine is
// left off — a parked car's engine is off, so keepCar's FALSE was already a no-op on it.
void releaseAdopted(const Vehicle& v, int openDoor) {
    if (!exists(v)) return;
    if (openDoor >= 0 && openDoor <= 5) VEHICLE::SET_VEHICLE_DOOR_SHUT(v, openDoor, FALSE);
    VEHICLE::SET_VEHICLE_FIXED(v);  // undo the dress damage + any burst tyre
    VEHICLE::SET_DISABLE_VEHICLE_ENGINE_FIRES(v, FALSE);
    VEHICLE::SET_DISABLE_VEHICLE_PETROL_TANK_FIRES(v, FALSE);
    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(v, FALSE, FALSE);  // the game owns it again; do NOT delete
}
Model* pickFrom(Model* table, size_t count, Model** ok, int cap) {
    int n = 0;
    for (size_t i = 0; i < count && n < cap; ++i)
        if (table[i].fails < 3) ok[n++] = &table[i];
    return n ? ok[rndInt(0, n - 1)] : nullptr;
}

// v0.3.11 (owner: "maybe you can also focus at the driving direction??"): the angle a FRESH spawn's
// ring point is picked at. 60% of them form in a ~120 deg cone around the way the player is facing, so
// the city stocks up AHEAD of him as he drives into it (the dead and the wrecks gather in his path);
// the other 40% stays uniform so there is always coverage all around. During the enable prefill there
// is NO bias — the prefill fills the whole neighbourhood in every direction (the owner's "PREFILL the
// area around the player"). GTA heading h (degrees, CCW from north): forward = (-sin h, cos h), which
// is the ring's math angle 90 deg + h — verified against the roadblock code's own convention.
// v0.3.18 (owner: "try based on player speed and driving direction - detect and spawn more in front of
// him, maybe put the spawn range circle center forward based on the speed"): the biased 60% now ALSO
// shifts the ring's CENTER forward by a speed-scaled offset — the faster the player drives, the further
// ahead the city stocks up. ringAngle writes that pick's shift into `shift` (0 for the uniform 40%, the
// prefill, and standing still); the caller then centres the ring on ringCenter(c, shift). The shift
// applies ONLY to the biased picks, so the no-pop-in band holds for EVERY spawn: a biased pick at the
// cone edge is sqrt(d^2 + shift^2 + shift*d) from the player, always >= d >= lo.
float ringAngle(float& shift) {
    shift = 0.f;
    if (g_prefill) return rndF(0.f, 6.2831853f);
    if ((rnd() % 100) < 60) {
        float h = 0.f;
        const Vehicle v = myVehicle();
        const Ped p = me();
        if (exists(v)) h = ENTITY::GET_ENTITY_HEADING(v);
        else if (exists(p)) h = ENTITY::GET_ENTITY_HEADING(p);
        // speed-scaled forward shift: 0 standing still, ~110 m at 70 m/s (252 km/h) and above.
        shift = fminf(g_playerSpeed * 1.6f, 110.f);
        return (1.5707963f + h * 0.017453292f) + rndF(-1.05f, 1.05f);  // facing, up to ~60 deg off
    }
    return rndF(0.f, 6.2831853f);
}

// The ring centre for a pick: the player's position shifted `shift` metres forward along the facing.
// shift == 0 (the uniform 40%, the prefill, standing still) returns the player's position unchanged,
// so those spawns keep the exact no-pop-in band. Only the biased picks while moving get the shift.
Vector3 ringCenter(const Vector3& c, float shift) {
    if (shift <= 0.f) return c;
    float h = 0.f;
    const Vehicle v = myVehicle();
    const Ped p = me();
    if (exists(v)) h = ENTITY::GET_ENTITY_HEADING(v);
    else if (exists(p)) h = ENTITY::GET_ENTITY_HEADING(p);
    const float fa = 1.5707963f + h * 0.017453292f;  // forward, ring's math angle
    Vector3 s = c;
    s.x += cosf(fa) * shift;
    s.y += sinf(fa) * shift;
    return s;
}

// Placement: prefer the exact spot of a nearby driverless ambient car (real street positions, real
// heading); otherwise a real road spot in the NO-POP-IN BAND (owner, 2026-12-18: fresh cars
// form out of view, never at your feet, so turning the camera never catches one appearing; the band is 180..230 m since v0.3.17) —
// narrowed to fit inside the Car Radius keep zone when that is set small. The raw ground-snapped
// fallback (leonida's pattern) is kept for road-less areas but refuses submerged spots: the old
// version put cars on the sea surface wherever a coastal ring point had ocean under it.
bool roadSpot(const Vector3& c, float lo, float hi, Vector3& pos, float& heading);  // defined below (road nodes)
bool placeCar(Vector3& pos, float& heading, Vehicle& replace) {
    replace = Entity{};
    const Ped p = me();
    if (!exists(p)) return false;
    const Vector3 c = coords(p);
    const Found f = nearPoint(c, (float)g_carRadius, false, true);
    // Pass 0 (v2.9 behaviour, now only with Keep Original Parked Cars OFF): reuse a real street spot by
    // REPLACING an empty ambient car — delete the game's car, put ours on the exact same spot. With
    // "Keep Original Parked Cars" ON (v3.8, the new default) this pass is skipped entirely: deleting
    // the game's parked car to spawn our own copy of the same thing is exactly the spawn load the game
    // cannot keep up with while you drive. Those cars are adopted in place instead — see sweepAmbient.
    if (!g_keepParked)
    for (Vehicle v : f.vehs) {
        if (!ambientRandom(v) || protectedFromSweep(v)) continue;  // only real street furniture
        bool empty = true;
        for (int seat = -1; seat < 3 && empty; ++seat) {  // all four seats (-1..2), like the sweep
            const Ped occ = VEHICLE::GET_PED_IN_VEHICLE_SEAT(v, seat);
            if (occ.valid() && exists(occ)) empty = false;
        }
        if (!empty) continue;
        const Vector3 vc = coords(v);
        if (dist(vc, c) < 18.f) continue;  // not right under the player's nose
        if (!spotFree(vc, kSpotGap)) continue;  // v2.7: a Dead City car or a memory already holds this spot
        pos = vc;
        heading = ENTITY::GET_ENTITY_HEADING(v);
        replace = v;
        return true;
    }
    // The band: 180..230 m by default (v0.3.17: was 150..200 — owner: "increase the range little bit
    // so roadblocks and cars spawn further away"); with a small Car Radius the far cull distance
    // shrinks with it, so the band narrows to stay inside the zone the cars are kept in (never culled
    // on sight).
    float bandHi = fminf(230.f, (float)g_carRadius * 2.0f);
    float bandLo = fminf(180.f, bandHi * 0.75f);
    // v3.8 (owner: "when i enable it it should PREFILL the area around the player with cars"): for
    // the first stretch after Enable the band is the WHOLE configured radius from 25 m out, so the
    // parked cars are laid around you immediately instead of in a ring 150 m away. Afterwards the
    // no-pop-in band (180..230 m) is back exactly as before (item 30). The prefill exception is the
    // owner's (v0.3.17: "BUT WITH EXCEPTION FOR INITIAL ENABLE THERE THEY CAN SPAWN CLOSE").
    if (g_prefill) { bandHi = (float)g_carRadius; bandLo = 25.f; }
    // Pass 1 — a real road node in the band (the owner's "on a real road if possible"): roadSpot
    // probes the road network, so the car stands on a street with a lane heading, never on a pier,
    // a beach or the sea. Same probe traffic and roadblocks already use.
    if (roadSpot(c, bandLo, bandHi, pos, heading)) return true;
    // Pass 2 — no road anywhere in the band: bare ground, ground-snapped, but never submerged.
    for (int tries = 0; tries < 12; ++tries) {
        float shift = 0.f;
        const float a = ringAngle(shift);  // v0.3.11: biased ahead; v0.3.18: + speed-scaled forward shift
        const float d = rndF(bandLo, bandHi);
        const Vector3 ctr = ringCenter(c, shift);  // v0.3.18: ring centre shifted forward while moving
        const float x = ctr.x + cosf(a) * d, y = ctr.y + sinf(a) * d;
        float gz;
        if (groundZ(x, y, c.z + 15.f, &gz) && fabsf(gz - c.z) < 10.f && !inWater(x, y, gz) &&
            spotFree(Vector3{x, y, gz}, kSpotGap)) {  // v2.7: never drop a car on another one's spot
            pos.x = x; pos.y = y; pos.z = gz + kSpawnLift;
            heading = rndF(0.f, 6.2831853f);
            return true;
        }
    }
    return false;
}

// _APPLY_VEHICLE_PRESET_BY_HASH (Kerosene vehpresets): kit, parts and livery — visuals only.
const uint64_t kApplyPreset = 0x6641A3E95C5A9BCFull;

// The police preset on a freshly spawned car, with the model's settle frames around the swap.
// Silent when the build lacks the native — the car stays plain. Job-side only (it waits).
// Used by the parked cars and the roadblocks.
void applyPolicePreset(Model* m, Vehicle& out) {
    if (!m->preset || nativeExists(kApplyPreset) == 0) return;
    for (int f = 0; f < 5; ++f) WAIT(0);  // let the model settle before the preset swap
    vh::invoke<void>(kApplyPreset, out, (uint64_t)m->preset);
    for (int f = 0; f < 5; ++f) WAIT(0);
}

// ---------------------------------------------------------------- the async create pipeline (0.3.9)
// The owner's 0.3.8 log (10:36-10:51) proved what the old pipeline could not do: ViceHook's
// spawnPed/spawnVehicle/spawnObject BLOCK the calling fiber in a 300-frame scriptWait loop while
// the game's create task waits for the MODEL to stream — and the far spawn bands (150..270 m) are
// exactly where nothing is streamed yet. Every create burned the full timeout (28 "spawnPed: not
// done after 300 frames" in that session: one zombie per ~12 s), the timed-out tasks stayed
// pinned and completed LATER as untracked ghost cars, and the constantly-running jobs starved the
// 2 s sweep of NPCs (it ran on ~11 % of its passes — "I still see NPC walking around").
//
// The fix is Dead City's own async pipeline, used by BOTH builds (the standalone has no Kerosene
// spawn API either): the batches ISSUE a create — fire the game's create native exactly the way
// ViceHook's spawn.cpp does (token lookup, nativeInit/nativePush64/nativeCall, pin the task through
// the engine's strong-handle helper), push it to g_pending, and return in ONE frame. The tick's
// collectCreates() reaps the finished tasks (status 5 -> unpin -> error at +0x20 / entity at +0x28)
// and adopts or deletes them; creates still running past kLateSec move to the late list and are
// watched up to kLateMax, which kills the ghost cars for good (every late entity is adopted or
// deleted — nothing completes untracked any more). In-flight creates count against every cap and
// reserve their spot (spotRebuild), so nothing over-issues or stacks.
//
// The model preload (warmModels, leonida's loadModel pattern for the whole table) is the other
// half: the create task waits for its model, so requesting every model up front — in parallel,
// once — means the tasks find their model ready and complete in a few frames instead of 300.
//
// Everything here runs on a script fiber: the issue path inside the spawn jobs (worker fiber, may
// WAIT) and collectCreates on the tick (UI fiber — Kerosene's rule: the UI fiber never waits, so
// the adoptions are WAIT-free and the police preset, which needs settle frames, goes through
// presetLater, a worker job). The engine addresses are build 1.0.2.1's (ViceHook's spawn.cpp);
// createPipeOk() falls back to the synchronous spawns on any other build, so nothing breaks.
const uint32_t kViceBuild = 1794606036;
const size_t kPinRva = 0x381A110, kUnpinRva = 0x205D410;  // strong handle helpers: (holder, task) / (holder)
const uint64_t kTaskObject = 0x5A67CA801EB43EC7ull, kTaskVehicle = 0xB160382E3F59FF92ull,
               kTaskPed = 0x50C400F33D4A0D55ull;
const uint64_t kCreateObject = 0xB5D931480F975EE7ull, kCreateVehicle = 0xE964952958DEF7B3ull,
               kCreatePed = 0x84FAC91ED5FE7B56ull;
const uint64_t kRequestModel = 0x9DB903CF05D701C5ull, kHasModelLoaded = 0x622A2E49ED7C4747ull;

const int kCreateMax = 12;       // in-flight creates: the game's create system is capacity-parallel
                                 // (Kerosene 0.13.1: "when room came back every one of them landed"),
                                 // so this is the throughput throttle, not a serialization. v0.3.11:
                                 // 24 -> 12 — the owner's 0.3.10 log showed the 24-deep enable prefill
                                 // SATURATING the create system the moment he started driving (streaming
                                 // load): ~24 tasks stalled at once, went late, and pinned the whole
                                 // pipeline. Half the concurrency stalls far less and still fills fast
                                 // (warm models complete in a few frames; the game builds in parallel).
const int kTrickleMax = 3;       // v0.3.13: while the create system is drowning (g_lateNow >= kLateBackoff)
                                 // issuance drops to this many in flight instead of STOPPING dead. The old
                                 // hard stop silenced the whole pipeline for kLateMax (the owner's "when i
                                 // drive further away nothing spawns"); a trickle keeps feeding the game a
                                 // few creates at a time so it recovers the moment the player eases off.
const double kLateSec = 20.0;    // a task still running past this is on the late list (logged)
const double kLateMax = 75.0;    // a late task older than this is given up on (its handle stays pinned).
                                 // v0.3.11: 600 -> 75 — THE jam fix. The owner's log: ~38 stalled creates
                                 // sat in g_pending for the whole session (600 s = never given up in a
                                 // 7-min session), the total hit the hard cap, createCapFull() stayed true
                                 // and EVERY spawn kind died for the rest of the session ("nothing spawns
                                 // when i drive away"). 75 s drains a stall ~8x faster so the pipeline
                                 // self-heals; the pinned-handle leak stays bounded by the drown gate.
const int kLateBackoff = 8;      // this many late tasks = the game is drowning: (v0.3.11) back the mod off;
                                 // (v0.3.13) the drown gate in createCapFull throttles issuance to kTrickleMax
                                 // here, and only stops entirely at kLateBackoff*3 (a deep-drown list)
const double kRefuseWindow = 5.0;  // a refusal only counts against its model when something else
                                   // was landing in the same window (see noteFail)
const double kDecaySec = 10.0;      // the blacklist self-heal interval
const double kBlockGrace = 10.0;    // an empty block record survives this long, then goes (blockPass)
const int kWarmFrames = 90;         // model preload: bounded wait, then issue anyway

// SEH-guarded reads of the game's memory (ViceHook's spawn.cpp, same guards). readablePtr already
// VirtualQuery-guards; the __try catches a read that passes the query but still faults.
bool memRd(uint64_t p, void* out, size_t n) {
    if (!readablePtr(p, n)) return false;
    __try {
        memcpy(out, reinterpret_cast<void*>(p), n);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
// The game's TLS block for this thread (VIctory moves the game's TLS slots 16 entries up).
uint8_t* gameBlock() { return *reinterpret_cast<uint8_t**>(__readgsqword(0x58) + 0x80); }
// The calling script program, as the task builder finds it: [block + 0x1478]->vtbl[4]().
uint64_t currentProgram() {
    __try {
        auto ctx = *reinterpret_cast<uint8_t**>(gameBlock() + 0x1478);
        if (!ctx) return 0;
        auto fn = (*reinterpret_cast<uint64_t* (***)(void*)>(ctx))[4];
        return reinterpret_cast<uint64_t>(fn(ctx));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}
// This program's token for a task type: the type ranges are 24-byte entries {module, ?, first, end}
// at program +0x148 (count at +0x144); a module's 136-byte type records are at [module + 0x30].
// (ViceHook's tokenFor, verbatim — the same program on both builds has the create task types.)
uint32_t tokenFor(uint64_t typeHash) {
    static uint64_t cachedProgram, cachedHash;
    static uint32_t cachedToken;
    const uint64_t prog = currentProgram();
    uint64_t tab = 0;  // written by memRd — must not be const (the combined declaration made it const)
    if (prog && prog == cachedProgram && typeHash == cachedHash) return cachedToken;
    uint32_t count = 0;
    if (!prog || !memRd(prog + 0x148, &tab, 8) || !memRd(prog + 0x144, &count, 4)) return 0;
    static uint8_t buf[136 * 4096];  // a type range can span up to 4096 records (ViceHook's size)
    for (uint32_t i = 0; i < count && i < 64; ++i) {
        struct { uint64_t mod, x; uint32_t base, end; } e;
        uint64_t recs = 0;
        if (!memRd(tab + i * 24ull, &e, 24) || !memRd(e.mod + 0x30, &recs, 8)) continue;
        for (uint32_t first = e.base; first < e.end; first += 4096) {
            const uint32_t n = e.end - first < 4096 ? e.end - first : 4096;
            if (!memRd(recs + (first - e.base) * 136ull, buf, (size_t)n * 136ull)) break;
            for (uint32_t k = 0; k < n; ++k)
                if (*reinterpret_cast<uint64_t*>(buf + k * 136 + 0x10) == typeHash) {
                    cachedProgram = prog; cachedHash = typeHash; cachedToken = first + k;
                    return cachedToken;
                }
        }
    }
    return 0;
}
uint64_t engineCall(size_t rva, void* a, void* b) {
    __try {
        reinterpret_cast<void (*)(void*, void*)>(static_cast<uint8_t*>(getGameBase()) + rva)(a, b);
        return 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return GetExceptionCode();
    }
}
// Where a strong handle points now (the GC moves objects): [block + 0x1470] -> [+0x1610] + slot *
// [+0x161C], each slot `object | 1 << 56`. (ViceHook's resolveStrong.)
uint64_t resolveStrong(uint32_t handle) {
    __try {
        auto ctx = *reinterpret_cast<uint8_t**>(gameBlock() + 0x1470);
        const uint64_t slots = *reinterpret_cast<uint64_t*>(ctx + 0x1610);
        const uint32_t stride = *reinterpret_cast<uint32_t*>(ctx + 0x161C);
        uint64_t v = 0;
        if (!memRd(slots + ((handle >> 4) & 0xFFFFFF) * static_cast<uint64_t>(stride), &v, 8)) return 0;
        return v & 0x00FFFFFFFFFFFFFFull;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

bool g_createBroken = false;  // set once the pipeline is known unusable: every spawn takes the sync path
bool g_createWarned = false;
bool createPipeOk() {
    if (g_createBroken) return false;
    if (getGameVersion() != kViceBuild) {
        g_createBroken = true;
        queueMsg(KEROSENE_LOG_WARNING,
                 "Dead City: the async spawn pipeline needs build 1.0.2.1 — using the synchronous spawns");
        return false;
    }
    return true;
}
// The task a create native returned: pin it (a running task released early corrupts the heap —
// ViceHook's own finding, spawn.cpp). The create natives are fired cell-for-cell the way its
// spawn.cpp does it, right below.
bool createPin(uint64_t task, uint64_t holder[4]) {
    if (!task || !readablePtr(task, 0x40)) return false;
    if (engineCall(kPinRva, holder, reinterpret_cast<void*>(task))) return false;
    return static_cast<uint32_t>(holder[0]) != 0;
}
// The three create-native call shapes, copied cell-for-cell from ViceHook's spawn.cpp (build
// 1.0.2.1). Each returns the task pointer through p.task and pins it.
bool issueVehicleCreate(Pending& p) {
    const uint32_t token = tokenFor(kTaskVehicle);
    if (!token) {
        if (!g_createWarned) { g_createWarned = true; queueMsg(KEROSENE_LOG_WARNING, "Dead City: no vehicle task type in this script program"); }
        return false;
    }
    uint64_t cells[14] = {p.model->key, 0, 0, 0xFFFFFFFF00000000ull};
    memcpy(&cells[4], &p.pos, 12);
    memcpy(&cells[6], &p.heading, 4);
    cells[7] = 0x10100;
    cells[10] = 0xBF80000000000000ull;
    cells[13] = token;
    nativeInit(kCreateVehicle);
    for (uint64_t c : cells) nativePush64(c);
    p.task = nativeCall()[0];
    return createPin(p.task, p.holder);
}
bool issuePedCreate(Pending& p) {
    const uint32_t token = tokenFor(kTaskPed);
    if (!token) {
        if (!g_createWarned) { g_createWarned = true; queueMsg(KEROSENE_LOG_WARNING, "Dead City: no ped task type in this script program"); }
        return false;
    }
    uint64_t cells[14] = {p.model->key, 0, 0, 0, 1, 0, 1, 0, 0,
                          static_cast<uint32_t>(-15793149), 1, 0, 0, token};
    memcpy(&cells[1], &p.pos, 16);
    memcpy(&cells[3], &p.heading, 4);
    nativeInit(kCreatePed);
    for (uint64_t c : cells) nativePush64(c);
    p.task = nativeCall()[0];
    return createPin(p.task, p.holder);
}
bool issueObjectCreate(Pending& p) {
    const uint32_t token = tokenFor(kTaskObject);
    if (!token) {
        if (!g_createWarned) { g_createWarned = true; queueMsg(KEROSENE_LOG_WARNING, "Dead City: no object task type in this script program"); }
        return false;
    }
    uint64_t cells[11] = {p.model->key, 0, 0, 0, 1, 0, 0, 0, 0, 0, token};
    memcpy(&cells[1], &p.pos, 16);
    nativeInit(kCreateObject);
    for (uint64_t c : cells) nativePush64(c);
    p.task = nativeCall()[0];
    return createPin(p.task, p.holder);
}
// Issue one async create and queue it. The caller has checked the in-flight cap and pushed the
// spot. False when the pipeline is unusable — the caller then falls back to the synchronous spawn.
bool vissue(Pending& p) {
    if (!createPipeOk()) return false;
    bool ok = false;
    switch (p.kind) {
        case CK_CAR_FRESH:
        case CK_TRAF_FRESH:
        case CK_BLK_FRESH_CAR:
        case CK_VEH_RECALL:
        case CK_BLK_RECALL_CAR: ok = issueVehicleCreate(p); break;
        case CK_ZOM_FRESH:
        case CK_ZOM_WAVE:
        case CK_ZOM_RECALL:     ok = issuePedCreate(p); break;
        case CK_BLK_FRESH_PROP:
        case CK_BLK_RECALL_PROP: ok = issueObjectCreate(p); break;
    }
    if (!ok) return false;
    p.issuedAt = g_tNow;
    g_pending.push_back(p);
    return true;
}
// How many creates of each family are in flight — the caps count them exactly like live entities
// (a batch must not over-issue while the game is still building what was already asked for).
int pendingCars() {
    int n = 0;
    for (const Pending& p : g_pending)
        if (p.kind == CK_CAR_FRESH || (p.kind == CK_VEH_RECALL && p.recKind == 0)) ++n;
    return n;
}
int pendingTraf() {
    int n = 0;
    for (const Pending& p : g_pending)
        if (p.kind == CK_TRAF_FRESH || (p.kind == CK_VEH_RECALL && p.recKind == 1)) ++n;
    return n;
}
int pendingZoms() {
    int n = 0;
    for (const Pending& p : g_pending)
        if (p.kind == CK_ZOM_FRESH || p.kind == CK_ZOM_WAVE || p.kind == CK_ZOM_RECALL) ++n;
    return n;
}
// v0.3.17: the vehicles this script currently OWNS — every car it holds (parked incl. the adopted ones,
// traffic, roadblock cars) + vehicle creates still in flight (they become owned the moment they land,
// exactly like the ped side). Mirrors ownedPeds() (v0.3.14); every vehicle spawn path keeps this at or
// below kVehOwnBudget. Pure list arithmetic (no natives) — safe on the hot path.
int ownedVehicles() {
    int n = (int)g_cars.size() + (int)g_traf.size();
    for (const Block& b : g_blocks)
        if (exists(b.car)) ++n;
    for (const Pending& p : g_pending)
        if (p.kind == CK_CAR_FRESH || p.kind == CK_TRAF_FRESH || p.kind == CK_BLK_FRESH_CAR ||
            p.kind == CK_VEH_RECALL || p.kind == CK_BLK_RECALL_CAR) ++n;
    return n;
}
// v0.3.10: the in-flight cap counts ACTIVE creates only. A create still running past kLateSec goes on
// the late watch list (still reaped when it lands — no ghost cars) but stops counting against the cap,
// so a batch of stalled creates cannot starve every spawn kind (owner: abandoned traffic stuck at
// "0 of 150" while parked/zombie creates sat stuck against the shared cap). A hard total cap still
// bounds the list, so a drowned create system cannot accumulate pendings without limit.
int activeCreates() {
    int n = 0;
    for (const Pending& p : g_pending)
        if (p.lateAt == 0) ++n;
    return n;
}
// v0.3.11: how many creates are on the late watch list RIGHT NOW. collectCreates (the tick) refreshes
// it every frame; the batches (worker fiber, same thread) read it through createCapFull below.
int g_lateNow = 0;
const int kHardCreateMax = 48;  // v0.3.11: a pure safety bound (was kCreateMax + 16 = 40, which was the
                                // thing that JAMMED — see kLateMax). With the active cap (12) + the drown
                                // gate (8 late) the total stays near ~20, so this never binds; it only
                                // catches a pathological accumulate.
bool createCapFull() {
    // v0.3.13 — the DROWN GATE is a THROTTLE, not a hard stop. The owner's 0.3.10/0.3.11 logs: a burst
    // of creates all stalled at once the moment he started driving (the game's create system competes
    // with road streaming for the same frames), every one went late past kLateSec, and the old HARD stop
    // (>= kLateBackoff late = issue NOTHING) silenced the whole pipeline for kLateMax (75 s) — "when i
    // drive further away nothing spawns again". Now a late list only throttles issuance down to a trickle
    // (kTrickleMax in flight), so the create system keeps being fed a few at a time and recovers the
    // moment the player stops; only a truly deep late list (kLateBackoff*3) stops issuing entirely.
    // (1) the throughput throttle: at most kCreateMax (or kTrickleMax while drowning) creates in flight;
    // (2) the deep-drown hard stop;
    // (3) the hard total bound, a safety net only.
    // v0.3.15 — the trickle trigger is PROACTIVE now: the moment even ONE create goes late (g_lateNow
    // >= 1) issuance drops to kTrickleMax, instead of waiting for kLateBackoff (8) to have ALREADY
    // stalled and pinned. The owner's 0.3.14 log showed 14 late/pinned creates piled up before the old
    // reactive gate reacted — and a save-load that lands on that pile is what hangs the loader (the
    // pinned create tasks never complete, the world never settles), the same pile that lands cars late
    // right in front of the player ("10 m in front of my while driving"). Throttling on the first stall
    // keeps the pile small; the enable prefill is unaffected (its creates complete in frames, so nothing
    // goes late while standing still and the cap stays kCreateMax).
    const int cap = (g_lateNow >= 1) ? kTrickleMax : kCreateMax;
    if (activeCreates() >= cap) return true;
    if (g_lateNow >= kLateBackoff * 3) return true;
    return (int)g_pending.size() >= kHardCreateMax;
}
// The fails cell of a pending's model, whatever the table (Model and ZModel differ in layout —
// fails sits at a different offset in each — so the zombie kinds are cast back to ZModel*. The
// pointer itself is the same; only the field offset differs. name/key are at identical offsets.)
int* failsOf(const Pending& p) {
    return (p.kind == CK_ZOM_FRESH || p.kind == CK_ZOM_WAVE || p.kind == CK_ZOM_RECALL)
               ? &reinterpret_cast<ZModel*>(p.model)->fails
               : &p.model->fails;
}
const char* kindName(int kind) {
    switch (kind) {
        case CK_CAR_FRESH: return "parked car";
        case CK_TRAF_FRESH: return "traffic car";
        case CK_BLK_FRESH_CAR: return "roadblock car";
        case CK_BLK_FRESH_PROP: return "roadblock prop";
        case CK_ZOM_FRESH: return "zombie";
        case CK_ZOM_WAVE: return "wave zombie";
        case CK_ZOM_RECALL: return "zombie recall";
        case CK_VEH_RECALL: return "car recall";
        case CK_BLK_RECALL_CAR: return "roadblock recall car";
        case CK_BLK_RECALL_PROP: return "roadblock recall prop";
    }
    return "create";
}

// ---------------------------------------------------------------- refusal tolerance (0.3.9)
// The game refuses creates when its spawn system is saturated (Kerosene's own note: "no room for
// one more ped with ~120 spawned") — and a refusal is the SYSTEM's problem, not the model's. The
// old 3-strike blacklist killed models for the whole session on such refusals alone (the v3.7
// disaster). Now: a refusal counts against its model ONLY when something else was landing in the
// same kRefuseWindow (the system demonstrably serves — this model's refusal is its own problem);
// during pure congestion nothing is counted. A success resets the count and marks the system as
// serving. And the blacklist self-heals: every kDecaySec a blacklisted model drops back to 2 (a
// probe allowance), so a model refused during a flood gets another chance instead of dying.
double g_lastGoodSpawn = -1e9;
void noteFail(int* fails, const char* name, const char* what) {
    if (g_tNow - g_lastGoodSpawn > kRefuseWindow) return;  // congestion: not the model's fault
    if (++*fails == 3) queueMsg(KEROSENE_LOG_INFO, "%s: %s refused 3x (blacklisted)", what, name);
}
void noteGood(int* fails) {
    *fails = 0;
    g_lastGoodSpawn = g_tNow;
}
void decayBlacklist() {
    static double next = 0;
    if (g_tNow < next) return;
    next = g_tNow + kDecaySec;
    auto decay = [](Model* t, size_t n) {
        for (size_t i = 0; i < n; ++i)
            if (t[i].fails >= 3) t[i].fails = 2;
    };
    decay(g_civilians, sizeof g_civilians / sizeof g_civilians[0]);
    decay(g_police, sizeof g_police / sizeof g_police[0]);
    decay(g_barriers, sizeof g_barriers / sizeof g_barriers[0]);
    decay(g_coneProps, sizeof g_coneProps / sizeof g_coneProps[0]);
    for (int i = 0; i < 3; ++i)
        if (g_zombieModels[i].fails >= 3) g_zombieModels[i].fails = 2;
}

// ---------------------------------------------------------------- the model preload (0.3.9)
void warmModels() {
    static bool requested = false;
    if (!requested) {
        auto req = [](Model* t, size_t n) {
            for (size_t i = 0; i < n; ++i) vh::invoke<void>(kRequestModel, t[i].key, false);
        };
        req(g_civilians, sizeof g_civilians / sizeof g_civilians[0]);
        req(g_police, sizeof g_police / sizeof g_police[0]);
        req(g_barriers, sizeof g_barriers / sizeof g_barriers[0]);
        req(g_coneProps, sizeof g_coneProps / sizeof g_coneProps[0]);
        for (int i = 0; i < 3; ++i) vh::invoke<void>(kRequestModel, g_zombieModels[i].key, false);
        requested = true;
    }
    auto allLoaded = [](Model* t, size_t n) {
        for (size_t i = 0; i < n; ++i)
            if (!vh::invoke<bool>(kHasModelLoaded, t[i].key)) return false;
        return true;
    };
    const bool zok = vh::invoke<bool>(kHasModelLoaded, g_zombieModels[0].key) &&
                     vh::invoke<bool>(kHasModelLoaded, g_zombieModels[1].key) &&
                     vh::invoke<bool>(kHasModelLoaded, g_zombieModels[2].key);
    if (zok && allLoaded(g_civilians, sizeof g_civilians / sizeof g_civilians[0]) &&
        allLoaded(g_police, sizeof g_police / sizeof g_police[0]) &&
        allLoaded(g_barriers, sizeof g_barriers / sizeof g_barriers[0]) &&
        allLoaded(g_coneProps, sizeof g_coneProps / sizeof g_coneProps[0]))
        return;
    for (int f = 0; f < kWarmFrames; ++f) {
        WAIT(0);
        const bool zk = vh::invoke<bool>(kHasModelLoaded, g_zombieModels[0].key) &&
                        vh::invoke<bool>(kHasModelLoaded, g_zombieModels[1].key) &&
                        vh::invoke<bool>(kHasModelLoaded, g_zombieModels[2].key);
        if (zk && allLoaded(g_civilians, sizeof g_civilians / sizeof g_civilians[0]) &&
            allLoaded(g_police, sizeof g_police / sizeof g_police[0]) &&
            allLoaded(g_barriers, sizeof g_barriers / sizeof g_barriers[0]) &&
            allLoaded(g_coneProps, sizeof g_coneProps / sizeof g_coneProps[0]))
            return;
    }
    // Stragglers: issue anyway — the create task waits for its model and the collector reaps it
    // whenever the game gets to it (the late list).
}

// ---------------------------------------------------------------- the deferred police preset
// The preset swap wants settle frames around it (applyPolicePreset WAITs), and the UI fiber never
// waits — so completed police cars queue their preset here and a worker job applies it. The swap
// takes the vector by swap: a new request during the job's WAIT goes into a fresh vector and posts
// a new job (the flag is cleared right after the swap, so nothing is ever stranded).
// The request carries the car's dress state: the old synchronous order was preset -> restoreDress
// -> open door, and the preset swap may reset the vehicle's condition, so the job re-applies the
// dress and the open door AFTER the swap — the final state is exactly what the sync path produced.
void keepZom(Ped& z);   // defined with the zombie machinery below (the adoptions call them)
void zombieTask(Zom& z);
struct PresetReq {
    Vehicle v;
    Model* m = nullptr;
    bool fixed = true;
    int burstTyre = -1;
    int openDoor = -1;
};
std::vector<PresetReq> g_presetQ;
bool g_presetJobPending = false;
void presetJobFn(void*) {
    std::vector<PresetReq> q;
    q.swap(g_presetQ);
    g_presetJobPending = false;
    for (PresetReq& r : q) {
        if (!exists(r.v)) continue;  // destroyed or cleared while queued
        applyPolicePreset(r.m, r.v);
        restoreDress(r.v, r.fixed, r.burstTyre);
        if (r.openDoor >= 0) VEHICLE::SET_VEHICLE_DOOR_OPEN(r.v, r.openDoor, FALSE, TRUE);
    }
}
void presetLater(const Vehicle& v, Model* m, bool fixed, int burstTyre, int openDoor) {
    if (!m || !m->preset || nativeExists(kApplyPreset) == 0) return;
    g_presetQ.push_back({v, m, fixed, burstTyre, openDoor});
    if (!g_presetJobPending && postJob("Dead City: police preset", presetJobFn)) g_presetJobPending = true;
}

// ---------------------------------------------------------------- block records by tag
// A roadblock is built across several creates (the car, then its row); they all carry the block's
// tag. The block record is pushed at ISSUE time (so its spot is reserved and its parts land in a
// record that exists), but a refused build or a grace-erased empty record means a part can arrive
// at a tag with no record — blockEnsure re-creates it.
Block* blockByTag(int tag) {
    for (Block& b : g_blocks)
        if (b.tag == tag) return &b;
    return nullptr;
}
Block& blockEnsure(int tag) {
    Block* b = blockByTag(tag);
    if (b) return *b;
    Block nb{};
    nb.car = Entity{};
    nb.nProps = 0;
    nb.tag = tag;
    nb.bornAt = g_tNow;
    g_blocks.push_back(nb);
    return g_blocks.back();
}

// ---------------------------------------------------------------- the adoptions (WAIT-free)
// Every completed create lands here. None of them waits (the UI fiber runs the collector), so the
// police preset goes through presetLater. The model's fail count is reset by the caller (noteGood)
// before these run; the record re-insertion on refusal is the caller's too.
void adoptCarFresh(Vehicle v, const Pending& p) {
    keepCar(v);
    bool fixed = true;
    int burstTyre = -1;
    dressCar(v, &fixed, &burstTyre);
    const int openDoor = openRandomDoor(v);
    if (p.police) presetLater(v, p.model, fixed, burstTyre, openDoor);  // the job re-dresses after the swap
    Car c;
    c.v = v;
    c.police = p.police;
    c.m = p.model;
    c.fixed = fixed;
    c.burstTyre = burstTyre;
    c.openDoor = openDoor;
    g_cars.push_back(c);
    Vehicle repl = p.replace;  // p is const and deleteEntity clears its argument: work on a copy
    if (repl.valid()) deleteEntity(repl);  // our car took the street spot (v2.9 path 0)
}
void adoptTrafFresh(Vehicle v, const Pending& p) {
    keepCar(v);  // engine off: abandoned, not driving — full physics, it just never moves itself
    bool fixed = true;
    int burstTyre = -1;
    dressCar(v, &fixed, &burstTyre);
    const int openDoor = openRandomDoor(v);
    Traf t;
    t.v = v;
    t.m = p.model;
    t.fixed = fixed;
    t.burstTyre = burstTyre;
    t.openDoor = openDoor;
    g_traf.push_back(t);
}
void adoptBlockFreshCar(Vehicle v, const Pending& p) {
    Block& b = blockEnsure(p.blockTag);
    keepCar(v);
    bool fixed = true;
    int burstTyre = -1;
    dressCar(v, &fixed, &burstTyre);  // the Car State setting dresses the roadblock cars too
    b.car = v;
    b.fixed = fixed;
    b.burstTyre = burstTyre;
    b.openDoor = openRandomDoor(v);  // the open-door rule covers every spawned car
    if (p.model) b.m = p.model;
    presetLater(v, p.model, fixed, burstTyre, b.openDoor);  // the job re-dresses after the swap
}
void adoptPropInto(Block& b, Entity e, Model* m) {
    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(e, TRUE, TRUE);
    ENTITY::SET_ENTITY_VISIBLE(e, TRUE);
    ENTITY::SET_ENTITY_DYNAMIC(e, TRUE);     // v0.3.21: physics + gravity ...
    ENTITY::SET_ENTITY_HAS_GRAVITY(e, TRUE); // v0.3.21: ... so the prop settles onto the road
    if (b.nProps < 6) {
        b.props[b.nProps] = e;
        b.pmodel[b.nProps] = m;
        ++b.nProps;
    } else {
        deleteEntity(e);  // the row is full: the extra prop goes
    }
}
void adoptBlockFreshProp(Entity e, const Pending& p) {
    adoptPropInto(blockEnsure(p.blockTag), e, p.model);
}
void adoptZom(Ped e, const Pending& p, int state) {
    keepZom(e);
    Zom z;
    z.p = e;
    z.m = reinterpret_cast<ZModel*>(p.model);  // the pending's model is this zombie's ZModel* (see failsOf)
    z.state = state;
    z.noisePos = p.noise;  // the player's spot at issue time (CK_ZOM_FRESH) or the noise (CK_ZOM_WAVE)
    z.nextTask = g_tNow + rndF(0.5, 2.0);
    z.dead = false;
    zombieTask(z);
    g_zoms.push_back(z);
}
void adoptZomRecall(Ped e, const Pending& p) {
    keepZom(e);
    Zom z;
    z.p = e;
    z.m = reinterpret_cast<ZModel*>(p.model);  // the pending's model is this zombie's ZModel* (see failsOf)
    z.state = 0;
    z.noisePos = p.pos;
    z.nextTask = g_tNow + rndF(0.5, 2.0);
    if (p.wasDead) {
        // Re-lay the body exactly where it fell (leonida's finishOff recipe): ragdoll on, blocking
        // flags cleared, then the kill. It follows the normal corpse rules from here.
        PED::SET_PED_CAN_RAGDOLL(e, TRUE);
        PED::CLEAR_RAGDOLL_BLOCKING_FLAGS(e, 0x7FFFFFFF);
        PED::APPLY_DAMAGE_TO_PED(e, 100000, 0, me(), FALSE, 0);
        if (ENTITY::GET_ENTITY_HEALTH(e) > 0) ENTITY::SET_ENTITY_HEALTH(e, 0, Entity{}, FALSE, FALSE);
        z.dead = true;
        z.diedAt = g_tNow;
        ++g_zomsDown;
    } else {
        z.dead = false;
        zombieTask(z);
    }
    g_zoms.push_back(z);
}
void adoptVehRecall(Vehicle v, const Pending& p) {
    keepCar(v);
    restoreDress(v, p.fixed, p.burstTyre);
    if (p.openDoor >= 0) VEHICLE::SET_VEHICLE_DOOR_OPEN(v, p.openDoor, FALSE, TRUE);
    if (p.recKind == 0) presetLater(v, p.model, p.fixed, p.burstTyre, p.openDoor);
    if (p.recKind == 0) {
        Car c;
        c.v = v;
        c.police = p.model->preset != 0;
        c.m = p.model;
        c.fixed = p.fixed;
        c.burstTyre = p.burstTyre;
        c.openDoor = p.openDoor;
        g_cars.push_back(c);
    } else {
        Traf t;
        t.v = v;
        t.m = p.model;
        t.fixed = p.fixed;
        t.burstTyre = p.burstTyre;
        t.openDoor = p.openDoor;
        g_traf.push_back(t);
    }
}
void adoptBlockRecallCar(Vehicle v, const Pending& p) {
    Block& b = blockEnsure(p.blockTag);
    keepCar(v);
    restoreDress(v, p.fixed, p.burstTyre);
    if (p.openDoor >= 0) VEHICLE::SET_VEHICLE_DOOR_OPEN(v, p.openDoor, FALSE, TRUE);
    b.car = v;
    b.m = p.model;
    b.fixed = p.fixed;
    b.burstTyre = p.burstTyre;
    b.openDoor = p.openDoor;
    presetLater(v, p.model, p.fixed, p.burstTyre, p.openDoor);
}
void adoptBlockRecallProp(Entity e, const Pending& p) {
    adoptPropInto(blockEnsure(p.blockTag), e, p.model);
    // v0.3.19: restore the prop's exact saved rotation (the matched GET/SET pair, units cancel). A
    // recalled barrier/cone/barrel comes back the way it stood — or the way the player left it lying.
    // exists() guards the row-full case (adoptPropInto deletes the extra prop; the local handle stays
    // non-zero but the entity is gone, and DOES_ENTITY_EXIST catches it).
    if (exists(e)) ENTITY::SET_ENTITY_ROTATION(e, p.propRot, 2, TRUE);
}

// ---------------------------------------------------------------- the collector (runs on the tick)
int ownedPeds();  // v0.3.14: defined below with aliveZoms(); the collector's refusal guard reads it
void collectCreates() {
    int late = 0;
    for (size_t i = 0; i < g_pending.size();) {
        Pending p = g_pending[i];  // a copy: an adoption may push into the lists (lateAt is written
                                   // through the index below — the copy's field is not the live one)
        uint64_t q[8] = {};
        const uint64_t at = resolveStrong(static_cast<uint32_t>(p.holder[0]));
        const bool readable = at != 0 && memRd(at, q, sizeof q);
        const int status = readable ? (int)((q[2] >> 16) & 0xFF) : 3;  // unreadable: treat as running
        if (status != 5) {
            // Still running — or the handle does not resolve (yet). KEEP WATCHING: erasing here
            // would orphan the entity the moment it lands, which is the ghost-car problem itself.
            // The late rules cap the watch; a given-up handle stays pinned (ViceHook's own
            // post-timeout behaviour — a small, bounded leak).
            if (g_pending[i].lateAt == 0 && g_tNow - p.issuedAt > kLateSec) {
                g_pending[i].lateAt = g_tNow;
                queueMsg(KEROSENE_LOG_INFO, "create: %s still running after %.0f s - watching it",
                         kindName(p.kind), g_tNow - p.issuedAt);
            }
            if (g_pending[i].lateAt && g_tNow - g_pending[i].lateAt > kLateMax) {
                g_pending.erase(g_pending.begin() + (long)i);
                continue;
            }
            if (g_pending[i].lateAt) ++late;
            ++i;
            continue;
        }
        // Done: release the pin — only once it is done, an early release corrupted the heap.
        engineCall(kUnpinRva, p.holder, nullptr);
        const bool refused = (q[4] != 0);
        Entity ent;
        ent.a = q[5];
        ent.b = q[6];
        g_pending.erase(g_pending.begin() + (long)i);
        if (!g_masterOn || g_resetPending) {  // landed after the city was handed back, or mid-reset: it goes with it
            if (ent.valid()) deleteEntity(ent);
            continue;
        }
        if (refused || !ent.valid()) {
            // v0.3.14: a zombie-ped refusal while the script is at/near its ped-ownership budget is the
            // GAME'S cap, not the model's — counting it is what blacklisted all three zombie models on
            // the owner's 0.3.13 session. noteFail's congestion window does NOT cover this (something
            // else is always landing during the enable prefill, so the window keeps refreshing), so the
            // budget is checked here directly. This create was just erased from g_pending and was never
            // owned (it was refused), so ownedPeds() is the accurate current count.
            const bool pedCap = (p.kind == CK_ZOM_FRESH || p.kind == CK_ZOM_WAVE || p.kind == CK_ZOM_RECALL)
                                && ownedPeds() >= kPedOwnBudget - 8;
            // v0.3.17: the vehicle twin — a refusal while the script is at/near its vehicle-ownership
            // budget is the GAME'S cap, not the model's (the 0.3.16 log blacklisted a recalled model
            // this way: "vehicle recall: spawnVehicle refused asterope2 (blacklisted)" right after
            // "this script already owns 100 vehicles"). This create was just erased from g_pending and
            // was never owned (it was refused), so ownedVehicles() is the accurate current count.
            const bool vehCap = (p.kind == CK_CAR_FRESH || p.kind == CK_TRAF_FRESH || p.kind == CK_BLK_FRESH_CAR ||
                                 p.kind == CK_VEH_RECALL || p.kind == CK_BLK_RECALL_CAR)
                                && ownedVehicles() >= kVehOwnBudget - 8;
            if (p.model && !pedCap && !vehCap) noteFail(failsOf(p), p.model->name, kindName(p.kind));
            // The memories come back: a refused recall re-inserts its record for a later pass. The
            // spawn sites consumed the record at ISSUE time (exactly like the old synchronous code
            // consumed it on success); a refusal is the only path that puts it back. A roadblock's
            // record is NOT re-inserted (old recallBlock consumed it once ANY part spawned — a
            // fully refused build leaves an empty record that blockPass grace-erases).
            if (p.kind == CK_ZOM_RECALL) g_recs.push_back(p.zrec);
            else if (p.kind == CK_VEH_RECALL) g_vrecs.push_back(p.vrec);
            continue;
        }
        // v0.3.15: landing-distance guard (owner, 2026-12-20: "some cars spawn but like 10m in front of
        // my while driving and i hit the car/roadblock because of this??? can you make the things Spawn
        // far away!!!"). A fresh vehicle is issued 120 m+ out, but the create task streams for seconds
        // while the player — biased FORWARD (v0.3.11) — closes the gap, so it lands on top of him. The
        // safe runway scales with his speed: standing still 8 m is fine (the enable prefill places from
        // 25 m); at 30 m/s he needs ~70 m to see and avoid it. Anything landing inside that is deleted —
        // the batch re-issues later. Fresh parked/traffic only: a recall lands where the player drove
        // back to (that is the whole memory), and roadblocks keep their own spot logic.
        // v0.3.17 (owner: "never like 10m in front, BUT WITH EXCEPTION FOR INITIAL ENABLE THERE THEY
        // CAN SPAWN CLOSE"): the runway guard now SPARES the enable prefill — close spawns there are
        // the whole point (the prefill fills the block around the player from 25 m out).
        if (!g_prefill && (p.kind == CK_CAR_FRESH || p.kind == CK_TRAF_FRESH)) {
            const Ped pp = me();
            if (exists(pp) && dist(coords(pp), coords(ent)) < 8.f + g_playerSpeed * 2.f) {
                deleteEntity(ent);  // the pin was released above (done-task), so deleting is safe; the
                                    // spot cache frees the reserved spot on its next rebuild
                continue;
            }
        }
        // v0.3.17: landing-time overlap check (owner: "some cars sometimes spawn inside cars glitching
        // them, add a check befor spawn"). The issue-time spotFree only knows Dead City's own entities
        // and the spot cache — the game's own cars (unadopted parked, released adopted) and anything
        // that moved onto the reserved spot while the create streamed are invisible to it, and a car
        // that lands inside another one bursts them apart (the physics solver). Every landed VEHICLE
        // is now checked against the game's real nearby list: another vehicle within kSpotGap of the
        // landing point (other than the one that just landed) means the landing goes — fresh cars are
        // deleted (the batch re-issues), a parked/traffic recall goes back to the record list. Props
        // and zombies are not checked (the owner asked about cars; a prop brushing a car is cosmetic).
        if (p.kind == CK_CAR_FRESH || p.kind == CK_TRAF_FRESH || p.kind == CK_BLK_FRESH_CAR ||
            p.kind == CK_VEH_RECALL || p.kind == CK_BLK_RECALL_CAR) {
            const Vector3 lc = coords(ent);
            bool overlap = false;
            for (const Entity& o : nearPoint(lc, kSpotGap, false, true).vehs)
                if ((o.a != ent.a || o.b != ent.b) && exists(o) && dist(coords(o), lc) < kSpotGap) {
                    overlap = true;
                    break;
                }
            if (overlap) {
                deleteEntity(ent);  // the pin was released above (done-task), so deleting is safe
                if (p.kind == CK_VEH_RECALL) g_vrecs.push_back(p.vrec);  // the memory comes back for a later pass
                continue;
            }
        }
        if (p.model) noteGood(failsOf(p));
        switch (p.kind) {
            case CK_CAR_FRESH: adoptCarFresh(ent, p); break;
            case CK_TRAF_FRESH: adoptTrafFresh(ent, p); break;
            case CK_BLK_FRESH_CAR: adoptBlockFreshCar(ent, p); break;
            case CK_BLK_FRESH_PROP: adoptBlockFreshProp(ent, p); break;
            case CK_ZOM_FRESH: adoptZom(ent, p, 0); break;
            case CK_ZOM_WAVE: adoptZom(ent, p, 1); break;
            case CK_ZOM_RECALL: adoptZomRecall(ent, p); break;
            case CK_VEH_RECALL: adoptVehRecall(ent, p); break;
            case CK_BLK_RECALL_CAR: adoptBlockRecallCar(ent, p); break;
            case CK_BLK_RECALL_PROP: adoptBlockRecallProp(ent, p); break;
        }
    }
    // v0.3.11: publish the late count for the drown gate in createCapFull (the batches read it this
    // same tick — collectCreates runs at the very top of deadCityTick, before any job is posted).
    g_lateNow = late;
    // A deep late list means the game's create system is drowning: back the whole mod off (the
    // v3.8 throttle reads g_spawnBackoffUntil) instead of forcing more creates into it.
    if (late >= kLateBackoff) g_spawnBackoffUntil = g_tNow + kBackoffSec;
}

void spawnCarBatch(int budget) {
    if (!g_masterOn || !g_carsOn) return;  // paused or toggled off while this job was queued: spawn nothing
    static bool presetWarned = false;
    if (nativeExists(kApplyPreset) == 0 && !presetWarned) {
        presetWarned = true;
        queueMsg(KEROSENE_LOG_WARNING, "police preset native missing: police cars will spawn plain");
    }
    warmModels();  // v0.3.9: preload the model tables once (this job's fiber may WAIT — that is the point)
    for (int i = 0; i < budget && (int)g_cars.size() + pendingCars() < 256; ++i) {
        if (!g_masterOn) return;  // v3.1: paused mid-batch — stop, do not leave stragglers behind
        const Ped p = me();
        if (!exists(p)) return;
        if (ownedVehicles() >= kVehOwnBudget) break;  // v0.3.17: the per-script vehicle-ownership budget (the game refuses past ~98)
        const bool wantPolice = g_policeCars && g_policeRarity > 1 && (int)(rnd() % (uint32_t)g_policeRarity) == 0;
        Model* ok[64];
        Model* m = wantPolice ? pickFrom(g_police, sizeof g_police / sizeof g_police[0], ok, 64)
                              : pickFrom(g_civilians, sizeof g_civilians / sizeof g_civilians[0], ok, 64);
        if (!m && wantPolice) m = pickFrom(g_civilians, sizeof g_civilians / sizeof g_civilians[0], ok, 64);
        if (!m) {
            queueMsg(KEROSENE_LOG_WARNING, "no spawnable car model left (each failed 3x)");
            return;
        }
        Vector3 pos;
        float heading;
        Vehicle replace;
        if (!placeCar(pos, heading, replace)) continue;  // a placement problem, not a model problem
        // v0.3.9: the async issue path — fire the create, pin the task, return in ONE frame. The
        // collector on the tick adopts the car when the task lands (or deletes it if the game refused).
        // The old synchronous spawnVehicleT blocked this fiber up to 300 frames per car at the far
        // bands (the owner's "1 car every few seconds" + the ghost cars); this is the fix.
        if (createPipeOk()) {
            if (createCapFull()) break;  // the create system is busy: the collector reaps soon
            Pending q;
            q.kind = CK_CAR_FRESH;
            q.model = m;
            q.pos = pos;
            q.heading = heading;
            q.police = wantPolice;
            q.replace = replace;
            if (vissue(q)) {
                spotPush(pos);  // reserve the spot: the next probe in this batch must see the in-flight car
                continue;
            }
            // the issue failed (no token / pin refused): fall through to the synchronous spawn for this one
        }
        Vehicle out{};
        if (!spawnVehicleT(m->key, pos, heading, &out)) {
            // v0.3.17: a refusal near the ownership budget is the GAME'S cap, not the model's (the ped
            // side's rule, v0.3.14) — only count it when there was room to own one more.
            if (!g_spawnStalled && ownedVehicles() < kVehOwnBudget - 8 && ++m->fails == 3) queueMsg(KEROSENE_LOG_INFO, "spawnVehicle refused %s (blacklisted)", m->name);
            continue;
        }
        keepCar(out);
        applyPolicePreset(m, out);
        bool fixed = true;
        int burstTyre = -1;
        dressCar(out, &fixed, &burstTyre);
        const int openDoor = openRandomDoor(out);  // ~15% of the cars get a door, bonnet or trunk left open
        Car c;
        c.v = out;
        c.police = wantPolice;
        c.m = m;           // the memory restores this exact model (v2.5)
        c.fixed = fixed;
        c.burstTyre = burstTyre;
        c.openDoor = openDoor;
        g_cars.push_back(c);
        spotPush(pos);  // v3.8: the next placement probe in this batch must see it
        if (replace.valid()) deleteEntity(replace);  // our car took the street spot
    }
}

// ---------------------------------------------------------------- abandoned traffic
// Cars left on the streets where the traffic stopped — the city abandoned mid-rush. Each one
// spawns on a real road node in a real lane heading with no driver and NO drive task: its velocity
// is zero only because nothing moves it, never locked — ram one with your car and it rolls like
// any physics object. The engine is off (abandoned, not driving) and the Car State setting dresses
// them like the parked cars. Distant cars are recycled by the tick so the streets near the player
// stay stocked; the player's own vehicle is never touched.
// The spawn band (owner, 2026-12-18): fresh traffic forms from 150 m out (v0.3.17: the inner edge is 150, was 120 in 0.3.13) — never at your feet, so
// turning the camera never catches a car appearing — and stays well inside the 300 m cull radius.
// v2.9: the outer edge is the Traffic Range setting (Tight 180 / Normal 200 / Wide 260 m); the
// inner edge stays low enough that nothing pops in at your feet whatever the range.
// v3.8: during the enable prefill the inner edge drops to 25 m, so the streets around you fill with
// wrecked cars right away; the moment prefill ends the no-pop-in edge is back.
// v0.3.17: steady inner edge 120 -> 150 (owner: "increase the range little bit so roadblocks and cars
// spawn further away and never like 10m in front, BUT WITH EXCEPTION FOR INITIAL ENABLE THERE THEY CAN
// SPAWN CLOSE") — the prefill exception (25 m) is unchanged.
float trafBandLo() { return g_prefill ? 25.f : 150.f; }  // v0.3.17: steady inner edge 120 -> 150
float trafBandHi() { return g_trafficRange == 0 ? 180.f : (g_trafficRange == 2 ? 260.f : 200.f); }
// v3.3: how far off the road's centreline a traffic car stands — into the lane to the RIGHT of its
// own direction of travel (right-hand traffic keeps right). The road node is the centreline (the
// owner: the cars were "all in the middle"), so every car is offset by this into its lane. Tunable.
const float kLaneOff = 2.0f;

// The road node nearest a point (Kerosene's roadNear: the drive task keeps to roads — a point off
// them it cannot reach). The point is tried at two heights (node heights are unreliable) and the
// closest node within maxD of it is kept. False when there is no road anywhere near.
bool roadNode(Vector3 at, float maxD, Vector3* out, float* outHeading) {
    alignas(16) float pos[8] = {};
    alignas(16) float hdg[4] = {};
    Vector3 best{};
    float bestD = maxD, bestH = 0.f;
    bool found = false;
    for (float dz : {0.f, 8.f}) {
        memset(pos, 0, sizeof pos);
        memset(hdg, 0, sizeof hdg);
        Vector3 probe = at;
        probe.z += dz;
        if (!PATHFIND::GET_CLOSEST_VEHICLE_NODE_WITH_HEADING(probe, reinterpret_cast<Any>(pos),
                                                             reinterpret_cast<Any>(hdg), 1, 3.0f, FALSE))
            continue;
        if (pos[0] != pos[0] || pos[1] != pos[1] || pos[2] != pos[2]) continue;  // NaN check (leonida)
        const float dx = pos[0] - at.x, dy = pos[1] - at.y;
        const float d = sqrtf(dx * dx + dy * dy);
        if (d < bestD) {
            bestD = d;
            best.x = pos[0]; best.y = pos[1]; best.z = pos[2];
            bestH = hdg[0];
            found = true;
        }
    }
    if (found) { *out = best; *outHeading = bestH; }
    return found;
}

// The real road surface at (x, y), plus the spawn lift: the road node's z is a hint, not the tarmac
// (node heights are unreliable — roadNode itself probes two of them), so the spawn z comes from the
// collision-ground probe (the same native the ground-snapped fallbacks use) with the node z as the
// fallback. A car spawned this way starts a hair above the tarmac and settles, never clipping it.
float surfaceZ(float x, float y, float fallback) {
    float gz;
    if (groundZ(x, y, fallback + 10.f, &gz) && fabsf(gz - fallback) < 15.f) return gz + kSpawnLift;
    return fallback + kSpawnLift;
}

// A road-node spot on a ring lo..hi m from the player: real streets, real lane headings. Up to 12
// probes; a probe with no road near it is simply skipped (a placement problem, not a model problem).
// v2.7: a node another car (or a remembered car) already holds is skipped too — the node snap is
// what stacked cars on top of each other (several ring points snap to the SAME nearest node), and
// the overlap is what burst them apart.
bool roadSpot(const Vector3& c, float lo, float hi, Vector3& pos, float& heading) {
    for (int tries = 0; tries < 12; ++tries) {
        float shift = 0.f;
        const float a = ringAngle(shift);  // v0.3.11: biased ahead; v0.3.18: + speed-scaled forward shift
        const float d = rndF(lo, hi);
        const Vector3 ctr = ringCenter(c, shift);  // v0.3.18: ring centre shifted forward while moving
        Vector3 at{};
        at.x = ctr.x + cosf(a) * d;
        at.y = ctr.y + sinf(a) * d;
        at.z = c.z;
        Vector3 node;
        float nh = 0.f;
        if (roadNode(at, 40.f, &node, &nh) && fabsf(node.z - c.z) < 30.f && spotFree(node, kSpotGap)) {
            pos = node;
            pos.z = surfaceZ(node.x, node.y, node.z);  // v3.1: the real ground + the lift, not the node's z
            heading = nh;
            return true;
        }
    }
    return false;
}

void spawnTrafficBatch(int budget) {
    if (!g_masterOn || !g_trafficOn) return;  // paused or toggled off while this job was queued: spawn nothing
    warmModels();  // v0.3.9: the model preload (one-time; this fiber may WAIT)
    // v0.3.10 diagnostic: the owner's "it says 0 of 150 abandoned traffic, why". This fires whenever a
    // traffic job actually runs, so the log shows the create-system state at that moment — if traffic is
    // 0 and the cap is full, the spawns are waiting on a drowned create system; if the cap has room, the
    // blocker is placement (roadSpot) or the model table, and this line says which.
    static double nextTrafDiag = 0;
    if (g_tNow >= nextTrafDiag) {
        nextTrafDiag = g_tNow + 10.0;
        char msg[128];
        snprintf(msg, sizeof msg,
                 "traffic: %d alive + %d in flight of %d (cap %d active / %d total, max %d active)",
                 (int)g_traf.size(), pendingTraf(), g_trafficCount,
                 activeCreates(), (int)g_pending.size(), kCreateMax);
        dcLog(KEROSENE_LOG_INFO, msg);
    }
    for (int i = 0; i < budget && (int)g_traf.size() + pendingTraf() < 256; ++i) {
        if (!g_masterOn) return;  // v3.1: paused mid-batch
        const Ped p = me();
        if (!exists(p)) return;
        if (ownedVehicles() >= kVehOwnBudget) break;  // v0.3.17: the per-script vehicle-ownership budget (the game refuses past ~98)
        Model* ok[64];
        Model* m = pickFrom(g_civilians, sizeof g_civilians / sizeof g_civilians[0], ok, 64);
        if (!m) {
            queueMsg(KEROSENE_LOG_WARNING, "traffic: no spawnable car model left (each failed 3x)");
            return;
        }
        const Vector3 c = coords(p);
        Vector3 pos{};
        float heading = 0.f;
        if (!roadSpot(c, trafBandLo(), trafBandHi(), pos, heading)) continue;  // a placement problem, not a model problem
        // v3.3: lane-correct placement (owner: "you spawn the traffic in the MIDDLE of the street but
        // the street has a Left and Right part ... right lane should be in same direction all cars and
        // left lane should be in the same direction ... currently they are all in the middle some
        // flipped 180"). The road node is the road's centreline and its heading is the way the road
        // runs there; the node graph carries nodes for BOTH directions, which is why cars stood in the
        // middle facing random ways. The fix: stand every car in the lane to the RIGHT of its own
        // direction of travel (right-hand traffic keeps right), using the same cross-road vector the
        // roadblock row uses — (cos h, sin h). All cars facing the same way now share one side of the
        // road, and the two directions never share a side, so the street reads as real two-way traffic.
        pos.x += cosf(heading) * kLaneOff;
        pos.y += sinf(heading) * kLaneOff;
        heading += rndF(-0.18f, 0.18f);  // a small wobble off the lane: abandoned, not parked in formation
        // v0.3.17: the lane offset moved the car 2 m off the node roadSpot just checked — two cars on
        // adjacent nodes (3.5 m apart minimum) can end up INSIDE each other after the offset when
        // their lanes lean toward each other (opposite directions). Re-check the offset spot; a
        // blocked one is skipped, like any other placement miss.
        if (!spotFree(pos, kSpotGap)) continue;
        // v0.3.9: async issue (see spawnCarBatch) — the collector adopts the car when it lands.
        if (createPipeOk()) {
            if (createCapFull()) break;
            Pending q;
            q.kind = CK_TRAF_FRESH;
            q.model = m;
            q.pos = pos;
            q.heading = heading;
            if (vissue(q)) {
                spotPush(pos);
                continue;
            }
        }
        Vehicle out{};
        if (!spawnVehicleT(m->key, pos, heading, &out)) {
            // v0.3.17: a refusal near the ownership budget is the GAME'S cap, not the model's (v0.3.14 rule).
            if (!g_spawnStalled && ownedVehicles() < kVehOwnBudget - 8 && ++m->fails == 3) queueMsg(KEROSENE_LOG_INFO, "traffic: spawnVehicle refused %s (blacklisted)", m->name);
            continue;
        }
        keepCar(out);  // engine off: abandoned, not driving — full physics, it just never moves itself
        bool fixed = true;
        int burstTyre = -1;
        dressCar(out, &fixed, &burstTyre);  // the Car State setting dresses the traffic cars too
        const int openDoor = openRandomDoor(out);  // and ~15% of them get a door, bonnet or trunk left open
        Traf t;
        t.v = out;
        t.m = m;  // the memory restores this exact model (v2.5)
        t.fixed = fixed;
        t.burstTyre = burstTyre;
        t.openDoor = openDoor;
        g_traf.push_back(t);
        spotPush(pos);  // v3.8: the next placement probe in this batch must see it
    }
}

// Per half-second: recycle cars that fell out of the world or ended up far away (left behind when
// the player moves on, or pushed/dragged away). No task or stuck logic: the cars never move on
// their own. The player's own ride is never touched — hotwire one and drive, it stays yours.
void trafficPass() {
    const Ped p = me();
    if (!exists(p)) return;
    const Vector3 c = coords(p);
    for (size_t i = 0; i < g_traf.size();) {
        Traf& t = g_traf[i];
        bool remove = false;
        if (!exists(t.v)) {
            remove = true;
        } else if (t.v == myVehicle() || t.v == PLAYER::GET_PLAYERS_LAST_VEHICLE()) {
            ++i;  // the player is in it: hands off
            continue;
        } else if (dist(coords(t.v), c) > kTrafCull) {
            remove = true;  // left far behind: with Vehicle Memory on it is remembered and returns
                            // exactly here on the way back (v2.5); otherwise simply recycled
        }
        if (remove) {
            if (exists(t.v) && g_vehMemory && dist(coords(t.v), c) > kTrafCull)
                rememberCar(t.v, t.m, 1, t.fixed, t.burstTyre, t.openDoor);
            deleteEntity(t.v);
            g_traf.erase(g_traf.begin() + (long)i);
        } else {
            ++i;
        }
    }
}

// ---------------------------------------------------------------- police roadblocks
// Roadblocks on the streets, like the police set them up before the city fell — owner: cars and
// props only, NEVER a cop or a ped. Each one: a police car (the g_police table, preset and all)
// angled across the road, a row of 2-3 barriers and 1-3 cones/drums flanking it. No driver, no
// engine, no task: like the abandoned traffic they simply stand there, and full physics stay —
// the player can ram the lot or take the police car's wheel. The props are NOT rotated: this
// build's rotation units are learned at runtime (Kerosene's spooner has to), and a wrong guess
// would tip barriers over — the row spans the road instead. The Car State setting and the 15 %
// open-door rule dress the roadblock cars like every other spawned car. Distant roadblocks are
// recycled.
// the spawn band (owner, 2026-12-18: out of view; v0.3.17: 150..200 -> 180..230, "spawn further away" —
// the enable prefill keeps its close 40..140 m band, the owner's explicit exception).
const float kBlockSpawnLo = 180.f, kBlockSpawnHi = 230.f;
const int kBlockMax = 12;                                 // hard cap, like the other spawners
// v3.3 (owner: "sometimes the car is placed on the concrte barrier/barrels and jump when i come
// close"): how far the police car stands off the barrier line. At 3 m a large military vehicle
// angled 60 deg reached its nose back into the barrier row, rested on it, and the physics solver
// popped it when the game activated the entity near the player. 5.5 m clears the row, the cones and
// the car's own footprint at every angle in the 60..115 deg range. Tunable.
const float kBlockCarOff = 5.5f;

// A prop, kept like every other spawn: mission entity (the game won't clean it up), visible.
// v0.3.21: also a physics object with gravity, so a barrier/cone/barrel that spawns a hair off the
// tarmac (stale node, failed probe) FALLS onto the road when it simulates instead of hovering.
bool placeProp(const Model* m, const Vector3& at, Entity& out) {
    Object o{};
    if (!spawnObjectT(m->key, at, &o)) return false;
    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(o, TRUE, TRUE);
    ENTITY::SET_ENTITY_VISIBLE(o, TRUE);
    ENTITY::SET_ENTITY_DYNAMIC(o, TRUE);
    ENTITY::SET_ENTITY_HAS_GRAVITY(o, TRUE);
    out = o;
    return true;
}
// The spawn-time prop placement: ground-snapped first (leonida's probe) — the road node's z is the
// surface, but a probe keeps the barrier on the tarmac where a node is stale — one call inside a
// job. A RECALLED prop (Vehicle Memory, v2.5) skips the probe: its recorded position is where the
// prop actually stood, ground snap included.
// v0.3.9: the snap is factored out (propSpot) so the async issue path can ground-snap at ISSUE time
// too — the collector adopts a prop exactly where its create was fired, so the snap has to happen
// before the fire, not after.
// v0.3.19 (owner: "some float tiny bit above the road ... spawn them directly without offset"): the
// barrier row used to sit a flat +0.05 m above the probed ground, and a dormant prop spawned far out
// is never simulated down onto the tarmac, so the whole row hovered. Props are placement objects
// (bottom pivot), so the origin now goes exactly ON the collision ground — no lift, no hover. Cars
// keep their kSpawnLift because they are meant to drop and settle; a barrier is not.
void propSpot(const Vector3& at, Vector3& out) {
    out = at;
    float gz;
    // v0.3.21 (owner: "almost ALL concrete barriers are like 1m in the air"): the node's z is a hint,
    // not the tarmac, and the old 3 m sanity band was REJECTING a correct probe whenever the node was
    // stale — leaving the prop at node.z + the car lift (~1 m up), and a dormant prop never falls. Now
    // the probe starts higher (the ground is found even when `at` sits below the road) and uses the same
    // generous 15 m band surfaceZ uses, so a correct probe always wins over a stale node. The second
    // net is gravity + dynamic on the prop itself (placeProp / adoptPropInto): anything still spawned
    // in the air drops onto the tarmac the moment it simulates near the player.
    if (groundZ(at.x, at.y, at.z + 5.f, &gz) && fabsf(gz - at.z) < 15.f) out.z = gz;
}
bool spawnProp(const Model* m, const Vector3& at, Entity& out) {
    Vector3 spot;
    propSpot(at, spot);
    return placeProp(m, spot, out);
}

void spawnBlockBatch(int budget) {
    if (!g_masterOn || !g_blocksOn) return;  // paused or toggled off while this job was queued: build nothing
    static bool barWarned = false;
    warmModels();  // v0.3.9: the model preload (one-time; this fiber may WAIT)
    for (int i = 0; i < budget && (int)g_blocks.size() < kBlockMax; ++i) {
        if (!g_masterOn) return;  // v3.1: paused mid-batch
        const Ped p = me();
        if (!exists(p)) return;
        // v0.3.17: the per-script vehicle-ownership budget — a roadblock's car is a vehicle create the
        // game refuses past ~98 owned, so while at the budget build nothing (a car-less barrier row is
        // not worth a block slot). The in-flight roadblock cars already count via g_pending.
        if (ownedVehicles() >= kVehOwnBudget) break;
        const Vector3 c = coords(p);
        Vector3 pos{};
        float heading = 0.f;
        if (!roadSpot(c, g_prefill ? 40.f : kBlockSpawnLo, g_prefill ? 140.f : kBlockSpawnHi, pos,
                      heading))
            continue;  // no road node: skip (v3.8: the enable prefill builds them close, 40..140 m)
        if (!blockFree(pos)) continue;  // v2.9: too close to another roadblock (live or remembered)
        // GTA VI heading convention (Kerosene's ADDONS.md): facing h, ahead is (-sin h, cos h);
        // across the road is (cos h, sin h).
        const float ux = -sinf(heading), uy = cosf(heading);
        const float wx = cosf(heading), wy = sinf(heading);
        // v0.3.9: the async issue path. A roadblock is built across several creates (the car, then
        // its row); each one is fired and pinned in a single frame and the collector adopts the
        // parts as they land. The block record is pushed at ISSUE time (it always was, v3.2) so the
        // parts land in a record that exists and the spot is reserved; an empty record whose creates
        // were refused is grace-erased by blockPass. `pipe` is false on a build the pipeline does
        // not know (or a broken token/pin) — then the old synchronous spawns below run instead.
        const bool pipe = createPipeOk() && !createCapFull();
        bool issuedAny = false;  // v0.3.9: did any part of THIS block go through the pipeline?
        Block b{};
        b.car = Entity{};
        b.nProps = 0;
        b.tag = ++g_tagSeq;  // v3.8: the spot cache uses this so the block's own row/cones never
                             // reject each other while every OTHER block still blocks them
        b.bornAt = g_tNow;  // v0.3.9: the grace clock for an empty record (blockPass)
        g_blocks.push_back(b);  // v3.2: track the block from the START. It used to be pushed only at
                                // the bottom of the iteration, so a fault (the access violation in the
                                // owner's log) mid-build skipped that push and orphaned the car and the
                                // props already spawned — nothing in any list, so nothing ever deleted
                                // them ("the roadblocks and props stay"). Now every spawn below is
                                // recorded into the block the moment it lands, so clearBlocks and the
                                // restore window's net always find them.
        // v3.8: the block is written through its INDEX, bounds-checked before every write group.
        // g_blocks.back() was a time bomb: a menu clear could empty the vector while this job waited
        // inside a ViceHook spawn task, and back() on an empty vector is the access violation the
        // owner's log caught twice ("faulted in job"). The JobGuard above is what keeps clears away;
        // these checks are the belt to that braces.
        const size_t bi = g_blocks.size() - 1;
        const int btag = g_blocks[bi].tag;
        // The police car, on the road kBlockCarOff from the barrier line, angled across it (v3.3:
        // 5.5 m, was 3 — close enough that a big vehicle's nose could rest on the barriers and jump).
        Model* ok[64];
        Model* m = pickFrom(g_police, sizeof g_police / sizeof g_police[0], ok, 64);
        g_blocks[bi].m = m;  // the memory restores this exact model (v2.5) — null when none is spawnable
        if (m) {
            Vehicle out{};
            // v3.3: the car stands kBlockCarOff off the node now, so take its height from the real
            // ground AT THE CAR (the same probe the recall path uses), not the node's — a stale node
            // height there would float or sink the car where it used to be fine at 3 m.
            const float cpx = pos.x + ux * kBlockCarOff, cpy = pos.y + uy * kBlockCarOff;
            const Vector3 cp{cpx, cpy, surfaceZ(cpx, cpy, pos.z - kSpawnLift)};
            const float ch = heading + (rnd() & 1 ? 1.f : -1.f) * rndF(1.05f, 2.0f);  // 60..115 degrees off the lane
            // v2.7: the car stands off the node, so the node check in roadSpot is not enough —
            // if another car (or a memory) holds the car's own spot, build the block car-less
            // (the barrier row still goes down, exactly like a roadblock whose car was destroyed).
            // An occupied spot is NOT a model failure: the model is not counted against it.
            if (!spotFree(cp, kSpotGap)) {
                // car-less block: the tracked car stays invalid, the props below still go down
            } else if (pipe) {
                Pending q;
                q.kind = CK_BLK_FRESH_CAR;
                q.model = m;
                q.pos = cp;
                q.heading = ch;
                q.blockTag = btag;
                if (vissue(q)) {
                    issuedAny = true;
                    spotPush(cp, false, btag);  // v3.8: the next probe in this batch must see it
                } else {
                    // the issue failed: the synchronous spawn below is this block's fallback
                    if (spawnVehicleT(m->key, cp, ch, &out)) {
                        keepCar(out);  // engine off, mission entity: no driver, never moves itself
                        applyPolicePreset(m, out);
                        bool fixed = true;
                        int burstTyre = -1;
                        dressCar(out, &fixed, &burstTyre);  // the Car State setting dresses the roadblock cars too
                        g_blocks[bi].car = out;
                        g_blocks[bi].fixed = fixed;
                        g_blocks[bi].burstTyre = burstTyre;
                        g_blocks[bi].openDoor = openRandomDoor(out);  // the 15 % open-door rule covers every spawned car
                        spotPush(cp, false, btag);
                    } else if (!g_spawnStalled && ownedVehicles() < kVehOwnBudget - 8 && ++m->fails == 3) {
                        queueMsg(KEROSENE_LOG_INFO, "roadblock: spawnVehicle refused %s (blacklisted)", m->name);
                    }
                }
            } else if (spawnVehicleT(m->key, cp, ch, &out)) {
                keepCar(out);  // engine off, mission entity: no driver, never moves itself
                applyPolicePreset(m, out);
                bool fixed = true;
                int burstTyre = -1;
                dressCar(out, &fixed, &burstTyre);  // the Car State setting dresses the roadblock cars too
                g_blocks[bi].car = out;
                g_blocks[bi].fixed = fixed;
                g_blocks[bi].burstTyre = burstTyre;
                g_blocks[bi].openDoor = openRandomDoor(out);  // the 15 % open-door rule covers every spawned car
                spotPush(cp, false, btag);           // v3.8: the next probe in this batch must see it
            } else if (!g_spawnStalled && ownedVehicles() < kVehOwnBudget - 8 && ++m->fails == 3) {
                queueMsg(KEROSENE_LOG_INFO, "roadblock: spawnVehicle refused %s (blacklisted)", m->name);
            }
        }
        // The barrier row: 2-3 barriers across the road, then cones/drums flanking it.
        Model* pok[64];
        const int nBar = rndInt(2, 3);
        for (int k = 0; k < nBar && g_blocks[bi].nProps < 6; ++k) {
            Model* bm = pickFrom(g_barriers, sizeof g_barriers / sizeof g_barriers[0], pok, 64);
            if (!bm) {
                if (!barWarned) {
                    barWarned = true;
                    queueMsg(KEROSENE_LOG_WARNING, "roadblock: no spawnable barrier model left (each failed 3x)");
                }
                break;
            }
            const float off = (k - (nBar - 1) * 0.5f) * 2.7f;  // the row spans the road
            // v2.9: the prop must not land inside a live car — the roadblock car itself stands 3 m
            // ahead of the line, but a fresh traffic/parked car can take the spot between here and
            // the car, and a barrier spawning through it looks broken. Skip that one barrier.
            Vector3 ppos{};
            const Vector3 want{pos.x + wx * off, pos.y + wy * off, pos.z};
            propSpot(want, ppos);  // v0.3.9: snap at issue time (the collector adopts where fired)
            if (!spotFree(ppos, kPropGap, -1, &g_blocks[bi])) continue;  // v3.2: this block's own row does not block itself
            Entity pe{};
            if (pipe) {
                Pending q;
                q.kind = CK_BLK_FRESH_PROP;
                q.model = bm;
                q.pos = ppos;
                q.blockTag = btag;
                if (vissue(q)) {
                    issuedAny = true;
                    spotPush(ppos, true, btag);  // v3.8: keep the occupancy cache current mid-build
                    continue;
                }
            }
            if (spawnProp(bm, ppos, pe)) {
                g_blocks[bi].props[g_blocks[bi].nProps] = pe;
                g_blocks[bi].pmodel[g_blocks[bi].nProps] = bm;  // the memory restores each prop by its own model (v2.5)
                ++g_blocks[bi].nProps;
                spotPush(ppos, true, btag);  // v3.8: keep the occupancy cache current mid-build
            } else if (!g_spawnStalled && ++bm->fails == 3) {
                queueMsg(KEROSENE_LOG_INFO, "roadblock: spawnObject refused %s (blacklisted)", bm->name);
            }
        }
        const int nCone = rndInt(1, 3);
        for (int k = 0; k < nCone && g_blocks[bi].nProps < 6; ++k) {
            Model* cm = pickFrom(g_coneProps, sizeof g_coneProps / sizeof g_coneProps[0], pok, 64);
            if (!cm) break;
            const float side = (k & 1) ? 3.6f : -3.6f;  // flanking the row, ahead and behind
            Entity pe{};
            Vector3 at{};
            propSpot(Vector3{pos.x + wx * side + ux * rndF(-2.f, 3.f), pos.y + wy * side + uy * rndF(-2.f, 3.f), pos.z}, at);
            if (!spotFree(at, kPropGap, -1, &g_blocks[bi])) continue;  // v2.9: never through a live car; v3.2: not this block's own row
            if (pipe) {
                Pending q;
                q.kind = CK_BLK_FRESH_PROP;
                q.model = cm;
                q.pos = at;
                q.blockTag = btag;
                if (vissue(q)) {
                    issuedAny = true;
                    spotPush(at, true, btag);  // v3.8
                    continue;
                }
            }
            if (spawnProp(cm, at, pe)) {
                g_blocks[bi].props[g_blocks[bi].nProps] = pe;
                g_blocks[bi].pmodel[g_blocks[bi].nProps] = cm;  // the memory restores each prop by its own model (v2.5)
                ++g_blocks[bi].nProps;
                spotPush(at, true, btag);  // v3.8
            } else if (!g_spawnStalled && ++cm->fails == 3) {
                queueMsg(KEROSENE_LOG_INFO, "roadblock: spawnObject refused %s (blacklisted)", cm->name);
            }
        }
        // v0.3.9: an empty block is only erased at once when NOTHING was issued through the pipeline
        // (a fully synchronous build that produced nothing). An async build's parts are still in
        // flight — the record stays and blockPass grace-erases it if every create is refused.
        if (!issuedAny && !g_blocks[bi].car.valid() && g_blocks[bi].nProps == 0)
            g_blocks.erase(g_blocks.end() - 1);  // nothing built: do not keep an empty record
    }
}

// v0.3.22 (owner: "its still spawning sometimes in the AIR"): a prop whose ground probe failed at
// issue time — the collision is not loaded 150-230 m out — spawns at the road node's z, about a
// metre above the tarmac, and a dormant prop never simulates down onto it (the v0.3.21 gravity only
// helps once the game simulates the prop, which it does not do for a far dormant one). Once the
// player is close enough for the probe to succeed, such a prop is snapped onto the road. Only props
// of a block whose CAR is near the player are probed (a live car near the player means the collision
// there is loaded, so the probe is trustworthy); down-only with a 0.45 m threshold, so a prop already
// on the road, or left lying (its pivot on the ground), is never touched. The snap is a plain
// coordinate write (the GravityGun hold's proven shape) + a velocity zero; the prop's gravity keeps
// it there. Fail-safe throughout: a failed probe or a missing car/prop simply skips.
void settleBlockProps(const Block& b, const Vector3& c) {
    if (!b.car.valid() || !exists(b.car) || dist(coords(b.car), c) > 80.f) return;
    for (int k = 0; k < b.nProps; ++k) {
        if (!exists(b.props[k])) continue;
        const Vector3 pc = coords(b.props[k]);
        if (dist(pc, c) > 60.f) continue;
        float gz;
        if (!groundZ(pc.x, pc.y, pc.z + 5.f, &gz)) continue;  // no collision loaded here yet
        if (pc.z - gz <= 0.45f) continue;                     // on the road (or lying) already
        ENTITY::SET_ENTITY_COORDS_NO_OFFSET(b.props[k], Vector3{pc.x, pc.y, gz}, FALSE, FALSE, FALSE, 0.0f);
        ENTITY::SET_ENTITY_VELOCITY(b.props[k], Vector3{});
    }
}

// Every half-second: recycle whole roadblocks that fell out of the world or were left far behind
// (the player moved on). Props whose car was destroyed stay as debris until they too are far
// away. A roadblock the player is sitting in is never touched. With Vehicle Memory on (v2.5), a
// culled roadblock is remembered as it stands and rebuilt at its exact spot when the player
// comes back.
void blockPass() {
    const Ped p = me();
    if (!exists(p)) return;
    const Vector3 c = coords(p);
    for (size_t i = 0; i < g_blocks.size();) {
        Block& b = g_blocks[i];
        // v0.3.9: an empty block record (no car, no props) whose creates were all refused — or that
        // was issued but every part failed — is erased once its grace window passes. The grace keeps
        // a record whose async parts are still in flight from being erased before they land (a late
        // part re-creates the record through blockEnsure anyway). A fully synchronous empty build is
        // erased at once by spawnBlockBatch itself, so this only ever catches async leftovers.
        if (!b.car.valid() && b.nProps == 0 && g_tNow - b.bornAt > kBlockGrace) {
            g_blocks.erase(g_blocks.begin() + (long)i);
            continue;
        }
        bool remove = false;
        bool remember = false;
        if (b.car.valid() && (b.car == myVehicle() || b.car == PLAYER::GET_PLAYERS_LAST_VEHICLE())) {
            ++i;  // the player is in it: hands off
            continue;
        }
        if (!exists(b.car)) {
            // Car gone (destroyed, or never spawned): the props are debris. One prop blown up or
            // left far behind takes the whole row with it — remembered as one debris record when
            // Vehicle Memory is on (v2.5), so the row returns where it stood.
            for (int k = 0; k < b.nProps && !remove; ++k)
                remove = !exists(b.props[k]) || dist(coords(b.props[k]), c) > kBlockCull;
            if (remove) remember = true;
        } else if (dist(coords(b.car), c) > kBlockCull) {
            remove = true;      // left far behind: the whole roadblock goes
            remember = true;    // ... and comes back exactly here on the way back (v2.5)
        }
        if (remove) {
            if (remember && g_vehMemory) rememberBlock(b);
            if (exists(b.car)) deleteEntity(b.car);
            for (int k = 0; k < b.nProps; ++k)
                if (exists(b.props[k])) deleteEntity(b.props[k]);
            g_blocks.erase(g_blocks.begin() + (long)i);
        } else {
            settleBlockProps(b, c);  // v0.3.22: snap any prop that spawned in the air down onto the road
            ++i;
        }
    }
}
// Rebuilds a recalled roadblock: the police car (when the record kept one) at its exact spot and
// heading, then every prop at the exact position it actually stood. Returns false when nothing at
// all spawned — the caller then forgets the record instead of retrying forever.
bool recallBlock(const VRec& r) {
    Block b{};  // v0.3.22: value-init — `Block b;` left nProps/car indeterminate (the AV root cause)
    bool any = false;
    if (r.m) {
        Vehicle out{};
        const Vector3 at{r.pos.x, r.pos.y, surfaceZ(r.pos.x, r.pos.y, r.pos.z)};  // v3.1: the lift
        if (spawnVehicleT(r.m->key, at, r.heading, &out)) {
            keepCar(out);
            applyPolicePreset(r.m, out);
            restoreDress(out, r.fixed, r.burstTyre);
            if (r.openDoor >= 0) VEHICLE::SET_VEHICLE_DOOR_OPEN(out, r.openDoor, FALSE, TRUE);
            b.car = out;
            b.m = r.m;
            b.fixed = r.fixed;
            b.burstTyre = r.burstTyre;
            b.openDoor = r.openDoor;
            any = true;
        } else if (!g_spawnStalled && ownedVehicles() < kVehOwnBudget - 8 && ++r.m->fails == 3) {
            queueMsg(KEROSENE_LOG_INFO, "roadblock recall: spawnVehicle refused %s (blacklisted)", r.m->name);
        }
    }
    for (int k = 0; k < r.nProps; ++k) {
        Entity pe{};
        if (placeProp(r.propModel[k], r.propPos[k], pe)) {
            ENTITY::SET_ENTITY_ROTATION(pe, r.propRot[k], 2, TRUE);  // v0.3.19: the exact saved rotation
            b.props[b.nProps] = pe;
            b.pmodel[b.nProps] = r.propModel[k];
            ++b.nProps;
            any = true;
        } else if (!g_spawnStalled && ++r.propModel[k]->fails == 3) {
            queueMsg(KEROSENE_LOG_INFO, "roadblock recall: spawnObject refused %s (blacklisted)", r.propModel[k]->name);
        }
    }
    if (any) g_blocks.push_back(b);
    return any;
}
// Rebuilds a recalled car — parked (kind 0, police preset when its model carries one) or abandoned
// traffic (kind 1) — at its exact spot, heading, model and dress state. Returns false when the
// spawn failed; the caller then forgets the record instead of retrying forever.
bool recallCar(const VRec& r) {
    Vehicle out{};
    // v3.1: a hair above the recorded surface, exactly like a fresh spawn — the record is where the
    // car settled, so the lift only means it falls back into the same spot, never clipping it.
    const Vector3 at{r.pos.x, r.pos.y, surfaceZ(r.pos.x, r.pos.y, r.pos.z)};
    if (!spawnVehicleT(r.m->key, at, r.heading, &out)) {
        // v0.3.17: a refusal near the ownership budget is the GAME'S cap, not the model's (v0.3.14 rule)
        if (!g_spawnStalled && ownedVehicles() < kVehOwnBudget - 8 && ++r.m->fails == 3)
            queueMsg(KEROSENE_LOG_INFO, "vehicle recall: spawnVehicle refused %s (blacklisted)", r.m->name);
        return false;
    }
    keepCar(out);  // engine off, mission entity — exactly like a fresh spawn
    if (r.kind == 0) applyPolicePreset(r.m, out);
    restoreDress(out, r.fixed, r.burstTyre);
    if (r.openDoor >= 0) VEHICLE::SET_VEHICLE_DOOR_OPEN(out, r.openDoor, FALSE, TRUE);
    if (r.kind == 0) {
        Car c;
        c.v = out;
        c.police = r.m->preset != 0;
        c.m = r.m;
        c.fixed = r.fixed;
        c.burstTyre = r.burstTyre;
        c.openDoor = r.openDoor;
        g_cars.push_back(c);
    } else {
        Traf t;
        t.v = out;
        t.m = r.m;
        t.fixed = r.fixed;
        t.burstTyre = r.burstTyre;
        t.openDoor = r.openDoor;
        g_traf.push_back(t);
    }
    return true;
}

// ---------------------------------------------------------------- zombies
// Weighted pick over the three zombie models — the rate settings are RELATIVE weights, normalized here
// by picking inside their sum (default 50/50/5, the fat ag_beuz_m_01 rarest). Because the roll is
// rndInt(0, total-1) over the summed weights, the rates never have to add up to 100: 50/50/5 rolls as
// ~48/48/5%, 70/80/30 as ~39/44/17% — the owner's "internal recalc and output 100%" is this sum.
// Models the game refused 3x are skipped (their weight drops out of the total); with every rate at zero
// the pick falls back to uniform over the models it still accepts.
ZModel* pickZom() {
    int total = 0;
    for (int i = 0; i < 3; ++i)
        if (g_zombieModels[i].fails < 3) total += g_zomRate[i];
    if (total <= 0) {
        ZModel* ok[3];
        int n = 0;
        for (int i = 0; i < 3; ++i)
            if (g_zombieModels[i].fails < 3) ok[n++] = &g_zombieModels[i];
        return n ? ok[rndInt(0, n - 1)] : nullptr;
    }
    int r = rndInt(0, total - 1);
    for (int i = 0; i < 3; ++i) {
        if (g_zombieModels[i].fails >= 3) continue;
        r -= g_zomRate[i];
        if (r < 0) return &g_zombieModels[i];
    }
    return nullptr;  // cannot happen: total > 0 means some model matched
}

void keepZom(Ped& z) {
    ENTITY::SET_ENTITY_VISIBLE(z, TRUE);
    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(z, TRUE, TRUE);
    PED::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS(z, TRUE);
    PED::SET_PED_KEEP_TASK(z, TRUE);
    // leonida's setupZombie: they fight to the death, never flee, and small impacts don't drop them.
    PED::SET_PED_COMBAT_ATTRIBUTES(z, 7, TRUE);   // AlwaysFight
    PED::SET_PED_COMBAT_ATTRIBUTES(z, 23, TRUE);  // CanFightArmedPedsWhenNotArmed
    PED::SET_PED_COMBAT_ATTRIBUTES(z, 43, TRUE);  // DisableFleeFromCombat
    PED::SET_PED_COMBAT_ATTRIBUTES(z, 8, FALSE);  // AlwaysFlee
    PED::SET_PED_FLEE_ATTRIBUTES(z, 0, FALSE);
    PED::SET_PED_CAN_RAGDOLL(z, FALSE);
    PED::SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT(z, FALSE);
    PED::SET_RAGDOLL_BLOCKING_FLAGS(z, 0x7FFFFFFF);
    PED::DISABLE_PED_INJURED_ON_GROUND_BEHAVIOUR(z);
}

void zombieTask(Zom& z) {
    const Ped p = me();
    const float pace = kZombieSpeeds[g_zombieSpeed];
    if (z.state == 2 && exists(p)) {
        // Attack (leonida: TASK_COMBAT_PED at the player). Re-issued only when it has stopped
        // fighting: leonida (zombie.cpp) and Kerosene's Zombie Mode (sandbox.cpp) both guard with
        // IS_PED_IN_COMBAT — re-issuing mid-attack restarts the attack anim every couple of seconds.
        PED::SET_PED_MOVE_RATE_OVERRIDE(z.p, pace);
        if (!PED::IS_PED_IN_COMBAT(z.p, p)) TASK::TASK_COMBAT_PED(z.p, p, 0, 0, 0, 0);
    } else if (z.state == 1) {
        // Run towards the noise (Kerosene lab.cpp's verified argument pattern).
        PED::SET_PED_MOVE_RATE_OVERRIDE(z.p, 1.35f);
        TASK::TASK_GO_TO_COORD_ANY_MEANS(z.p, z.noisePos, 1.4f, Entity{}, FALSE, 0, -1.0f);
    } else {
        // Wander (Kerosene npc.cpp's verified call), at the configured pace.
        PED::SET_PED_MOVE_RATE_OVERRIDE(z.p, pace);
        TASK::TASK_WANDER_STANDARD(z.p, 10.f, 10);
    }
}

// Living zombies only: the bodies of the killed stay on the ground and must not
// count against the spawn caps or the wander target.
int aliveZoms() {
    int n = 0;
    for (const Zom& z : g_zoms)
        if (!z.dead && exists(z.p)) ++n;
    return n;
}

// v0.3.14: the peds this script currently OWNS — living + corpses + creates still in flight. The game
// stops one script at the peds it owns as mission entities (~120 documented, ~143-148 observed on the
// owner's build), so every zombie spawn path keeps this at or below kPedOwnBudget. In-flight creates
// count because they become owned peds the moment they land. Pure list arithmetic (no natives) — safe
// on the hot path; the spawn jobs are paced, so the O(g_zoms + g_pending) scan is negligible.
int ownedPeds() {
    return aliveZoms() + g_zomsDown + pendingZoms();
}

void spawnZomBatch(int budget) {
    if (!g_masterOn || !g_zombiesOn) return;  // paused or toggled off while this job was queued: spawn nothing
    warmModels();  // v0.3.9: the model preload (one-time; this fiber may WAIT)
    int alive = aliveZoms();   // bodies of the killed don't count against the caps
    int misses = 0;            // consecutive spots that could not be ground-snapped
    for (int i = 0; i < budget && alive < kZomHardCap && ownedPeds() < kPedOwnBudget;) {  // v0.3.14: the per-script ped-ownership budget
        if (!g_masterOn) return;  // v3.1: paused mid-batch
        // v0.3.9: the create system is busy — stop this batch (the collector reaps soon and the next
        // job tops up). Checked HERE, at the outer loop, so it cannot spin: the inner crowd loop
        // breaks out of the outer one via this gate, never leaving `i` un-advanced in a tight loop.
        if (createPipeOk() && createCapFull()) break;
        const Ped p = me();
        if (!exists(p)) return;
        const Vector3 c = coords(p);
        bool placed = false;
        Vector3 spot{};
        for (int tries = 0; tries < 12 && !placed; ++tries) {
            float shift = 0.f;
            const float a = ringAngle(shift);  // v0.3.11: biased ahead; v0.3.18: + speed-scaled forward shift
            // v3.8: the enable prefill spreads the dead over the whole 30..250 m neighbourhood; the
            // steady ring afterwards is the ~100-150 m ring (owner, 2026-12-20: "it says 40 but i cant
            // see them ... it should SPAWN 100M AWAY"). v0.3.13: was the 230..270 m circle (v3.3) — out
            // there the ped models never streamed while driving (the peds counted but stayed invisible)
            // and the creates stalled; 100..150 m is far enough that nothing pops in at your feet (the
            // forward ring bias keeps them ahead) yet close enough to actually load and be seen.
            const float d = g_prefill ? rndF(30.f, 250.f)
                                      : rndF(100.f, 150.f);  // the ~100-150 m ring (owner, 2026-12-20)
            const Vector3 ctr = ringCenter(c, shift);  // v0.3.18: ring centre shifted forward while moving
            const float x = ctr.x + cosf(a) * d, y = ctr.y + sinf(a) * d;
            float gz;
            // v0.3.15: reject water — the same check zomSpot has (discovery/regrowth/enable-fill). This
            // refiller had its own inline ring and was missing it, so the steady top-up spawned zombies
            // into the harbour/sea (owner, 2026-12-20: "MAKE DURE THEY DO NOT SPAWN IN WATER").
            if (groundZ(x, y, c.z + 15.f, &gz) && fabsf(gz - c.z) < 8.f && !inWater(x, y, gz)) {
                spot.x = x; spot.y = y; spot.z = gz + 0.2f;
                placed = true;
            }
        }
        if (!placed) {
            if (++misses >= 10) return;  // the ground probe keeps failing: stop this batch
            continue;
        }
        misses = 0;
        // A crowd, not a lone zombie: 1..7 of them gather at this one spot — the first on it, the
        // rest fanned out a few metres around, each ground-snapped. Dead congregate where they fell.
        const int crowd = rndInt(1, 7);
        for (int j = 0; j < crowd && i < budget && alive < kZomHardCap && ownedPeds() < kPedOwnBudget; ++j, ++i) {  // v0.3.14: ped-ownership budget
            if (!g_masterOn) return;  // v3.1: paused mid-crowd
            ZModel* m = pickZom();
            if (!m) {
                queueMsg(KEROSENE_LOG_WARNING, "no spawnable zombie model left");
                return;
            }
            Vector3 pos = spot;
            if (j > 0) {
                const float a = rndF(0.f, 6.2831853f);
                const float d = rndF(0.8f, 3.f);
                const float x = spot.x + cosf(a) * d, y = spot.y + sinf(a) * d;
                float gz;
                if (groundZ(x, y, spot.z + 15.f, &gz) && fabsf(gz - (spot.z - 0.2f)) < 4.f) {
                    pos.x = x; pos.y = y; pos.z = gz + 0.2f;
                }
            }
            const float heading = atan2f(-(c.x - pos.x), c.y - pos.y);  // face the player (leonida)
            // v0.3.9: async issue — the create task streams the ped and the collector's adoptZom runs
            // keepZom + the wander task when it lands. `alive` counts in-flight creates too, so the
            // hard cap is never exceeded by what has been asked for but not yet built.
            if (createPipeOk()) {
                Pending q;
                q.kind = CK_ZOM_FRESH;
                q.model = reinterpret_cast<Model*>(m);  // a ZModel* rides in the Model* field (see failsOf)
                q.pos = pos;
                q.heading = heading;
                q.noise = c;  // the player's spot at issue time (a state-0 wanderer, as any fresh zombie)
                if (vissue(q)) { ++alive; continue; }
                // the issue failed: the synchronous spawn below is this zombie's fallback
            }
            Ped out{};
            if (!spawnPedT(m->key, pos, heading, &out)) {
                // v0.3.14: a refusal while the script is near its ped-ownership budget is the GAME'S cap,
                // not the model's — counting it is what blacklisted all three zombie models on the owner's
                // 0.3.13 session. Only a genuine model failure (owned peds still below the budget) counts.
                if (!g_spawnStalled && ownedPeds() < kPedOwnBudget - 8 && ++m->fails == 3) queueMsg(KEROSENE_LOG_INFO, "spawnPed refused %s (blacklisted)", m->name);
                continue;
            }
            keepZom(out);
            Zom z;
            z.p = out;
            z.m = m;  // remembered for its record if it ever sleeps far away (v2.4)
            z.state = 0;
            z.dead = false;
            z.nextTask = g_tNow + rndF(0.5, 2.0);
            z.noisePos = c;
            zombieTask(z);
            g_zoms.push_back(z);
            ++alive;
        }
    }
}

// ---------------------------------------------------------------- dynamic waves
// Noise calls the dead (v0.3.15+: a gunshot, the horn, engine noise while driving, or a zombie spotting
// the player): more zombies spawn out of sight — 55..110 m out and mostly behind the player — and run at
// the noise. The GLOBAL cooldown keeps waves from piling up on top of each other whatever the source.
// v0.3.16: the waves are SILENT — the "the dead are coming" corner notify was removed (owner).
int g_waveBudget = 0;
bool g_waveJobPending = false;
Vector3 g_waveNoise{};
double g_nextWave = 0;

// v3.0: job-fault watchdog. A job whose body faults never reaches its "pending = false" line —
// the owner's log (2026-12-18) recorded "addon local.deadcity faulted in job (access violation)",
// and from that moment that spawn kind would have been dead for the rest of the session. Every
// post records its time; the tick clears any flag whose job has been pending longer than
// kJobStale. A job that legitimately runs that long is rare, and a duplicate post is harmless
// (the batches are count-gated). Declared here (above maybeWave, the first poster).
const double kJobStale = 90.0;
double g_carJobAt = 0, g_trafJobAt = 0, g_blkJobAt = 0, g_zomJobAt = 0,
       g_waveJobAt = 0, g_vehRecallJobAt = 0, g_recallJobAt = 0;

void spawnWaveBatch(int budget) {
    if (!g_masterOn || !g_wavesOn) return;  // paused or toggled off while this job was queued: spawn nothing
    warmModels();  // v0.3.9: the model preload (one-time; this fiber may WAIT)
    int spawned = 0;
    int alive = aliveZoms();  // bodies of the killed don't count against the caps
    int misses = 0;
    for (int i = 0; i < budget && alive < kZomHardCap && ownedPeds() < kPedOwnBudget;) {  // v0.3.14: the per-script ped-ownership budget
        if (!g_masterOn) return;  // v3.1: paused mid-batch
        if (createPipeOk() && createCapFull()) break;  // v0.3.9: create system busy
        const Ped p = me();
        if (!exists(p)) return;
        const Vector3 c = coords(p);
        const float h = ENTITY::GET_ENTITY_HEADING(p);
        bool placed = false;
        Vector3 spot{};
        for (int tries = 0; tries < 12 && !placed; ++tries) {
            // Out of sight where we can: half of them behind the player (heading 0 is north and +90 degrees is
            // west, so behind is h - 90 degrees, leonida's facing formula run backwards), the rest anywhere on
            // the ring; always 55..110 m out and ground-snapped.
            const float a = (rnd() & 1) ? h - 1.5707963f + rndF(-0.8f, 0.8f)
                                        : rndF(0.f, 6.2831853f);
            const float d = rndF(55.f, 110.f);
            const float x = c.x + cosf(a) * d, y = c.y + sinf(a) * d;
            float gz;
            if (groundZ(x, y, c.z + 15.f, &gz) && fabsf(gz - c.z) < 10.f) {
                spot.x = x; spot.y = y; spot.z = gz + 0.2f;
                placed = true;
            }
        }
        if (!placed) {
            if (++misses >= 10) break;  // the ground probe keeps failing: stop this wave
            continue;
        }
        misses = 0;
        // Waves arrive in knots, not a scattered line: 1..7 of the dead gather at each spot.
        const int crowd = rndInt(1, 7);
        for (int j = 0; j < crowd && i < budget && alive < kZomHardCap && ownedPeds() < kPedOwnBudget; ++j, ++i) {  // v0.3.14: ped-ownership budget
            if (!g_masterOn) return;  // v3.1: paused mid-crowd
            ZModel* m = pickZom();
            if (!m) {
                queueMsg(KEROSENE_LOG_WARNING, "waves: no spawnable zombie model left");
                return;
            }
            Vector3 pos = spot;
            if (j > 0) {
                const float a = rndF(0.f, 6.2831853f);
                const float d = rndF(0.8f, 3.f);
                const float x = spot.x + cosf(a) * d, y = spot.y + sinf(a) * d;
                float gz;
                if (groundZ(x, y, spot.z + 15.f, &gz) && fabsf(gz - (spot.z - 0.2f)) < 4.f) {
                    pos.x = x; pos.y = y; pos.z = gz + 0.2f;
                }
            }
            const float heading = atan2f(-(g_waveNoise.x - pos.x), g_waveNoise.y - pos.y);  // face the noise (leonida)
            // v0.3.9: async issue — the collector's adoptZom(state 1) runs keepZom + the chase task
            // when it lands. `alive` counts in-flight creates too, so the hard cap is never exceeded.
            if (createPipeOk()) {
                Pending q;
                q.kind = CK_ZOM_WAVE;
                q.model = reinterpret_cast<Model*>(m);  // a ZModel* rides in the Model* field (see failsOf)
                q.pos = pos;
                q.heading = heading;
                q.noise = g_waveNoise;  // the collector's adoptZom sets noisePos from this
                if (vissue(q)) { ++spawned; ++alive; continue; }
                // the issue failed: the synchronous spawn below is this zombie's fallback
            }
            Ped out{};
            if (!spawnPedT(m->key, pos, heading, &out)) {
                // v0.3.14: a refusal near the ped-ownership budget is the GAME'S cap, not the model's —
                // counting it blacklisted all three zombie models on the owner's 0.3.13 session.
                if (!g_spawnStalled && ownedPeds() < kPedOwnBudget - 8 && ++m->fails == 3) queueMsg(KEROSENE_LOG_INFO, "waves: spawnPed refused %s (blacklisted)", m->name);
                continue;
            }
            keepZom(out);
            Zom z;
            z.p = out;
            z.m = m;  // remembered for its record if it ever sleeps far away (v2.4)
            z.state = 1;  // straight at the noise; the state machine turns it into an attack up close
            z.noisePos = g_waveNoise;
            z.nextTask = g_tNow + rndF(0.5, 2.0);
            z.dead = false;
            zombieTask(z);
            g_zoms.push_back(z);
            ++spawned;
            ++alive;
        }
    }
    if (spawned) queueMsg(KEROSENE_LOG_INFO, "wave: %d zombies running towards the noise", spawned);
}

// Every job announces itself to the tick with JobGuard (v3.8, see its definition): the tick's prune /
// cull / recall / clear housekeeping keeps off the lists while a job waits inside a spawn task. The
// recall jobs also report whether they brought anything back — a job that recalled nothing must not be
// reposted four times a second (the old spin: 200 records in range, all blocked by the out-of-sight
// gate, one full scan + one wasted job every 0.25 s).
int g_recallMade = 0, g_vehRecallMade = 0;
void waveJobFn(void*) { JobGuard guard; spawnWaveBatch(g_waveBudget); g_waveJobPending = false; }

// Called on the UI fiber (a shot, or a zombie spotting the player): posts the wave job when one is due.
void maybeWave(const Vector3& noise) {
    if (!g_wavesOn || g_tNow < g_nextWave || g_waveJobPending) return;
    g_waveNoise = noise;
    g_waveBudget = g_waveSize;
    if (postJob("Dead City: wave", waveJobFn)) {
        g_waveJobPending = true;
        g_waveJobAt = g_tNow;
        g_nextWave = g_tNow + (double)g_waveCooldown;
        // v0.3.16: the "the dead are coming" corner notify is REMOVED (owner: "remove the message
        // fully") — waves still spawn and run at the noise, they just announce themselves silently.
    } else {
        g_nextWave = g_tNow + 3.0;  // the job queue is full: try again shortly
    }
}

// ---------------------------------------------------------------- jobs (one pending batch per manager)
bool g_carJobPending = false, g_trafficJobPending = false, g_blockJobPending = false, g_zomJobPending = false;
int g_carBudget = 0, g_trafficBudget = 0, g_blockBudget = 0, g_zomBudget = 0;
void carJobFn(void*) { JobGuard guard; spawnCarBatch(g_carBudget); g_carJobPending = false; }
void trafficJobFn(void*) { JobGuard guard; spawnTrafficBatch(g_trafficBudget); g_trafficJobPending = false; }
void blockJobFn(void*) { JobGuard guard; spawnBlockBatch(g_blockBudget); g_blockJobPending = false; }
void zomJobFn(void*) { JobGuard guard; spawnZomBatch(g_zomBudget); g_zomJobPending = false; }

// ---------------------------------------------------------------- per-frame logic
double g_lastShot = -100;
void shotCheck() {
    const Ped p = me();
    if (!exists(p)) return;
    const float since = PED::TIME_SINCE_PED_LAST_SHOT(p);
    const bool shooting = PED::IS_PED_SHOOTING(p) != 0;
    // In a dead city the player is the only one shooting; their shots are the noise.
    if (!((shooting || (since >= 0.f && since < 1.5f)) && g_tNow - g_lastShot > 3.0)) return;
    g_lastShot = g_tNow;
    const Vector3 pc = coords(p);
    if (g_hearShots) {
        int alerted = 0;
        for (Zom& z : g_zoms) {
            if (z.dead || z.state == 2 || !exists(z.p)) continue;  // bodies do not get up for noise
            if (dist(coords(z.p), pc) <= (float)g_noiseRadius) {
                z.state = 1;
                z.noisePos = pc;
                z.nextTask = g_tNow;
                z.notifiedAt = g_tNow;
                ++alerted;
            }
        }
        if (alerted) queueMsg(KEROSENE_LOG_INFO, "gunshot: %d zombies running towards the noise", alerted);
    }
    if (g_wavesOn && !g_resetPending) maybeWave(pc);  // the shot is the noise that calls the wave (v0.3.12: no waves mid-reset)
}

// Per-frame death detection (v2.5 fix, owner 2026-12-18: "inconsistent ragdolls"). keepZom blocks
// ragdoll on every zombie (leonida's anti-knockdown: small impacts never drop them), so the moment
// a zombie dies it keeps standing — shoved around by cars and blasts instead of falling — until
// something notices the death. The 0.5 s AI pass noticed too late (up to half a second of a dead
// zombie still upright), and only re-enabled ragdoll without forcing the kill. This runs EVERY
// FRAME and applies leonida's complete finishOff recipe the instant any zombie is dead or dying —
// ragdoll back on, blocking flags cleared, the 100000 kill damage and a health-0 fallback — so the
// body always falls properly no matter what killed it (gun, car, blast, fall). One state query per
// living zombie per frame; dead and gone ones are skipped before any native is called.
void deathPass() {
    const Ped attacker = me();
    for (Zom& z : g_zoms) {
        if (z.dead || !exists(z.p)) continue;
        if (!PED::IS_PED_DEAD_OR_DYING(z.p, TRUE)) continue;
        z.dead = true;
        z.diedAt = g_tNow;
        z.state = 0;
        PED::SET_PED_CAN_RAGDOLL(z.p, TRUE);
        PED::CLEAR_RAGDOLL_BLOCKING_FLAGS(z.p, 0x7FFFFFFF);
        PED::APPLY_DAMAGE_TO_PED(z.p, 100000, 0, attacker, FALSE, 0);  // leonida's finishOff
        if (ENTITY::GET_ENTITY_HEALTH(z.p) > 0) ENTITY::SET_ENTITY_HEALTH(z.p, 0, Entity{}, FALSE, FALSE);
    }
}

// A zombie is set up anti-knockdown (leonida: small impacts never drop it), so a car hit that does
// not kill leaves the zombie standing — shoved up onto the bonnet or the roof, where it stands there
// ALIVE (owner, v2.8: "some bug over the car (like no ragdolls /alive) and then after i hit them
// again with the car they fall over"). The old net was too narrow to catch those: a 4 m circle around
// the car centre and only above 4 m/s — below ~14 km/h a bumped survivor kept riding the car, and a
// zombie shoved past the circle's edge was missed entirely. v2.8: a box test in the vehicle's OWN
// space — the whole car plus a metre of reach around it, bonnet and roof included — and any car
// faster than a crawl (1.5 m/s) puts every zombie in reach down the leonida way (finishOff): ragdoll
// back on, blocking flags cleared, then the kill. A zombie riding a STOPPED car (climbed the bonnet
// in a crash) is put down too — it should not stand on the car like a gargoyle. Checked every frame;
// the early-outs (not in a vehicle, nobody near) keep it cheap — bodies are skipped in memory before
// any native is called. deathPass still guarantees the body is marked dead and treated within a
// frame regardless; this is the fast bumper path. Wave and normal spawns are identical (same
// keepZom) — only their speed and approach differ, which is why the bug looked wave-specific.
const float kRunOverSpeed = 1.5f;  // m/s (~5 km/h): slower is a crawl that only shoves, not a run-over
const float kReachFwd   = 3.2f;    // metres ahead/behind the vehicle centre (a car is ~2.5 m half-long)
const float kReachSide  = 2.0f;    // metres either side (a car is ~1 m half-wide, plus the shove)
const float kReachBelow = 1.5f;    // metres under the centre (a zombie's feet on a slope)
const float kReachAbove = 3.5f;    // metres over the centre: bonnet and roof riders
void runOverPass() {
    const Vehicle v = myVehicle();
    if (!exists(v)) return;
    const Vector3 vc = coords(v);
    const float speed = ENTITY::GET_ENTITY_SPEED(v);
    const bool moving = speed >= kRunOverSpeed;
    // The reach box in the vehicle's own space: project each zombie's offset onto the car's forward
    // and right axes. Heading is degrees counter-clockwise from north (the game's convention, the
    // same one the spawn headings elsewhere in this file use), so forward = (sin h, cos h) and
    // right = (cos h, -sin h). A zombie on the bonnet or the roof is inside the box by construction.
    const float h = ENTITY::GET_ENTITY_HEADING(v) * 0.0174532924f;
    const float fx = sinf(h), fy = cosf(h);
    const float rx = cosf(h), ry = -sinf(h);
    const Ped attacker = me();
    for (Zom& z : g_zoms) {
        if (z.dead || !z.p.valid()) continue;
        const Vector3 zp = coords(z.p);
        if (zp.z < vc.z - kReachBelow || zp.z > vc.z + kReachAbove) continue;  // not at car height
        const float dx = zp.x - vc.x, dy = zp.y - vc.y;
        const float along = dx * fx + dy * fy;   // forward offset
        const float side  = dx * rx + dy * ry;   // right offset
        if (fabsf(along) > kReachFwd || fabsf(side) > kReachSide) continue;  // outside the reach box
        // In reach: a moving car runs it over; a stopped car still must not carry a living rider.
        const bool riding = !moving && zp.z > vc.z + 1.0f;
        if (!moving && !riding) continue;
        if (!exists(z.p)) continue;
        PED::SET_PED_CAN_RAGDOLL(z.p, TRUE);
        PED::CLEAR_RAGDOLL_BLOCKING_FLAGS(z.p, 0x7FFFFFFF);
        PED::APPLY_DAMAGE_TO_PED(z.p, 100000, 0, attacker, FALSE, 0);  // leonida's finishOff
        if (ENTITY::GET_ENTITY_HEALTH(z.p) > 0) ENTITY::SET_ENTITY_HEALTH(z.p, 0, Entity{}, FALSE, FALSE);
        z.state = 0;
    }
}

// Driving is noise: like a gunshot, but continuous. Every 0.5 s, every living zombie within the
// Engine Radius of the player's moving vehicle is put in state 1 with its noise point set to the
// player's current position — it runs at the car and keeps chasing while you drive, because the
// per-zombie give-up clock (notifiedAt) is refreshed every pass instead of fizzling out ten
// seconds after the last shot. Within the Aggro Radius the chase becomes an attack on the car.
// Parked or crawling (below 2 m/s) makes no draw; a zombie already attacking is left alone.
void enginePass() {
    if (!g_hearEngines) return;
    const Ped p = me();
    if (!exists(p)) return;
    const Vehicle v = myVehicle();
    if (!exists(v) || ENTITY::GET_ENTITY_SPEED(v) < 2.f) return;
    const Vector3 pc = coords(p);
    for (Zom& z : g_zoms) {
        if (z.dead || !exists(z.p) || z.state == 2) continue;
        if (dist(coords(z.p), pc) > (float)g_engineRadius) continue;
        z.state = 1;
        z.noisePos = pc;   // the chase target is the car, wherever it is now
        z.nextTask = g_tNow;
        z.notifiedAt = g_tNow;
    }
    // v0.3.15: the engine is noise too — the owner wants driving to DRAW THE DEAD, not just steer the
    // ones already out: "when the player makes noise like shooting honk driving, spawn zombies out of
    // sight and they should move towards the sound location". A wave is called on the car's position;
    // the GLOBAL Wave Cooldown throttles it (maybeWave returns while g_nextWave has not passed), so
    // continuous driving cannot flood — at most one wave per cooldown no matter how long the drive, and
    // a shot/horn/detection in the same window uses the same cooldown. Wave Size / Wave Cooldown tune it.
    if (g_wavesOn && !g_resetPending) maybeWave(pc);
}

// Running on foot is noise too — the owner's volume ladder: crouching or walking slow stays quiet
// (Zombie Vision only halves how far they notice you), RUNNING draws the horde within the Run
// Radius, the engine draws further (Engine Radius) and a gunshot furthest of all (Noise Radius).
// Like the engine, the player IS the sound: every 0.5 s every living, non-fighting zombie within
// the radius is put in state 1 with its noise point on the player's current position, so they keep
// chasing while the running lasts and the ten-second give-up clock stays fresh. Within the Aggro
// Radius the chase becomes an attack, as always. In a vehicle the Engine Noise rules instead;
// walking, crouching and standing still make no draw. Running does not call Dynamic Waves (only
// shots and detection do).
void runPass() {
    if (!g_hearRuns) return;
    const Ped p = me();
    if (!exists(p)) return;
    if (exists(myVehicle())) return;  // in a vehicle: the engine noise is the draw
    // The desired move blend ratio: standing still is 0, crouched or careful under 0.35, a normal
    // walk ~0.47 and a run or sprint around 1.0 — anything clearly above the walk is feet
    // pounding pavement.
    const float dr = TASK::GET_PED_DESIRED_MOVE_BLEND_RATIO(p);
    if (dr <= 0.7f) return;
    const Vector3 pc = coords(p);
    for (Zom& z : g_zoms) {
        if (z.dead || !exists(z.p) || z.state == 2) continue;
        if (dist(coords(z.p), pc) > (float)g_runRadius) continue;
        z.state = 1;
        z.noisePos = pc;   // the player is the noise: refreshed while the running lasts
        z.nextTask = g_tNow;
        z.notifiedAt = g_tNow;
    }
}

// ---------------------------------------------------------------- horn
// The horn is a deliberate, loud signal — like a gunshot, not like an engine — so it carries the
// gunshot's full earshot (Noise Radius) and is governed by the same Hear Shots switch (owner,
// 2026-12-19: "if HONK/Shoot they should already try to go the last sound location"). Every 0.5 s
// while the horn is held, every living non-fighting zombie within the Noise Radius of the player's
// vehicle is put in state 1 with its noise point on the player's CURRENT position — they run at the
// car and keep chasing while you honk, exactly like the engine draw, and the per-zombie give-up
// clock stays fresh. The horn control is addressed by hash like every other control on this build:
// joaat("input_vehicle_horn") = 0xFF97CCAD, verified against the known input_attack / input_aim /
// input_jump hashes. An unknown hash reads FALSE forever (fail safe), so a build without this
// control simply has no horn draw rather than a wrong one. v0.3.15: the horn now also CALLS Dynamic
// Waves (a wave of fresh dead spawned out of sight, running to the honk) — the owner lists honking
// among the noises that must spawn the dead, and the global Wave Cooldown keeps it from flooding.
const Hash kHorn = 0xFF97CCAD;  // joaat("input_vehicle_horn")
void hornPass() {
    if (!g_hearShots) return;  // the horn is a shot-like signal: the Hear Shots switch governs it
    if (PAD::IS_CONTROL_PRESSED(0, kHorn) == 0) return;
    const Ped p = me();
    if (!exists(p)) return;
    const Vehicle v = myVehicle();
    if (!exists(v)) return;  // the horn is a vehicle signal
    const Vector3 pc = coords(p);
    for (Zom& z : g_zoms) {
        if (z.dead || !exists(z.p) || z.state == 2) continue;
        if (dist(coords(z.p), pc) > (float)g_noiseRadius) continue;
        z.state = 1;
        z.noisePos = pc;   // the car is the noise: refreshed while the honking lasts
        z.nextTask = g_tNow;
        z.notifiedAt = g_tNow;
    }
    // v0.3.15: the horn is a deliberate, loud signal — the owner lists it among the noises that must
    // SPAWN the dead, not just steer them: a wave is called on the car's position. The GLOBAL Wave
    // Cooldown throttles it (the same cooldown a shot or the engine uses), so honking cannot flood.
    if (g_wavesOn && !g_resetPending) maybeWave(pc);
}

// ---------------------------------------------------------------- whistle
// The whistle is the game's own gesture — AIM WITH THE WEAPON, then press the whistle button, the
// pad's Y (the triangle, "Dreieck") — and it is a lure to a PLACE, not a leash on the player, the
// same rule as every other draw in Dead City: a sound has a location, and a zombie only turns into
// a chase when it actually sees you in range. The whistle is the player's own voice, so its sound
// is at the player: every living zombie within Whistle Radius runs to WHERE THE PLAYER STOOD when
// they whistled — not to the aimpoint (the aim is only the game's gesture), and not after them if
// they move off afterwards: they reach that fixed spot and wander off on the usual ten seconds.
//
// The pad is read through ViceHook's getPadState, which merges every pad it sees (XInput and,
// under larp, SDL — PlayStation pads included); it is looked up by name, exactly as main.h
// recommends, so an older ViceHook.dll simply has no whistle from a pad rather than breaking the
// load. No pad, no whistle — the game's gesture is the only trigger, on purpose.
typedef BOOL (*VhGetPadStateFn)(VhPad* out);
VhGetPadStateFn g_padState = nullptr;
bool g_padStateTried = false;
bool g_padWas = false;
double g_nextWhistle = 0;

// One whistle per press: the Y bit going down while the weapon is aimed, edge-detected. Polled
// every frame, so the edge tracking must never skip a frame — the cooldown is applied after this,
// not instead of it. IS_PLAYER_FREE_AIMING takes the player index, and the offline story mode has
// the single player at index 0 (this SDK has no PLAYER_ID native).
bool whistlePressed() {
    if (!g_padStateTried) {
        g_padStateTried = true;
        if (HMODULE vh = GetModuleHandleW(L"ViceHook.dll"))
            g_padState = reinterpret_cast<VhGetPadStateFn>(GetProcAddress(vh, "getPadState"));
    }
    if (!g_padState) return false;
    VhPad pad{};
    if (!g_padState(&pad)) return false;
    const bool yDown = (pad.buttons & XINPUT_GAMEPAD_Y) != 0;
    const bool edge = yDown && !g_padWas && PLAYER::IS_PLAYER_FREE_AIMING(0) != 0;
    g_padWas = yDown;
    return edge;
}

void whistlePass() {
    const bool pressed = whistlePressed();
    if (!pressed || g_tNow < g_nextWhistle) return;
    g_nextWhistle = g_tNow + 0.75;
    const Ped p = me();
    if (!exists(p)) return;
    // The whistle is the player's own voice: the sound is AT the player, so the lure point is
    // where they stood when they whistled — fixed there, never re-aimed and never re-tracked.
    // Move off afterwards and they run to that spot and stop: the whistle location, not the
    // aimpoint, not the player's current position (the owner's rule).
    const Vector3 at = coords(p);
    int lured = 0;
    for (Zom& z : g_zoms) {
        if (z.dead || z.state == 2 || !exists(z.p)) continue;  // bodies do not get up; fighters stay
        if (dist(coords(z.p), at) <= (float)g_whistleRadius) {
            z.state = 1;
            z.noisePos = at;   // the whistle point: where the sound came from
            z.nextTask = g_tNow;
            z.notifiedAt = g_tNow;
            ++lured;
        }
    }
    if (lured) queueMsg(KEROSENE_LOG_INFO, "whistle: %d zombies heading to where you stood", lured);
}

// Can this zombie see the player right now? Kerosene's verified shape-test probe (their sandbox.cpp
// probe() and weapons.cpp aimHit()): a line from the zombie's head to the player's head, with map
// geometry and vehicles blocking it and peds/props not. A probe that fails to run counts as clear,
// so detection never dies because of the probe (fail open).
bool zomSees(const Zom& z, const Ped& p) {
    Vector3 a = coords(z.p), b = coords(p);
    a.z += 1.2f; b.z += 1.2f;  // head height: curbs and slopes do not block the view
    const int h = SHAPETEST::START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE(a, b, 3, z.p, 7);  // 1 map | 2 vehicles
    alignas(16) uint64_t hit[2] = {}, end[2] = {}, normal[2] = {}, ent[2] = {};
    const uint32_t st = vh::invoke<uint32_t>(0xAEF704E212175383ull, h, hit, end, normal, ent, FALSE);
    return st != 2 || (hit[0] & 0xFF) == 0;
}

// The same verified probe, point to point (zombie memory, v2.4): is the line from `a0` to `b0`
// clear? Fail open like zomSees — a probe that fails to run counts as clear, so a re-enable
// never stalls because of the probe.
bool pointSeen(const Vector3& a0, const Vector3& b0) {
    Vector3 a = a0, b = b0;
    a.z += 1.2f; b.z += 1.2f;  // head height: curbs and slopes do not block the view
    const int h = SHAPETEST::START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE(a, b, 3, Entity{}, 7);  // 1 map | 2 vehicles
    alignas(16) uint64_t hit[2] = {}, end[2] = {}, normal[2] = {}, ent[2] = {};
    const uint32_t st = vh::invoke<uint32_t>(0xAEF704E212175383ull, h, hit, end, normal, ent, FALSE);
    return st != 2 || (hit[0] & 0xFF) == 0;
}

// This close, a zombie notices you through anything — walls, cars, darkness. Also the fail-open:
// even if the sight probe ever misbehaves on this build, zombies right on top of you still fight.
const float kSmellDist = 5.f;

void zomPass() {
    const Ped p = me();
    if (!exists(p)) return;
    const Vector3 pc = coords(p);
    const float aggro = (float)g_aggroRadius;
    // Sneaking — moving slowly (crouched or careful: the desired move blend ratio well under a
    // normal walk's ~0.47, over standing still's 0) — halves how far a zombie notices you.
    const float dr = TASK::GET_PED_DESIRED_MOVE_BLEND_RATIO(p);
    const float eff = (dr > 0.05f && dr < 0.35f) ? aggro * 0.5f : aggro;
    bool detected = false;  // a zombie spotted the player: the wave trigger
    for (Zom& z : g_zoms) {
        if (!exists(z.p)) continue;
        // Death is detected and treated per-frame by deathPass (v2.5): a dead zombie is marked
        // here and skipped — its body stays on the ground until the corpse cap or a clear.
        if (z.dead) continue;
        // v0.3.18 (owner: "i saw zombies driving cars ... not allow zombies driving a car"): the
        // game's ambient AI — and the wander / go-to-noise tasks below — can seat an ambient-model
        // zombie ped in a car. Eject any zombie riding in anything, every pass. They must attack the
        // player's car from OUTSIDE (that is how the player gets dragged out of it), never ride in
        // one. GET_VEHICLE_PED_IS_USING is the same verified native myVehicle() uses; the ejection is
        // the corroborated TASK_LEAVE_ANY_VEHICLE. The zombie's own task is re-issued further down,
        // so it does not simply climb back in; if it ever does, the next pass ejects it again.
        const Vehicle riding = PED::GET_VEHICLE_PED_IS_USING(z.p, FALSE);
        if (exists(riding)) TASK::TASK_LEAVE_ANY_VEHICLE(z.p, 0, 0);
        const float d = dist(coords(z.p), pc);
        // Sight is line-of-sight (Zombie Vision setting): walls and vehicles block it. Short-circuit
        // order keeps the probe to the few zombies near enough to matter.
        const bool sees = d <= kSmellDist || (d <= eff && (!g_zomVision || zomSees(z, p)));
        if (z.state == 2) {
            if (sees) { z.lastSeen = pc; z.lastSeenAt = g_tNow; }
            else if (d > aggro * 3.0f || g_tNow - z.lastSeenAt > 2.0) {
                // lost sight of you: it runs to the last place it saw you, not to where you are now
                z.state = 1; z.noisePos = z.lastSeen; z.notifiedAt = g_tNow;
            }
        } else if (z.state == 1) {
            if (sees) { z.state = 2; z.lastSeen = pc; z.lastSeenAt = g_tNow; detected = true; }
            // give up at the noise point, or ten seconds after the last alert — a gunshot, the
            // engine, or the last time it saw you (notifiedAt, refreshed by every one of those)
            else if (dist(coords(z.p), z.noisePos) < 6.f || g_tNow - z.notifiedAt > 10.0) z.state = 0;
        } else if (sees) {
            z.state = 2; z.lastSeen = pc; z.lastSeenAt = g_tNow; detected = true;
        }
        if (g_tNow >= z.nextTask) {
            z.nextTask = g_tNow + (z.state == 2 ? 2.0 : rndF(3.0, 6.0));
            zombieTask(z);
        }
    }
    if (detected && g_wavesOn) maybeWave(pc);  // spotted: the wave is called on the player's position
}

// ---------------------------------------------------------------- zombie memory (v2.4)
// The dead belong to places, not to the player (owner, 2026-12-17): a zombie too far away is
// DISABLED into a record — its last position, its model, whether it fell there — and re-ENABLED
// at that exact spot when the player comes back. Drive across the city and back: the same dead
// are still there, the bodies are still where they fell, and a corner you cleared stays cleared
// — fresh knots only form when you move on (discovery) or, with the toggle, over time (regrowth).
// Records are inert data; only materialised zombies are peds, so the world can remember hundreds
// of places at zero ped cost and the crash caps of v2.3 still hold exactly.

// The city forgets its farthest memory past kMaxRecs records — 300 knots-worth of exploration
// is a lot, and forgetting the farthest is the least missed thing about it.
void trimRecs(const Vector3& pc) {
    while ((int)g_recs.size() > kMaxRecs) {
        size_t worst = 0;
        float worstD = -1.f;
        for (size_t i = 0; i < g_recs.size(); ++i) {
            const float d = dist(g_recs[i].pos, pc);
            if (d > worstD) { worstD = d; worst = i; }
        }
        g_recs.erase(g_recs.begin() + (long)worst);
    }
}

// A ground-snapped spot lo..hi metres from the player at a random bearing — the discovery ring,
// the same shape as the old wander spawns (the 12-try loop is spawnZomBatch's). Submerged spots
// are refused (inWater): a coastal ring point would otherwise drop the dead on the sea surface.
bool zomSpot(const Vector3& c, float lo, float hi, Vector3& out) {
    for (int tries = 0; tries < 12; ++tries) {
        float shift = 0.f;
        const float a = ringAngle(shift);  // v0.3.11: biased ahead; v0.3.18: + speed-scaled forward shift
        const float d = rndF(lo, hi);
        const Vector3 ctr = ringCenter(c, shift);  // v0.3.18: ring centre shifted forward while moving
        const float x = ctr.x + cosf(a) * d, y = ctr.y + sinf(a) * d;
        float gz;
        if (groundZ(x, y, c.z + 15.f, &gz) && fabsf(gz - c.z) < 8.f && !inWater(x, y, gz)) {
            out.x = x; out.y = y; out.z = gz + 0.2f;
            return true;
        }
    }
    return false;
}

// v3.8: erase one record by index, bounds-checked. The recall batches work from a COPY of the record
// (they WAIT inside the game's spawn task), so after the WAIT only the index remains — and the JobGuard
// below is what guarantees the tick did not resize the vector underneath it. The check is the belt to
// that braces; every drop also invalidates the spot cache (a freed spot must not stay reserved).
void dropRec(size_t i) {
    if (i < g_recs.size()) g_recs.erase(g_recs.begin() + (long)i);
    spotInvalidate();
}
void dropVrec(size_t i) {
    if (i < g_vrecs.size()) g_vrecs.erase(g_vrecs.begin() + (long)i);
    spotInvalidate();
}

// A fresh knot of the dead at one place: n dormant records, models picked by the same weighted
// rates as any spawn. Creating records spawns NOTHING — the paced recall job materialises them
// when the player is near and not looking. `aged` records are pre-dated past the bounded gate's
// freshness window (kRecWaitMax): they re-enable immediately even in view — the enable fill uses
// them so the area around the player is full the moment the switch is flipped (owner, 2026-12-18).
void makeKnot(int n, const Vector3& at, bool aged = false) {
    for (int i = 0; i < n; ++i) {
        ZModel* m = pickZom();
        if (!m) return;
        ZRec r;
        r.m = m;
        r.pos = at;
        r.sleptAt = aged ? g_tNow - kRecWaitMax - 1.0 : g_tNow;
        g_recs.push_back(r);
    }
}

// Re-enable dormant records within kRecWakeR — at their saved spot, with their saved model, OUT
// OF SIGHT where it matters (a record you watch up close and that is still fresh waits until you
// look away; a distant or aged one is a speck and may appear in view — the bounded gate, v2.5),
// inside the caps, paced through the job system like every other spawn.
void recallBatch(int budget) {
    if (!g_masterOn || (!g_zombiesOn && !g_wavesOn)) return;  // paused or toggled off while this job was queued
    const Ped p = me();
    if (!exists(p)) return;
    const Vector3 c = coords(p);
    int alive = aliveZoms();
    for (size_t i = 0; i < g_recs.size() && budget > 0;) {
        if (!g_masterOn) return;  // v3.1: paused mid-batch
        const ZRec r = g_recs[i];  // v3.8: a COPY, not a reference. The spawn below WAITS inside the
                                   // game's task, and a reference into g_recs across that WAIT dangles
                                   // the moment anything resizes the vector — the "faulted in job
                                   // (access violation)" class. After the WAIT only the index is used,
                                   // and dropRec() bounds-checks it.
        if (dist(r.pos, c) > kRecWakeR) { ++i; continue; }
        if (r.dead) {
            if (g_zomsDown >= kMaxCorpses) { ++i; continue; }  // the ground is full of bodies: this memory waits
        } else {
            if (alive >= g_zombieCount || alive >= kZomHardCap || ownedPeds() >= kPedOwnBudget) break;  // the global cap + the per-script ped budget (v0.3.14): memories wait
        }
        // The bounded out-of-sight gate (v2.5): a CLOSE, FRESH record waits until its line of
        // sight is blocked; anything older than kRecWaitMax or beyond kRecPopR re-enables now —
        // an unbounded gate never fired on an open street and the dead never came back.
        if (dist(r.pos, c) <= kRecPopR && g_tNow - r.sleptAt < kRecWaitMax && pointSeen(c, r.pos)) {
            ++i;
            continue;
        }
        ZModel* m = r.m;
        if (!m) { dropRec(i); continue; }
        const Vector3 at = r.pos;
        const bool wasDead = r.dead;
        const float heading = atan2f(-(c.x - at.x), c.y - at.y);  // face the player, as at any spawn
        if (m->fails >= 3) {  // v3.7: the model is blacklisted — stop attempting, the memory goes with it
            dropRec(i);
            continue;  // consumed with the blacklist: do NOT advance i
        }
        // v0.3.9: async issue. The record is consumed at ISSUE time (exactly like the old synchronous
        // code consumed it on success) and a COPY rides in the Pending — the collector re-inserts it
        // if the game refuses, so a memory is never lost to a transient refusal.
        if (createPipeOk() && !createCapFull()) {
            Pending q;
            q.kind = CK_ZOM_RECALL;
            q.model = reinterpret_cast<Model*>(m);  // a ZModel* rides in the Model* field (see failsOf)
            q.pos = at;
            q.heading = heading;
            q.wasDead = wasDead;
            q.zrec = r;  // the collector re-inserts this exact record on a refusal
            if (vissue(q)) {
                dropRec(i);  // consumed — do NOT advance i, the next record shifted into it
                if (!wasDead) ++alive;  // the cap check above must see what has been asked for
                --budget;
                ++g_recallMade;  // v3.8: the pacing reads this — a job that recalled nothing waits longer
                continue;
            }
            // the issue failed (no token / pin refused): the synchronous spawn below is the fallback
        }
        Ped out{};
        if (!spawnPedT(m->key, at, heading, &out)) {
            // v0.3.14: a refusal while the script is near its ped-ownership budget is the GAME'S cap,
            // not the model's — counting it is what blacklisted all three zombie models and discarded
            // the memories on the owner's 0.3.13 session ("recall: ag_beuz_* refused 3x — memory
            // forgotten"). Only a genuine model failure (owned peds still below the budget) counts, and
            // a capacity refusal always keeps the record for a later pass.
            if (!g_spawnStalled && ownedPeds() < kPedOwnBudget - 8 && ++m->fails == 3)
                queueMsg(KEROSENE_LOG_INFO, "recall: %s refused 3x — memory forgotten", m->name);
            if (m->fails >= 3) {
                dropRec(i);
                continue;  // consumed with the blacklist: do NOT advance i
            }
            ++i;  // a transient / capacity failure keeps the record for a later pass
            continue;
        }
        dropRec(i);  // consumed — do NOT advance i, the next record shifted into it
        keepZom(out);
        Zom z;
        z.p = out;
        z.m = m;
        z.state = 0;
        z.noisePos = at;
        z.nextTask = g_tNow + rndF(0.5, 2.0);
        if (wasDead) {
            // Re-lay the body exactly where it fell (leonida's finishOff recipe): ragdoll on,
            // blocking flags cleared, then the kill. It follows the normal corpse rules from
            // here — diedAt is now, so the 90 s / 25-body caps eventually clean it like any other.
            PED::SET_PED_CAN_RAGDOLL(out, TRUE);
            PED::CLEAR_RAGDOLL_BLOCKING_FLAGS(out, 0x7FFFFFFF);
            PED::APPLY_DAMAGE_TO_PED(out, 100000, 0, p, FALSE, 0);
            if (ENTITY::GET_ENTITY_HEALTH(out) > 0) ENTITY::SET_ENTITY_HEALTH(out, 0, Entity{}, FALSE, FALSE);
            z.dead = true;
            z.diedAt = g_tNow;
            ++g_zomsDown;  // keep the status counter honest until the next prune recounts
        } else {
            z.dead = false;
            zombieTask(z);
            ++alive;
        }
        g_zoms.push_back(z);
        --budget;
        ++g_recallMade;  // v3.8: the pacing reads this — a job that recalled nothing waits longer
    }
}

int g_recallBudget = 0;
bool g_recallJobPending = false;
void recallJobFn(void*) {
    JobGuard guard;
    g_recallMade = 0;
    recallBatch(g_recallBudget);
    g_recallJobPending = false;
}

// Vehicle memory recall (v2.5): the same recipe as the zombie recall — records within kVehWakeR
// are restored at their exact spot, OUT OF SIGHT where possible (pointSeen gate: an in-view record
// waits until you look away), inside the per-kind caps, paced through the job system. A record
// whose feature toggle is off waits (it is discarded when the feature is turned off properly);
// a record the game refuses 3x is forgotten with the blacklist.
void vehRecallBatch(int budget) {
    if (!g_masterOn || g_vrecs.empty()) return;  // paused, or nothing left to recall
    const Ped p = me();
    if (!exists(p)) return;
    const Vector3 c = coords(p);
    for (size_t i = 0; i < g_vrecs.size() && budget > 0;) {
        if (!g_masterOn) return;  // v3.1: paused mid-batch
        const VRec r = g_vrecs[i];  // v3.8: a COPY — same reason as the zombie recall: recallCar and
                                    // recallBlock wait inside the spawn task and must not hold a
                                    // reference into a vector the tick could resize underneath them.
        const float d = dist(r.pos, c);
        // Wake range, and the same keep radius the cull uses: a record beyond the zone its kind is
        // kept in would be recalled and immediately re-remembered (flicker), so it waits.
        const float keep = r.kind == 0 ? (float)g_carRadius * 2.2f : kTrafCull;
        if (d > kVehWakeR || d > keep) { ++i; continue; }
        // Per-kind caps and the feature the record belongs to. Parked/traffic recall also respects
        // their count settings, so a recalled car can never push the city past what it is set to.
        if (r.kind == 0) {
            if (!g_carsOn) { ++i; continue; }
            if ((int)g_cars.size() >= g_carCount || (int)g_cars.size() >= 256) { ++i; continue; }
        } else if (r.kind == 1) {
            if (!g_trafficOn) { ++i; continue; }
            if ((int)g_traf.size() >= g_trafficCount || (int)g_traf.size() >= 256) { ++i; continue; }
        } else {
            if (!g_blocksOn) { ++i; continue; }
            if ((int)g_blocks.size() >= g_blockCount || (int)g_blocks.size() >= kBlockMax) { ++i; continue; }
        }
        // v0.3.17: the per-script vehicle-ownership budget — a recall that would push past it waits (the
        // record is NOT consumed; the next pass retries once there is room). In-flight recalls already
        // count via g_pending, so this throttles naturally as the batch issues.
        if (ownedVehicles() >= kVehOwnBudget) { ++i; continue; }
        // The bounded out-of-sight gate (v2.5, same rule as the zombie recall): close + fresh
        // waits for a blocked line; older or farther re-enables now.
        if (d <= kVehPopR && g_tNow - r.sleptAt < kRecWaitMax && pointSeen(c, r.pos)) { ++i; continue; }
        // v2.7: the spot must still be clear. A fresh car that landed here since the record was
        // made (or the player's own vehicle parked over it) blocks the return — the record waits
        // for the spot to clear instead of stacking the two cars on top of each other and bursting
        // them apart. Its spot stays protected from fresh spawns by the g_vrecs check in spotFree.
        if (!spotFree(r.pos, kSpotGap, (int)i)) { ++i; continue; }
        // v2.9: a recalled roadblock must also keep its distance from every other block — the
        // spotFree prop checks only guard a 2.5 m clip, not the 14 m row spacing.
        if (r.kind == 2 && !blockFree(r.pos, (int)i)) { ++i; continue; }
        // v0.3.9: async issue. A parked/traffic record is ONE create; a roadblock is several (the car
        // plus its prop row), all sharing one block tag and landing in a block record pushed here at
        // issue time (so the spot is reserved and the parts have a record to land in). The record is
        // consumed at issue — a multi-part record is never re-inserted per refused part (that would
        // duplicate the parts that did land); a fully refused build leaves an empty record that
        // blockPass grace-erases, a partial one stays partially built.
        if (createPipeOk() && !createCapFull()) {
            if (r.kind == 2) {
                Block nb{};
                nb.car = Entity{};
                nb.nProps = 0;
                nb.tag = ++g_tagSeq;
                nb.bornAt = g_tNow;
                nb.m = r.m;
                g_blocks.push_back(nb);
                const int btag = g_blocks.back().tag;
                bool issuedAny = false;
                if (r.m) {
                    const Vector3 at{r.pos.x, r.pos.y, surfaceZ(r.pos.x, r.pos.y, r.pos.z)};
                    Pending q;
                    q.kind = CK_BLK_RECALL_CAR;
                    q.model = r.m;
                    q.pos = at;
                    q.heading = r.heading;
                    q.blockTag = btag;
                    q.fixed = r.fixed;
                    q.burstTyre = r.burstTyre;
                    q.openDoor = r.openDoor;
                    q.vrec = r;
                    if (vissue(q)) { issuedAny = true; spotPush(at, false, btag); }
                }
                for (int k = 0; k < r.nProps && !createCapFull(); ++k) {
                    Pending q;
                    q.kind = CK_BLK_RECALL_PROP;
                    q.model = r.propModel[k];
                    q.pos = r.propPos[k];
                    q.propRot = r.propRot[k];  // v0.3.19: carried to the collector, applied on landing
                    q.blockTag = btag;
                    q.vrec = r;
                    if (vissue(q)) { issuedAny = true; spotPush(r.propPos[k], true, btag); }
                }
                if (issuedAny) {
                    dropVrec(i);  // consumed — do NOT advance i
                    --budget;
                    ++g_vehRecallMade;  // v3.8: the pacing reads this
                    continue;
                }
                g_blocks.pop_back();  // nothing issued (create system full): undo the empty record
            } else {
                const Vector3 at{r.pos.x, r.pos.y, surfaceZ(r.pos.x, r.pos.y, r.pos.z)};
                Pending q;
                q.kind = CK_VEH_RECALL;
                q.model = r.m;
                q.pos = at;
                q.heading = r.heading;
                q.recKind = r.kind;
                q.fixed = r.fixed;
                q.burstTyre = r.burstTyre;
                q.openDoor = r.openDoor;
                q.vrec = r;  // the collector re-inserts this exact record on a refusal
                if (vissue(q)) {
                    spotPush(at);
                    dropVrec(i);  // consumed — do NOT advance i
                    --budget;
                    ++g_vehRecallMade;  // v3.8: the pacing reads this
                    continue;
                }
                // the issue failed: the synchronous recall below is the fallback
            }
        }
        const bool ok = r.kind == 2 ? recallBlock(r) : recallCar(r);
        if (ok) {
            dropVrec(i);  // consumed — do NOT advance i
            --budget;
            ++g_vehRecallMade;  // v3.8: the pacing reads this - a job that recalled nothing waits longer
            continue;
        }
        // Failed: forget the record once its model(s) are blacklisted (the same 3x rule as every
        // other spawn), otherwise keep it for a later pass. A roadblock whose car is blacklisted
        // is forgotten whole — the car is the block; its debris row goes with it.
        bool dead = false;
        if (r.m) {
            dead = r.m->fails >= 3;
        } else {
            dead = r.nProps > 0;
            for (int k = 0; k < r.nProps && dead; ++k) dead = r.propModel[k]->fails >= 3;
        }
        if (dead) {
            dropVrec(i);
            continue;  // consumed — do NOT advance i
        }
        ++i;
    }
}

int g_vehBudget = 0;
bool g_vehJobPending = false;
void vehRecallJobFn(void*) {
    JobGuard guard;
    g_vehRecallMade = 0;
    vehRecallBatch(g_vehBudget);
    g_vehJobPending = false;
}

// 2 s housekeeping: seed the first knots of the session, discover fresh ones when the player has
// moved on and left the dead behind, regrow a depleted area when the toggle says so. Creating
// records is free (no entities); materialising them is the recall job's paced work.
void memoryPass(const Vector3& c) {
    // v3.5: "known" now means a MEMORY within discovery range — a record. The living-zombie check
    // used to make the gate self-blocking: the few zombies trailing you (engine noise within 180 m)
    // stay inside kDiscoverR, so the area was "known" forever and discovery never fired — the
    // owner's "no zombies" while driving. A fresh ring zombie is not a memory, so it no longer
    // suppresses discovery; the records (the dead this city actually remembers) do.
    bool known = false;
    for (const ZRec& r : g_recs)
        if (dist(r.pos, c) <= kDiscoverR) { known = true; break; }
    if (!g_hasDiscover) {
        // The enable fill (owner, 2026-12-18): "spawn zombies close to the player and fill the
        // area around". Four close knots (20..70 m) of 2..5 records each are pre-aged — they skip
        // the out-of-sight wait and materialise at once through the recall job — plus two far knots
        // (70..140 m) of 3..8 that wait out of sight like any other memory. The Zombie Count cap
        // and the recall pacing (7 per 0.5 s) keep it from becoming a flood.
        Vector3 spot{};
        for (int k = 0; k < 4; ++k)
            if (zomSpot(c, 20.f, 70.f, spot)) makeKnot(rndInt(2, 5), spot, true);
        for (int k = 0; k < 2; ++k)
            if (zomSpot(c, 70.f, 140.f, spot)) makeKnot(rndInt(3, 8), spot);
        g_hasDiscover = true;
        g_lastDiscover = c;
        return;
    }
    if (!known && dist(c, g_lastDiscover) > kDiscoverMove) {
        // Moved on and left the dead behind: fresh knots form ahead on the ~100-150 m ring (owner,
        // 2026-12-20: "it should SPAWN 100M AWAY"; was the ~250 m circle, v3.3 — out there the models
        // never streamed and the dead stayed invisible). The city is not refilled at your feet — you
        // have to travel to find new dead (the loop).
        // v3.0: up to TWO knots per discovery (was one 3..12 knot) — the single-knot gate left
        // the streets ahead looking empty (owner: "almost nothing that spawn").
        Vector3 spot{};
        bool any = false;
        for (int k = 0; k < 2; ++k)
            if (zomSpot(c, 100.f, 150.f, spot)) { makeKnot(rndInt(3, 10), spot); any = true; }
        if (any) g_lastDiscover = c;
        return;  // discovery, once per move
    }
    if (g_zomRegrow && !known && g_tNow - g_lastRegrow > kRegrowEvery) {
        // Regrowth (toggle, default ON since v0.3.16): a cleared area slowly gets new dead while
        // nothing is known near you — 1..3 per interval, so even a long session never floods.
        Vector3 spot{};
        if (zomSpot(c, 100.f, 150.f, spot)) {
            makeKnot(rndInt(1, 3), spot);
            g_lastRegrow = g_tNow;
        }
    }
    trimRecs(c);
}

void managerPass() {
    // v3.8 — two things every pass below needs:
    // (a) the player's speed, ONE native per tick (not one per spawn), for the spawn throttle;
    // (b) the housekeeping gate: while a spawn job is waiting inside the game's create task the tick
    //     does not touch the entity or record lists at all (see JobGuard). That race — a cull/clear
    //     emptying a vector a job is about to write through — is what the owner's log recorded twice
    //     as "addon local.deadcity faulted in job (access violation)", once 200 ms after the master
    //     switch went off, exactly when handBack() clears.
    const Ped p0 = me();
    if (exists(p0)) {
        const Vehicle pv = myVehicle();
        g_playerSpeed = exists(pv) ? ENTITY::GET_ENTITY_SPEED(pv) : ENTITY::GET_ENTITY_SPEED(p0);
    }
    const bool busy = jobBusy();
    const int aliveNow = aliveZoms();  // one count per tick, reused by the prefill check and the jobs
    // The enable prefill ends when the city is filled up, or when its window is over: from then on the
    // steady no-pop-in bands (180..230 m parked/roadblocks, 150+ m traffic, 100..150 m zombies; v0.3.17) are back, so driving never
    // catches a car appearing in front of the camera.
    if (g_prefill) {
        // v0.3.9: the in-flight creates count toward "done" exactly like landed entities — the
        // pipeline must not end the prefill (and flip back to the far, no-pop-in bands) while the
        // block is still full of creates the game is building.
        const bool carsDone = !g_carsOn || (int)g_cars.size() + pendingCars() >= g_carCount;
        const bool trafDone = !g_trafficOn || (int)g_traf.size() + pendingTraf() >= g_trafficCount;
        const bool zomDone = !g_zombiesOn || aliveNow + pendingZoms() >= g_zombieCount;
        if (g_tNow >= g_prefillUntil || (carsDone && trafDone && zomDone)) {
            prefillStop();
            queueMsg(KEROSENE_LOG_INFO, "prefill done — back to the out-of-sight spawn bands");
        }
    }
    static double nextPrune = 0;
    if (!busy && g_tNow >= nextPrune) {
        nextPrune = g_tNow + 0.5;
        prune();
        g_carsAlive = (int)g_cars.size();
        g_trafAlive = (int)g_traf.size();
        g_blocksAlive = (int)g_blocks.size();
        int alive = 0, down = 0;
        for (const Zom& z : g_zoms) {
            if (!exists(z.p)) continue;
            if (z.dead) ++down; else ++alive;
        }
        // Corpse caps: any body older than kCorpseAge goes, and past kMaxCorpses the oldest of the
        // rest go too (newest stay). Leonida clears its dead after 6 s; lying bodies are peds like
        // any other, and a camp that never loses them piles up.
        if (down > 0) {
            std::vector<Zom*> corpses;
            corpses.reserve((size_t)down);
            for (Zom& z : g_zoms)
                if (z.dead && exists(z.p)) corpses.push_back(&z);
            std::sort(corpses.begin(), corpses.end(), [](const Zom* a, const Zom* b) { return a->diedAt < b->diedAt; });
            std::vector<Ped> gone;
            const size_t nCorpses = corpses.size();
            for (size_t i = 0; i < nCorpses; ++i) {
                const bool aged = g_tNow - corpses[i]->diedAt > kCorpseAge;
                const bool excess = (nCorpses - i) > (size_t)kMaxCorpses;  // oldest first
                if (!aged && !excess) continue;
                const Ped was = corpses[i]->p;  // deleteEntity clears its argument on success
                if (deleteEntity(corpses[i]->p)) gone.push_back(was);
            }
            if (!gone.empty())
                g_zoms.erase(std::remove_if(g_zoms.begin(), g_zoms.end(), [&](const Zom& z) {
                    for (const Ped& g : gone)
                        if (z.p == g) return true;
                    return false;
                }), g_zoms.end());
            down = (int)nCorpses - (int)gone.size();
        }
        g_zomsAlive = alive;
        g_zomsDown = down;
    }
    // Cull what drifted too far behind; the player's own ride is never culled.
    static double nextCarCull = 0, nextZomCull = 0, nextZomJob = 0;
    const Ped p = me();
    if (!busy && g_carsOn && exists(p) && g_tNow >= nextCarCull) {
        nextCarCull = g_tNow + 2.0;
        const Vector3 c = coords(p);
        const float farDist = (float)g_carRadius * 2.2f;  // "far" is a macro in windows.h
        for (size_t i = 0; i < g_cars.size();) {
            Car& k = g_cars[i];
            if (!exists(k.v)) { g_cars.erase(g_cars.begin() + (long)i); continue; }
            if (k.v == myVehicle() || k.v == PLAYER::GET_PLAYERS_LAST_VEHICLE()) { ++i; continue; }
            if (dist(coords(k.v), c) > farDist) {
                // Left far behind: with Vehicle Memory on it is remembered exactly as it stands
                // (spot, heading, model, dress) and returns on the way back (v2.5). Destroyed
                // cars are not remembered — rememberCar skips health <= 0.
                // An ADOPTED car (v3.8, the game's own parked car) is only FORGOTTEN, never deleted:
                // it belongs to the game, which streams and cleans it up on its own. Remembering it
                // is impossible anyway (no model key).
                if (k.adopted) releaseAdopted(k.v, k.openDoor);  // v0.3.12: the game's car, handed back as we found it
                else {
                    if (g_vehMemory) rememberCar(k.v, k.m, 0, k.fixed, k.burstTyre, k.openDoor);
                    deleteEntity(k.v);
                }
                g_cars.erase(g_cars.begin() + (long)i);
            } else {
                ++i;
            }
        }
    }
    if (!busy && (g_zombiesOn || g_wavesOn) && exists(p) && g_tNow >= nextZomCull) {
        nextZomCull = g_tNow + 2.0;
        const Vector3 c = coords(p);
        if (g_zomMemory) {
            // Zombie memory (v2.4): anything past kRecSleepR — living OR fallen — has its ped
            // disabled into a record (last position, model, fell?) and the record re-enables it
            // at that exact spot on the way back. The legacy rule (kill only the living, past
            // 300 m, bodies never touched) is the fallback when memory is switched off.
            g_zoms.erase(std::remove_if(g_zoms.begin(), g_zoms.end(), [&](const Zom& k) {
                if (!exists(k.p)) return true;
                if (dist(coords(k.p), c) <= kRecSleepR) return false;
                ZRec r;
                r.pos = coords(k.p);
                r.m = k.m;
                r.dead = k.dead;
                r.diedAt = k.diedAt;
                r.sleptAt = g_tNow;
                if (r.m) g_recs.push_back(r);  // a zombie without a model cannot be remembered
                // v0.3.15: the ped itself must GO. The v2.4 design is "ped deleted, record kept" —
                // leaving the sleeper standing in the world kept the script over the game's per-script
                // ped-ownership cap while ownedPeds() (g_zoms + corpses + in-flight) no longer saw it.
                // The owner's 0.3.14 session: "this script already owns 148 peds" against a 110 budget,
                // because every zombie he drove away from leaked one owned ped here — the undercount
                // defeated the budget, the game refused creates, and the refusal cascade blacklisted all
                // three models ("0 zombies when I drive away"). The recall respawns a fresh ped at the
                // recorded spot, so deleting the sleeper is what keeps memory and the ownership count in
                // agreement. A record whose model is null is still dropped from the list, ped and all.
                Ped was = k.p;
                deleteEntity(was);
                return true;
            }), g_zoms.end());
            trimRecs(c);
        } else {
            g_zoms.erase(std::remove_if(g_zoms.begin(), g_zoms.end(), [&](const Zom& k) {
                if (!exists(k.p)) return true;
                if (k.dead) return false;  // bodies stay where they fell
                if (dist(coords(k.p), c) <= 300.f) return false;
                // v0.3.15: delete the culled ped — the same ownership leak as the memory path above
                // (the legacy rule never remembered it, so there is no record to respawn later).
                Ped was = k.p;
                deleteEntity(was);
                return true;
            }), g_zoms.end());
        }
    }
    static double nextTrafPass = 0;
    if (!busy && g_trafficOn && g_tNow >= nextTrafPass) {
        nextTrafPass = g_tNow + 0.5;
        trafficPass();
    }
    static double nextBlockPass = 0;
    if (!busy && g_blocksOn && g_tNow >= nextBlockPass) {
        nextBlockPass = g_tNow + 0.5;
        blockPass();
    }
    // Top the counts up through batched jobs (spawning waits on the game; the tick must not).
    // v3.5 (owner 2026-12-19: "make sure it always spawns up to 100 regardless how many are
    // remembered"): the cap counts LIVING vehicles only and is always topped up — fresh spawns of a
    // kind no longer stand aside entirely while that kind has memories pending (the old v2.5 rule,
    // which let the living count stall far below the cap while a pending record blocked the fresh
    // job). Instead each kind RESERVES up to kRecallReserve slots for its memories: fresh spawns
    // fill up to count minus the reservation and the recall job below claims the reserved slots, so
    // the city is always near the cap AND remembered vehicles still return to their exact spots when
    // you drive back (coming back culls the fresh cars behind you, which frees room too). spotFree
    // keeps every fresh spawn and every recall off a spot another car or record holds, so the two
    // never stack.
    // v3.0: job-fault watchdog — clear any pending flag whose job has been pending longer than
    // kJobStale (it faulted or was dropped; its "pending = false" line never ran), so the kind is
    // posted again instead of staying dead for the rest of the session.
    if (g_carJobPending && g_tNow - g_carJobAt > kJobStale) g_carJobPending = false;
    if (g_trafficJobPending && g_tNow - g_trafJobAt > kJobStale) g_trafficJobPending = false;
    if (g_blockJobPending && g_tNow - g_blkJobAt > kJobStale) g_blockJobPending = false;
    if (g_zomJobPending && g_tNow - g_zomJobAt > kJobStale) g_zomJobPending = false;
    if (g_waveJobPending && g_tNow - g_waveJobAt > kJobStale) g_waveJobPending = false;
    if (g_vehJobPending && g_tNow - g_vehRecallJobAt > kJobStale) g_vehJobPending = false;
    if (g_recallJobPending && g_tNow - g_recallJobAt > kJobStale) g_recallJobPending = false;
    const bool memOn = g_vehMemory && exists(p);
    const Vector3 memC = memOn ? coords(p) : Vector3{};
    const int resCars = memOn ? std::min(kRecallReserve, vehPendingCount(0, memC)) : 0;
    const int resTraf = memOn ? std::min(kRecallReserve, vehPendingCount(1, memC)) : 0;
    const int resBlk = memOn ? std::min(kRecallReserve, vehPendingCount(2, memC)) : 0;
    // v3.8 — the adaptive rate (see "adaptive spawn rate" up top): while the game's spawn system is
    // stalling, every batch drops to ONE entity and the jobs of a kind fall back to 1.5 s apart;
    // while the player drives fast the batches halve and the pace doubles. The reason is the owner's
    // own complaint: cars that appear "in extreme LOW POLY" and vanish when hit are ViceHook tasks
    // that timed out at 300 frames and completed LATER — an orphan car nobody ever dressed. Forcing
    // more spawns into a queue that is already 300 frames deep only makes more of them. A per-kind
    // pace also stops one kind's job from being reposted the very frame the previous one finished.
    static double nextCarJob = 0, nextTrafJob = 0, nextBlkJob = 0;
    const double pace = spawnPace(0.25);
    // v0.3.9: the in-flight creates count toward the cap exactly like landed cars, so the manager does
    // not post a fresh car job while the pipeline is already building the cars that will fill it.
    if (g_carsOn && (int)g_cars.size() + pendingCars() < g_carCount - resCars && !g_carJobPending && g_tNow >= nextCarJob) {
        g_carBudget = spawnBudget(std::min(10, g_carCount - resCars - (int)g_cars.size() - pendingCars()));  // v3.6: 6 -> 10
        if (postJob("Dead City: cars", carJobFn)) { g_carJobPending = true; g_carJobAt = g_tNow; nextCarJob = g_tNow + pace; }
    }
    if (g_trafficOn && (int)g_traf.size() + pendingTraf() < g_trafficCount - resTraf && !g_trafficJobPending && g_tNow >= nextTrafJob) {
        g_trafficBudget = spawnBudget(std::min(8, g_trafficCount - resTraf - (int)g_traf.size() - pendingTraf()));  // v3.6: 4 -> 8
        if (postJob("Dead City: traffic", trafficJobFn)) { g_trafficJobPending = true; g_trafJobAt = g_tNow; nextTrafJob = g_tNow + pace; }
    }
    if (g_blocksOn && (int)g_blocks.size() < g_blockCount - resBlk && !g_blockJobPending && g_tNow >= nextBlkJob) {
        g_blockBudget = spawnBudget(std::min(3, g_blockCount - resBlk - (int)g_blocks.size()));  // v3.6: 2 -> 3
        if (postJob("Dead City: roadblocks", blockJobFn)) { g_blockJobPending = true; g_blkJobAt = g_tNow; nextBlkJob = g_tNow + pace; }
    }
    // Paced recall of remembered vehicles, posted only when a record is actually in range. v3.8: the
    // "is one near" test is PURE arithmetic now — a VRec stores its position, and the old per-record
    // spotFree() (a native per live car, per record, per tick) is what turned the tick into 120 ms
    // frames. vehRecallBatch checks the spots properly, once, inside the job. And a job that brought
    // back NOTHING now waits kRecallIdle instead of reposting itself four times a second: with 200
    // records parked behind the out-of-sight gate that spin was pure waste, on top of the frame budget
    // the streaming system needed.
    static double nextVehRecall = 0;
    if (memOn && !g_vrecs.empty() && g_tNow >= nextVehRecall && !g_vehJobPending) {
        bool anyNear = false;
        for (const VRec& r : g_vrecs) {
            const float keep = r.kind == 0 ? (float)g_carRadius * 2.2f : kTrafCull;
            const float dx = r.pos.x - memC.x, dy = r.pos.y - memC.y;
            const float d2 = dx * dx + dy * dy;
            if (d2 <= kVehWakeR * kVehWakeR && d2 <= keep * keep) { anyNear = true; break; }
        }
        if (anyNear) {
            g_vehBudget = spawnBudget(std::min(8, (int)g_vrecs.size()));  // v3.6: 4 -> 8
            if (postJob("Dead City: vehicle recall", vehRecallJobFn)) {
                g_vehJobPending = true;
                g_vehRecallJobAt = g_tNow;
                nextVehRecall = g_tNow + (g_vehRecallMade ? spawnPace(0.25) : kRecallIdle);
            }
        }
    }
    // Paced crowds, not a flood: at most one zombie job every 0.25 s (v3.6 — the owner found the old
    // 0.5 s pace "way to slow" when refilling after a drive; 12 per job at 0.25 s is still a trickle
    // next to the 300-at-once flood that crashed the game in v2.2, and the Zombie Count cap bounds the
    // total regardless). Flooding all 300 in within seconds is what the crash report was
    // (owner, 2026-12-17) — leonida spawns ONE zombie per 0.45..1.6 s and never holds more than 16
    // alive; the dead arrive in knots over a few seconds instead of all at once.
    // The refiller (v3.5, owner 2026-12-19: "make sure it always spawns up to 100 regardless how
    // many are remembered"): the living count is ALWAYS topped up to the Zombie Count, memory on or
    // off — the cap counts living zombies only and the memories (g_recs) never consume it. The ring
    // is 100-150 m out (out of sight, nothing pops in at your feet; v0.3.13 moved it in from 230-270
    // so the models actually stream); the dead you left still sleep
    // as records and return where they fell (the recall job), and discovery/regrowth keep forming
    // new knots ahead. What changed: with Zombie Memory ON there used to be NO refiller at all, so
    // the living count stalled far below the cap (the owner's "13 of 100 ... no zombies") — the
    // discovery gate self-blocked, because the few living zombies trailing you (engine noise) keep
    // the area "known". The reservation below keeps the SAME promise the vehicles got (v3.5): fresh
    // spawns fill the cap MINUS the memories that are in range, so the old dead are never starved
    // out by fresh ring spawns — drive back to where they fell and they return (owner: "the old ones
    // if you drive there should spawn/get visible"). zomPendingCount is the number of sleeping
    // memories within wake range; the reservation is capped at the count setting, and the recall job
    // claims it (recallBatch fills to the full cap, exactly like vehRecallBatch does for vehicles).
    const int resZom = (g_zomMemory && exists(p))
        ? std::min(g_zombieCount, zomPendingCount(coords(p))) : 0;
    // v0.3.9: in-flight zombie creates (fresh, wave and recall alike) count toward the cap exactly
    // like the living ones, so the manager does not post a fresh zombie job while the pipeline is
    // already building the dead that will fill it.
    if (g_zombiesOn && g_tNow >= nextZomJob && aliveNow + pendingZoms() < g_zombieCount - resZom && !g_zomJobPending) {
        g_zomBudget = spawnBudget(std::min(12, g_zombieCount - resZom - aliveNow - pendingZoms()));  // v3.6: 7 -> 12
        if (postJob("Dead City: zombies", zomJobFn)) {
            g_zomJobPending = true;
            g_zomJobAt = g_tNow;
            nextZomJob = g_tNow + pace;  // v3.6: 0.5 -> 0.25 s; v3.8: 1.5 s while the game stalls
        }
    }
    // Zombie memory housekeeping (2 s) and the paced re-enable of sleeping records.
    static double nextMemory = 0, nextRecall = 0;
    if (!busy && g_zomMemory && (g_zombiesOn || g_wavesOn) && exists(p) && g_tNow >= nextMemory) {
        nextMemory = g_tNow + 2.0;
        memoryPass(coords(p));
    }
    if (g_zomMemory && (g_zombiesOn || g_wavesOn) && !g_recs.empty() && g_tNow >= nextRecall && !g_recallJobPending) {
        bool anyNear = false;  // only post the job when a record is actually in re-enable range
        const Vector3 pc = coords(p);
        for (const ZRec& r : g_recs)
            if (dist(r.pos, pc) <= kRecWakeR) { anyNear = true; break; }
        if (anyNear) {
            g_recallBudget = spawnBudget(std::min(12, (int)g_recs.size()));  // v3.6: 7 -> 12
            if (postJob("Dead City: recall", recallJobFn)) {
                g_recallJobPending = true;
                g_recallJobAt = g_tNow;
                // v3.8: a recall job that brought nothing back (everything in range is waiting out of
                // sight, or the caps are full) waits kRecallIdle instead of the busy 0.25 s repost.
                nextRecall = g_tNow + (g_recallMade ? spawnPace(0.25) : kRecallIdle);
            }
        }
    }
}

// ---------------------------------------------------------------- clearing
int clearCars() {
    int n = 0;
    for (Car& c : g_cars) {
        if (c.adopted) releaseAdopted(c.v, c.openDoor);  // v0.3.12: hand the game's car back as we found it
        else if (deleteEntity(c.v)) ++n;
    }
    g_cars.clear();
    g_carsAlive = 0;
    discardVrecs(0);  // the memories go with the spawns (v2.5)
    return n;
}
int clearTraffic() {
    int n = 0;
    for (Traf& t : g_traf)
        if (deleteEntity(t.v)) ++n;
    g_traf.clear();
    g_trafAlive = 0;
    discardVrecs(1);
    return n;
}
int clearBlocks() {
    int n = 0;
    for (Block& b : g_blocks) {
        if (exists(b.car) && deleteEntity(b.car)) ++n;
        for (int k = 0; k < b.nProps; ++k)
            if (exists(b.props[k]) && deleteEntity(b.props[k])) ++n;
    }
    g_blocks.clear();
    g_blocksAlive = 0;
    discardVrecs(2);
    return n;
}
int clearZoms() {
    int n = 0;
    for (Zom& z : g_zoms)
        if (deleteEntity(z.p)) ++n;
    g_zoms.clear();
    g_zomsAlive = 0;
    g_zomsDown = 0;
    g_recs.clear();   // clearing the spawns clears the memories with them (v2.4)
    g_vrecs.clear();  // ...and the vehicle memories with those (v2.5)
    spotInvalidate();
    return n;
}

// ---------------------------------------------------------------- deferred clearing (v3.8)
// A clear that runs while a spawn job is waiting inside the game's create task deletes the entities
// and empties the vectors that job is about to write through — the "addon local.deadcity faulted in
// job (access violation)" the owner's log caught twice (once 200 ms after the master switch went off,
// exactly when handBack() clears). So every clear that the menu or the restore window asks for goes
// through wantClear() and is applied here, by the tick, the moment no job is in flight. Asking twice
// is free, and handBack()/restorePass re-ask every second, so a queued clear is never lost — at worst
// the street empties one frame later than it used to.
void clearWantPass() {
    if (!g_clearWant || jobBusy()) return;
    const int want = g_clearWant;
    g_clearWant = 0;
    if (want & kClearCars) clearCars();
    if (want & kClearTraf) clearTraffic();
    if (want & kClearBlocks) clearBlocks();
    if (want & kClearZoms) clearZoms();
    if (want & kClearZomRecs) { g_recs.clear(); spotInvalidate(); }
    if (want & kClearVehRecs) { g_vrecs.clear(); spotInvalidate(); }
}
// v0.3.12: true when no Dead City spawn AND no memory of one is left — the state a fresh enable
// starts from. The deferred-reset completion (the tick) waits for this before prefilling.
bool spawnsEmpty() {
    return g_cars.empty() && g_traf.empty() && g_blocks.empty() && g_zoms.empty()
        && g_recs.empty() && g_vrecs.empty();
}

// ---------------------------------------------------------------- menu callbacks
// The effect toggles below always track their state (the g_* flags), even while the master switch
// is off — Kerosene delivers saved values at registration and the flags have to be right for
// applyAll() when the user flips Enable on. Only the ACTING half is gated on the master switch:
// while Dead City is paused nothing touches the game. The pure settings (counts, radii, states,
// speeds) are never gated, so their saved values stay in sync while the page is hidden.
void setItemsVisible(bool on) {
    for (KeroItem it : g_pageItems) g_api->item_set_visible(C, it, on ? 1 : 0);
}

// Hand the game back: remove every spawn, release the world holds, the clock, the weather and the
// police. The feature flags and toggles are NOT touched — the master switch pauses Dead City, it
// does not forget the settings; flipping it back on runs applyAll() from the flags.
void handBack() {
    g_resetPending = false;  // v0.3.12: disabling cancels any pending fresh-reset (the clear below covers it)
    // v0.3.18: clear the post-load release watcher (a disable is not a load). g_holdBoxes is KEPT —
    // the post-load release (postLoadReleasePass) re-enables those exact boxes after a save load.
    g_loadSeen = false; g_loadReleaseDone = false; g_loadSettleSince = 0;
    releaseWorld();
    nightOff();
    fogRelease();
    policeGive();
    // v3.8: with a spawn job in flight the clear is QUEUED, not run here (see clearWantPass) — this
    // exact callback landing mid-spawn-task is what produced the two job access violations. The
    // restore window below re-asks every second, so the street empties as soon as the worker is quiet.
    if (jobBusy()) wantClear(kClearAll);
    else {
        clearCars();
        clearTraffic();
        clearBlocks();
        clearZoms();
    }
    prefillStop();  // v3.8: paused — the next enable starts its own prefill
    g_hasDiscover = false;  // a fresh enable seeds fresh knots (the records went with the clear)
    g_lastRegrow = 0;
    // A short restore window (restorePass): for the next few seconds it re-checks the police release
    // and re-asks the straggler clear once a second, so anything that slipped through the hand-back
    // above is caught. v0.3.13: it no longer re-fires the WORLD release (releaseWorld) every second —
    // that burst was racing save-load teardowns (the 0x80000003 crash). The one-shot release above
    // already ran; traffic re-populates from it + the game's own reseeding, and loading a save
    // restores the world outright (the recommended way back).
    g_restoreUntil = g_tNow + 20.0;
    g_nextRestore = g_tNow;  // re-check on the very next tick, then every second
    dcLog(KEROSENE_LOG_INFO,
          "Dead City: world released — traffic/peds return on their own (load your last save for the instant way back); checking police + stragglers for 20 s");
    // v0.3.10 diagnostic: how many async creates are still pinned/in flight at the moment of disable.
    // These are reaped by the collector as they land (deleted, since the city is handed back); if a
    // load happens right after a disable the transition gate in deadCityTick keeps Dead City off the
    // game's natives until the world settles. The count tells the crash report what was outstanding.
    if (!g_pending.empty()) {
        char msg[112];
        snprintf(msg, sizeof msg,
                 "Dead City: disabled with %d create(s) still in flight (%d active) - collector reaps them as they land",
                 (int)g_pending.size(), activeCreates());
        dcLog(KEROSENE_LOG_INFO, msg);
    }
}

// (Re)apply whatever the current flags say — runs when the master switch goes on. nightOn and
// fogApply are idempotent (the original hour and weather are captured only once), so re-applying
// an already-applied effect is harmless. Spawns, the world holds, the police hold and the zombie
// passes all follow from the flags in the tick itself.
void applyAll() {
    g_restoreUntil = 0;  // the addon is back on: cancel any pending world-release re-assertion
    // v0.3.18: a fresh session — clear the post-load release watcher and the recorded generator boxes
    // (this session records its own; the release at its disable re-enables them).
    g_loadSeen = false; g_loadReleaseDone = false; g_loadSettleSince = 0;
    g_holdBoxes.clear();
    // v0.3.12 — the fresh reset (owner: enable -> disable -> enable "SHOULD RESET EVERYTHING NOTHING
    // REMEMBERED NOTHING SPAWNED LIKE A FRESH ENABLE"). A disable that landed while a spawn job was in
    // flight QUEUED its clear (handBack -> wantClear) instead of running it; the old code threw that
    // queue away (g_clearWant = 0), so the previous session's spawns AND its memories survived the
    // re-enable — the counts read as met, no fresh prefill ran, and the old dead/cars were still out
    // there. Now: if anything from the last session is still around (a spawn, a memory, or a queued
    // clear), queue the FULL clear and set g_resetPending. The tick applies the clear the moment the
    // worker is quiet, the collector reaps any create that lands meanwhile (it deletes instead of
    // adopting while g_resetPending is set), and the prefill starts only once every spawn and memory
    // is gone. managerPass is gated on g_resetPending, so nothing spawns into a half-cleared city.
    const bool dirty = !g_cars.empty() || !g_traf.empty() || !g_blocks.empty() || !g_zoms.empty()
                    || !g_recs.empty() || !g_vrecs.empty() || g_clearWant != 0;
    if (dirty) {
        wantClear(kClearAll);  // clearZoms (in the mask) clears both memory stores with it
        g_resetPending = true;
        g_resetAt = g_tNow;
        dcLog(KEROSENE_LOG_INFO, "Dead City: re-enabled with the last session still around - finishing a full reset before the prefill");
    } else {
        g_clearWant = 0;
        g_resetPending = false;
    }
    // v3.8 (owner, 2026-12-19: "when i enable it it should PREFILL the area around the player with
    // cars/zombies roadblock etc"): the first stretch of spawns after Enable works close in — cars
    // and traffic from 25 m out to the configured radius, roadblocks 40..140 m, the dead across the
    // whole 30..250 m neighbourhood. managerPass ends the phase when the counts are met or after
    // kPrefillSec; the steady no-pop-in bands (180..230 parked/roadblocks, 150+ traffic, 100..150 zombies; v0.3.17) then apply again, so driving
    // never catches a car appearing in front of the camera. v0.3.12: the prefill waits for a deferred
    // reset to finish (the tick calls prefillStart when the reset completes).
    if (!g_resetPending) prefillStart();
    if (g_emptyStreets) {
        g_nextSweep = g_tNow + 1.0;
        sweepAmbient();  // one clear now, then the tick's 2 s sweep keeps it that way
    }
    if (g_night) nightOn();
    if (g_fogOn) fogApply();
    g_psyCap = false;  // the lock re-captures what the characters have now (they moved while paused)
}

void onMaster(void*, int32_t v) {
    const bool on = v != 0;
    if (g_masterOn == on) return;
    g_masterOn = on;
    if (!on) handBack();  // paused: the game is handed back, the settings are remembered
    else applyAll();      // running: whatever the feature toggles say comes to life
    setItemsVisible(on);  // off: the page shows the one switch that brings everything back
    // v3.2: the disable notify sets the expectation — the world release is complete, but the game's
    // population reseeds on its own schedule, so the streets can look quiet for a moment. The owner
    // kept re-enabling before the ambient traffic came back ("no NORMAL traffic appears ???").
    // v3.6 (owner, 2026-12-19): after a long enable the sweep has emptied the area and the game
    // reseeds slowly — loading the last save is the reliable, instant way to get the living city
    // back, so the notice now says so.
    dcNotify(on ? "Dead City: enabled"
                        : "Dead City: disabled — the city is coming back. Traffic and pedestrians "
                          "resume on their own; if the streets look quiet, drive a little, give it a "
                          "moment, or LOAD YOUR LAST SAVE to bring the living city back at once.");
}

void onEmpty(void*, int32_t v) {
    const bool on = v != 0;
    const bool was = g_emptyStreets;
    g_emptyStreets = on;                   // tracked even while the master is off (saved values)
    if (!g_masterOn || was == on) return;  // paused, or nothing actually changed
    if (on) {
        g_nextSweep = g_tNow + 1.0;
        sweepAmbient();  // one clear now, then a sweep every 2 s keeps it that way
        dcNotify("Dead City: Empty Streets on");
    } else {
        releaseWorld();
        dcNotify("Dead City: Empty Streets off");
    }
}

// v3.4: "Sweep Random Events" — whether the Empty Streets sweep also removes the game's random
// street scenes (type-0 peds). Tracked even while the master is off (a saved value can arrive then);
// switching it on while the city is running sweeps at once, like Empty Streets does.
void onSweepEvents(void*, int32_t v) {
    const bool on = v != 0;
    const bool was = g_sweepEvents;
    g_sweepEvents = on;
    if (!g_masterOn || was == on) return;
    if (on && g_emptyStreets) { g_nextSweep = g_tNow + 1.0; sweepAmbient(); }  // clear the scenes now
}

// v3.8: "Keep Original Parked Cars" (owner, 2026-12-19: "is there a way you do only remove TRAFFIC and
// not PARKED CARS from the original game??"). ON = the parked-vehicle density is left to the game and
// the sweep adopts its empty parked cars; OFF = holdWorld zeroes the parked density again and the
// fresh-spawn jobs supply the Parked Car Count themselves (the pre-3.8 behaviour). Tracked while the
// master is off like every other feature flag; the sweep keeps running on its own cadence either way.
void onKeepParked(void*, int32_t v) {
    const bool on = v != 0;
    const bool was = g_keepParked;
    g_keepParked = on;
    if (!g_masterOn || was == on) return;
    if (on) {
        g_nextSweep = g_tNow + 1.0;  // adopt what is standing on the streets right now
        dcNotify("Dead City: keeping the game's parked cars (only the traffic goes)");
    } else {
        // The cars we ADOPTED belong to the game: drop them from our list (forgotten, never deleted —
        // the game takes its own car back whenever it likes) so the Parked Car Count is honest again
        // and our own spawner supplies what comes next.
        int dropped = 0;
        for (size_t i = 0; i < g_cars.size();) {
            if (g_cars[i].adopted) { releaseAdopted(g_cars[i].v, g_cars[i].openDoor); g_cars.erase(g_cars.begin() + i); ++dropped; }
            else ++i;
        }
        if (dropped) spotInvalidate();  // their spots are the game's business again
        dcNotify("Dead City: the parked fleet is the game's again — Dead City spawns its own cars from now on");
    }
}

// The spawns belong to an empty city: switching Parked Cars, Abandoned Traffic, Police Roadblocks,
// Wandering Zombies or Dynamic Waves on switches Empty Streets on too, so no live drivers or
// pedestrians share the streets with them. Switching Empty Streets back off is never undone; it is
// only turned on here.
void ensureEmpty() {
    if (g_emptyStreets) return;
    if (g_itEmpty) g_api->item_set_toggle(C, g_itEmpty, 1);
    onEmpty(nullptr, 1);  // runs it here if the toggle did not call back
}

void onNight(void*, int32_t v) {
    g_night = v != 0;               // tracked even while the master is off
    if (!g_masterOn) return;
    if (g_night) nightOn(); else nightOff();
}
void onCars(void*, int32_t v) {
    g_carsOn = v != 0;
    if (!g_masterOn) return;
    if (g_carsOn) ensureEmpty();
    else wantClear(kClearCars);        // v3.8: deferred while a spawn job is inside the game's task
}
void onTraffic(void*, int32_t v) {
    g_trafficOn = v != 0;
    if (!g_masterOn) return;
    if (g_trafficOn) ensureEmpty();
    else wantClear(kClearTraf);
}
void onBlocks(void*, int32_t v) {
    g_blocksOn = v != 0;
    if (!g_masterOn) return;
    if (g_blocksOn) ensureEmpty();
    else wantClear(kClearBlocks);
}
void onBlockCount(void*, int32_t v) { g_blockCount = v; }
void onZombies(void*, int32_t v) {
    g_zombiesOn = v != 0;
    if (!g_masterOn) return;
    if (g_zombiesOn) ensureEmpty();
    else if (!g_wavesOn) wantClear(kClearZoms);  // wave zombies stay while Dynamic Waves is on
}
void onWaves(void*, int32_t v) {
    g_wavesOn = v != 0;
    if (!g_masterOn) return;
    if (g_wavesOn) {
        ensureEmpty();
        dcNotify("Dead City: Dynamic Waves on — noise (shots, horn, engine) and detection draw the dead");
    } else if (!g_zombiesOn) clearZoms();
}
void onZomMemory(void*, int32_t v) {
    g_zomMemory = v != 0;              // tracked even while the master is off
    if (!g_masterOn) return;
    if (g_zomMemory) g_hasDiscover = false;  // fresh seeds for the new mode (memoryPass reseeds)
    else g_recs.clear();                       // memory off: what is forgotten is gone; the legacy refill takes over
}
void onVehMemory(void*, int32_t v) {
    g_vehMemory = v != 0;             // tracked even while the master is off
    if (!g_masterOn) return;
    if (!g_vehMemory) g_vrecs.clear();  // memory off: the remembered vehicles are forgotten; fresh spawns take over
}
void onPsyLock(void*, int32_t v) {
    g_lockPsych = v != 0;             // tracked even while the master is off
    g_psyCap = false;                 // re-capture on the next pass: the game may have moved the score meanwhile
}
void onPsyWho(void*, int32_t v) {
    g_psyWho = v;
    g_psyCap = false;                 // the new selection captures what it holds now
}
// The Lock Score row: empty = keep whatever the character has when the lock engages; a decimal
// number (optionally negative) forces that score, clamped to the game's own -100..+10 band.
// Unparseable text = back to "the current one" + one warning (the WaterGun hash-row shape).
void onPsyManual(void*, const char* v) {
    g_psyHasManual = false;
    g_psyManual[0] = 0;
    if (v && *v) {
        char* end = nullptr;
        const double d = strtod(v, &end);
        if (end && end != v) {
            const double cl = d < -100.0 ? -100.0 : d > 10.0 ? 10.0 : d;
            g_psyHasManual = true;
            g_psyManualScore = (float)cl;
            snprintf(g_psyManual, sizeof g_psyManual, "%.0f", cl);
            if (g_itPsyManual) g_api->item_set_text(C, g_itPsyManual, g_psyManual);  // normalise the shown text
            g_psyCap = false;  // re-engage at the new score
            return;
        }
        queueMsg(KEROSENE_LOG_WARNING, "psychometer: \"%s\" is not a number — the lock keeps the current score", v);
    }
    g_psyCap = false;
}
void onZomRegrow(void*, int32_t v) { g_zomRegrow = v != 0; }  // pure flag: memoryPass reads it
void onWaveSize(void*, int32_t v) { g_waveSize = v; }
void onWaveCooldown(void*, int32_t v) { g_waveCooldown = v; }
void onFog(void*, int32_t v) {
    g_fogOn = v != 0;               // tracked even while the master is off
    if (!g_masterOn) return;
    if (g_fogOn) {
        fogApply();
        dcNotify("Dead City: fog locked in");
    } else {
        fogRelease();
        dcNotify("Dead City: weather handed back");
    }
}
void onFogType(void*, int32_t v) {
    g_fogType = v;
    // Re-force the new type; the game's own weather stays saved for the hand-back. Gated on the
    // master: a saved value can arrive while Dead City is paused (Kerosene's restore queue) —
    // a paused addon forces nothing.
    if (g_masterOn && g_fogOn) fogApply();
}
void onPolice(void*, int32_t v) { g_policeCars = v != 0; }
void onHear(void*, int32_t v) { g_hearShots = v != 0; }
void onHearEngines(void*, int32_t v) { g_hearEngines = v != 0; }
void onEngineRadius(void*, int32_t v) { g_engineRadius = v; }
void onHearRuns(void*, int32_t v) { g_hearRuns = v != 0; }
void onRunRadius(void*, int32_t v) { g_runRadius = v; }
void onWhistleRadius(void*, int32_t v) { g_whistleRadius = v; }
void onCarCount(void*, int32_t v) { g_carCount = v; }
void onCarRadius(void*, int32_t v) { g_carRadius = v; }
void onTrafficCount(void*, int32_t v) { g_trafficCount = v; }
void onTrafficRange(void*, int32_t v) { g_trafficRange = v; }
void onZomCount(void*, int32_t v) { g_zombieCount = v; }
void onZomRateMale(void*, int32_t v) { g_zomRate[0] = v; }
void onZomRateFemale(void*, int32_t v) { g_zomRate[1] = v; }
void onZomRateFat(void*, int32_t v) { g_zomRate[2] = v; }
void onAggro(void*, int32_t v) { g_aggroRadius = v; }
void onZomVision(void*, int32_t v) { g_zomVision = v != 0; }
void onNoise(void*, int32_t v) { g_noiseRadius = v; }
void onRarity(void*, int32_t v) { g_policeRarity = v; }
void onCarState(void*, int32_t v) { g_carState = v; }
void onZomSpeed(void*, int32_t v) { g_zombieSpeed = v; }
void onClear(void*) {
    // v3.8: while a spawn job waits inside the game's create task the clear is QUEUED (the job holds a
    // reference to the list being emptied — the two job access violations of the 22:16 log). The tick
    // runs it the moment the worker is quiet; the restore window re-asks, so it cannot be lost.
    if (jobBusy()) {
        wantClear(kClearAll);
        dcNotify("Dead City: clearing as soon as the spawn in flight lands");
        return;
    }
    const int n = clearCars() + clearTraffic() + clearBlocks() + clearZoms();
    char msg[96];
    snprintf(msg, sizeof msg, "Dead City: removed %d spawned entities", n);
    dcNotify(msg);
}

// The factory defaults for every setting global — used by init (a re-init starts clean) and by
// onReset. Keep in sync with the default literals in the g_reset table during registration.
void resetDefaults() {
    g_emptyStreets = g_sweepEvents = g_carsOn = g_trafficOn = g_blocksOn = g_zombiesOn = g_wavesOn = true;
    g_keepParked = true;        // v3.8: only the traffic goes — the game's parked cars stay (and get adopted)
    g_night = g_fogOn = false;  // the optional mood: night and fog start OFF (owner, 2026-12-16)
    g_policeCars = g_zomVision = g_hearShots = g_hearEngines = g_hearRuns = true;
    g_zomMemory = true;         // the dead belong to places (v2.4)
    g_zomRegrow = true;         // ...and a cleared area slowly gets new dead (v0.3.16: default ON)
    g_vehMemory = true;         // the vehicles belong to the city too (v2.5)
    g_lockPsych = true;         // ...and the criminal profile stops moving (v2.5)
    g_psyWho = 0;               // both characters
    g_psyManual[0] = 0;         // no manual score: whatever the characters have
    g_psyHasManual = false;
    g_psyCap = false;
    g_fogType = 1;       g_carCount = 100;    g_carRadius = 200;    g_carState = 0;
    g_policeRarity = 50; g_trafficCount = 150; g_trafficRange = 1; g_blockCount = 3;    g_zombieCount = 150;
    g_zomRate[0] = 50;   g_zomRate[1] = 50;   g_zomRate[2] = 5;
    g_aggroRadius = 15;  g_noiseRadius = 500; g_engineRadius = 180; g_runRadius = 100; g_whistleRadius = 50;
    g_zombieSpeed = 1;   g_waveSize = 8;      g_waveCooldown = 20;
}

void onReset(void*) {
    // Factory reset: master off, every feature switch on except night and fog (the optional
    // mood) — those come back off — and every setting back to its default.
    // The
    // item_set_* calls below update the page and values.ini but do NOT call this addon's
    // callbacks — Kerosene delivers those only for saved values (its restore queue) and user
    // edits (addons.cpp api_item_set_*) — so every global is assigned right here as well.
    g_masterOn = false;
    resetDefaults();
    for (const ResetItem& r : g_reset) {
        if (!r.it) continue;
        if (r.kind == 0) g_api->item_set_toggle(C, r.it, r.def);
        else if (r.kind == 1) g_api->item_set_int(C, r.it, r.def);
        else if (r.kind == 3) g_api->item_set_text(C, r.it, "");  // text rows reset to empty
        else g_api->item_set_list(C, r.it, r.def);
    }
    handBack();
    setItemsVisible(false);  // the page matches the master being off
    dcNotify("Dead City: reset to defaults — flip Enable Dead City to run it again");
    // (night and fog come back OFF: the optional mood.)
}
void onEffectsOff(void*, const KeroEventV1*) {
    // "Turn Everything Off": the explicit everything-off. Hand the game back, switch the master
    // off, and reset every feature toggle AND its flag to off, so the page starts from a clean
    // slate instead of half-applied. The master flag goes first: the callbacks Kerosene delivers
    // from the item_set_toggle calls below then track state but act on nothing.
    g_masterOn = false;
    handBack();
    g_emptyStreets = g_night = g_carsOn = g_trafficOn = g_blocksOn = g_zombiesOn = g_wavesOn = g_fogOn = false;
    g_zomMemory = g_zomRegrow = g_vehMemory = g_lockPsych = false;
    g_psyCap = false;
    setItemsVisible(false);
    if (g_itEmpty) g_api->item_set_toggle(g_api->context, g_itEmpty, 0);
    if (g_itNight) g_api->item_set_toggle(g_api->context, g_itNight, 0);
    if (g_itCars) g_api->item_set_toggle(g_api->context, g_itCars, 0);
    if (g_itTraffic) g_api->item_set_toggle(g_api->context, g_itTraffic, 0);
    if (g_itBlocks) g_api->item_set_toggle(g_api->context, g_itBlocks, 0);
    if (g_itVehMemory) g_api->item_set_toggle(g_api->context, g_itVehMemory, 0);
    if (g_itZombies) g_api->item_set_toggle(g_api->context, g_itZombies, 0);
    if (g_itWaves) g_api->item_set_toggle(g_api->context, g_itWaves, 0);
    if (g_itZomMemory) g_api->item_set_toggle(g_api->context, g_itZomMemory, 0);
    if (g_itZomRegrow) g_api->item_set_toggle(g_api->context, g_itZomRegrow, 0);
    if (g_itPsych) g_api->item_set_toggle(g_api->context, g_itPsych, 0);
    if (g_itFog) g_api->item_set_toggle(g_api->context, g_itFog, 0);
    if (g_itMaster) g_api->item_set_toggle(g_api->context, g_itMaster, 0);
}

// Status rows: cached counters only, fast (they run every frame the row is on screen).
void txtCars(void*, char* out, uint32_t cap) {
    if (!g_carsOn) { snprintf(out, cap, "off"); return; }
    if (g_vehMemory)
        snprintf(out, cap, "%d of %d parked · %d remembered", g_carsAlive, g_carCount, vrecsOf(0));
    else
        snprintf(out, cap, "%d of %d parked", g_carsAlive, g_carCount);
}
void txtTraffic(void*, char* out, uint32_t cap) {
    if (!g_trafficOn) { snprintf(out, cap, "off"); return; }
    if (g_vehMemory)
        snprintf(out, cap, "%d of %d abandoned · %d remembered", g_trafAlive, g_trafficCount, vrecsOf(1));
    else
        snprintf(out, cap, "%d of %d abandoned", g_trafAlive, g_trafficCount);
}
void txtBlocks(void*, char* out, uint32_t cap) {
    if (!g_blocksOn) { snprintf(out, cap, "off"); return; }
    if (g_vehMemory)
        snprintf(out, cap, "%d of %d set up · %d remembered", g_blocksAlive, g_blockCount, vrecsOf(2));
    else
        snprintf(out, cap, "%d of %d set up", g_blocksAlive, g_blockCount);
}
void txtZoms(void*, char* out, uint32_t cap) {
    if (!g_zombiesOn && !g_wavesOn) {
        snprintf(out, cap, "off");
        return;
    }
    if (g_zomMemory)
        snprintf(out, cap, "%d of %d wandering · %d down · %d remembered",
                 g_zomsAlive, g_zombieCount, g_zomsDown, (int)g_recs.size());
    else
        snprintf(out, cap, "%d of %d wandering · %d down", g_zomsAlive, g_zombieCount, g_zomsDown);
}
void txtWorld(void*, char* out, uint32_t cap) {
    snprintf(out, cap, "streets %s · night %s · fog %s · waves %s · police 1 in %d",
             g_emptyStreets ? "empty" : "normal", g_night ? "locked" : "free", g_fogOn ? "on" : "off",
             g_wavesOn ? "on" : "off", g_policeRarity);
}

// The per-frame simulation. Identical in both builds: the Kerosene addon's register_tick calls it,
// the standalone build's main script fiber calls it. dt is the real frame time in seconds.
// v0.3.10: a save/load (or scene-streaming) transition is in progress. While it is, Dead City calls NO
// game natives at all — see the gate in deadCityTick below.
bool g_loading = false;
// v0.3.17: the player ped is gone (world teardown) — the second transition signal, see the tick gate.
bool g_pedGone = false;

void deadCityTick(double dt) {
    g_tNow += dt;
    // v0.3.13 — the load-save crash fix (owner, 2026-12-20: "LOADING A SAVE GAME AFTER
    // ENABLE/DISABLE THE DEADCITY MOD IT CRASHES ... WITHOUT IT WORKS", and the A/B test: the plugin
    // loaded but DISABLED still crashed on load; remove DeadCity.asi and loads work). A disabled and
    // idle Dead City now calls NO game natives at all. With the master off, no creates in flight, the
    // restore window expired and no clear queued there is nothing left to do — and the always-on tick
    // (even just the load probes, and above all the restore window's world-release natives) was firing
    // into the very world the game was tearing down to load a save (the 0x80000003 assert in game
    // script code, caught mid-burst in ViceHook-crash.txt). Returning here keeps a paused mod inert.
    // drainMsgs only reaches the Kerosene/ViceHook log, never the game, so it stays safe.
    if (!g_masterOn && g_pending.empty() && g_restoreUntil <= g_tNow && g_clearWant == 0) {
        // v0.3.18 — a lightweight load watcher, throttled (READS only, every 0.5 s). The v0.3.13
        // crash was the restore window's per-second world-release WRITES racing a load teardown, not
        // these probes; the owner's empty-world-after-load report (no traffic, no NPCs, only a police
        // car) needs Dead City to notice the load and re-assert the release once it settles. While
        // loading or the ped is gone: stay silent, no writes. Once settled: postLoadReleasePass may
        // fire the one-shot release (3 s of settling required — see its definition).
        static double nextProbe = 0;
        if (g_tNow >= nextProbe) {
            nextProbe = g_tNow + 0.5;
            const bool wasLoading = g_loading;
            g_loading = DLC::GET_IS_LOADING_SCREEN_ACTIVE() || STREAMING::IS_LOAD_SCENE_ACTIVE();
            const bool pedGone = !exists(me());
            g_pedGone = pedGone;
            if (g_loading) {
                if (!wasLoading) {
                    g_loadSeen = true; g_loadReleaseDone = false; g_loadSettleSince = 0;  // arm the one-shot
                    dcLog(KEROSENE_LOG_INFO, "Dead City: load detected (idle) - will re-assert the world release once it settles");
                }
                g_loadSettleSince = 0;  // not settled yet
            } else if (pedGone) {
                g_loadSettleSince = 0;  // world not settled
            } else {
                postLoadReleasePass();  // settled: maybe fire the one-shot release
            }
        }
        drainMsgs();
        return;
    }
    const bool wasLoading = g_loading;
    g_loading = DLC::GET_IS_LOADING_SCREEN_ACTIVE() || STREAMING::IS_LOAD_SCENE_ACTIVE();
    if (g_loading && !wasLoading) {
        dcLog(KEROSENE_LOG_INFO, "Dead City: load/transition detected - going silent until the world settles");
        // v0.3.18: arm the one-shot post-load world release (fires once, 3 s after the world settles).
        g_loadSeen = true; g_loadReleaseDone = false; g_loadSettleSince = 0;
    }
    // v0.3.17 — the player ped is the SECOND transition signal. A save/load tears the world down BEFORE
    // the loading screen appears (the v0.3.13 race), so the probe above can miss the window and Dead
    // City's natives fire into a dying world — the 0x80000003 assert in game script code the owner hit on
    // 0.3.16 with NO load line in the log (the crash landed mid-drive, right after the world was already
    // being torn down for the load). During teardown the player ped is gone; while it is, the world is not
    // settled, so Dead City goes silent for the frame. g_tNow still advances above, so no timer pile-up
    // fires when it settles. exists(me()) is the same proven-safe pattern every spawn batch uses.
    const bool pedGone = !exists(me());
    if (pedGone != g_pedGone) {
        g_pedGone = pedGone;
        if (pedGone) dcLog(KEROSENE_LOG_INFO, "Dead City: player ped gone - world not settled, going silent");
    }
    drainMsgs();
    // v0.3.10 — the enable -> disable -> LOAD crash fix. The owner's controlled test: DeadCity enabled
    // then disabled then LOAD crashes (0x80000003 in game script code), Kerosene-alone loads fine. The
    // 20 s restore window (restorePass) and the create collector were firing world natives while the
    // game tore the world down to load the save. While a load is in progress Dead City goes completely
    // silent; everything resumes on the first settled frame. v0.3.17 adds the player-ped signal to the
    // same gate (a teardown that starts before the loading screen appears). g_tNow still advances above,
    // so no timer pile-up fires the moment the load clears.
    if (g_loading || pedGone) return;
    clearWantPass();  // v3.8: apply any clear the menu asked for, once no spawn job is in flight
    // v0.3.9: the async create pipeline's collector runs on the UI fiber and MUST NOT WAIT — it adopts
    // or deletes finished creates inline (the one WAIT-heavy step, the police preset, is deferred to a
    // worker job via presetLater). It runs BEFORE the master-off return so creates that land after a
    // disable are still reaped and deleted, and the blacklist self-heal (decayBlacklist) keeps running.
    collectCreates();
    decayBlacklist();
    if (!g_masterOn) { postLoadReleasePass(); restorePass(); return; }  // paused: v0.3.18 one-shot post-load release, then the restore window
    // v0.3.12: finish a deferred fresh-reset (the re-enable landed while the last session's clear was
    // still queued behind a spawn job). clearWantPass above applied the clear the moment the worker went
    // quiet and collectCreates reaped the creates that landed meanwhile; once every spawn and memory is
    // gone, start the prefill the re-enable was waiting for. managerPass stays gated until then.
    if (g_resetPending && spawnsEmpty() && (g_pending.empty() || g_tNow - g_resetAt > kResetMax)) {
        g_resetPending = false;
        prefillStart();
        queueMsg(KEROSENE_LOG_INFO, "Dead City: fresh reset complete — prefill starting");
    }
    policeHold();             // no police response while Dead City is on
    if (g_emptyStreets) {
        holdWorld();
        if (g_tNow >= g_nextCops) { g_nextCops = g_tNow + 0.75; holdCopsAndTransit(); }
        if (g_tNow >= g_nextHold) { g_nextHold = g_tNow + 1.0; holdRoadPopulation(); }
        if (g_tNow >= g_nextSweep) { g_nextSweep = g_tNow + 2.0; sweepAmbient(); }
        firePass();  // no fire department: fires near the player out, once a second
    }
    nightHold();
    fogHold();
    psyLockPass();  // the criminal profile stays where the lock says (Kerosene's recipe)
    if (g_zombiesOn || g_wavesOn) {
        shotCheck();
        deathPass();  // every frame: a dead zombie falls the leonida way, instantly, whatever killed it
        runOverPass();  // every frame: a moving car puts zombies down (anti-knockdown would not)
        whistlePass();  // every frame: the whistle gesture lures to where the player stood
        static double nextPass = 0;
        if (g_tNow >= nextPass) { nextPass = g_tNow + 0.5; enginePass(); runPass(); hornPass(); zomPass(); }
    }
    if (!g_resetPending) managerPass();  // v0.3.12: no spawning (or recall/waves) into a half-cleared city mid-reset
}

}  // namespace

#ifndef DC_STANDALONE
// ---------------------------------------------------------------- exports (Kerosene addon build)
extern "C" {

KEROSENE_EXPORT int32_t KEROSENE_CALL kerosene_addon_info(KeroseneAddonInfoV1* out) {
    memset(out, 0, sizeof(*out));
    out->size = sizeof(*out);
    out->abi_major = KEROSENE_ADDON_ABI_MAJOR;
    out->abi_minor = 1;
    snprintf(out->id, sizeof out->id, "local.deadcity");
    snprintf(out->name, sizeof out->name, "Dead City");
    snprintf(out->version, sizeof out->version, "%s", kDeadCityVersion);
    return KEROSENE_OK;
}

KEROSENE_EXPORT int32_t KEROSENE_CALL kerosene_addon_init(const KeroseneApiV1* api) {
    if (api->size < sizeof(KeroseneApiV1) || !KEROSENE_API_HAS(api, item_set_saved)) return KEROSENE_UNSUPPORTED_ABI;
    g_api = api;
    C = api->context;
    void* c = C;

    // init runs again when the addon is switched back on: start from a clean state. The master
    // switch starts OFF (a saved value arrives through its callback on the next tick); every
    // setting goes back to its factory default, so flipping Enable runs the full dead city.
    g_masterOn = false;
    g_resetPending = false;  // v0.3.12: a re-init starts with no pending reset
    resetDefaults();
    g_carJobPending = g_trafficJobPending = g_blockJobPending = g_zomJobPending = g_waveJobPending = false;
    g_recallJobPending = false;
    g_vehJobPending = false;
    // v0.3.9: a fresh start owns no in-flight creates and no queued presets (the collector and the
    // preset job start empty; a re-init must not inherit half-built entities from a previous run).
    g_pending.clear();
    g_presetQ.clear();
    g_presetJobPending = false;
    g_savedHour = -1;
    g_nextWave = 0;
    // v0.3.18: a re-init starts with no recorded generator boxes and no pending post-load release.
    g_holdBoxes.clear();
    g_loadSeen = false; g_loadReleaseDone = false; g_loadSettleSince = 0;
    g_nextPolice = 0;
    g_nextFire = 0;
    g_savedMaxWanted = -1;
    g_nextWhistle = 0;
    g_waveNoise = Vector3{};
    g_pageItems.clear();
    g_reset.clear();
    g_itMaster = 0;
    g_cars.clear();
    g_traf.clear();
    g_blocks.clear();
    g_zoms.clear();
    g_recs.clear();
    g_vrecs.clear();
    g_psyCap = false;
    g_hasDiscover = false;
    g_lastRegrow = 0;
    g_carsAlive = g_trafAlive = g_blocksAlive = g_zomsAlive = g_zomsDown = 0;

    api->register_tick(c, [](void*, double dt) { deadCityTick(dt); }, nullptr);
    api->subscribe(c, KEROSENE_EVENT_EFFECTS_OFF, onEffectsOff, nullptr);

    const KeroMenu page = api->menu_create(c, "Dead City");

    // reg: remember every item on the page (the master switch excepted) so switching it off can
    // hide them all at once and switching it back on shows them again.
    auto reg = [](KeroItem it) -> KeroItem {
        if (it) g_pageItems.push_back(it);
        return it;
    };
    // regFeat: a feature toggle — hidden with the page, reset to its default by the Reset button,
    // and not saved (features always start fresh at each game start). def is what the toggle
    // registers with and the Reset button restores: every feature ON, except night and fog —
    // the optional mood — which start OFF (owner, 2026-12-16; Zombie Regrowth joined the ON side
    // in v0.3.16, owner: "enable zombie regrow slso by default").
    auto regFeat = [&](KeroItem it, int def = 1) -> KeroItem {
        if (it) { g_pageItems.push_back(it); g_reset.push_back({it, 0, def}); }
        return it;
    };
    // regSaved: a saved setting — hidden with the page, marked saved, and remembered by the Reset
    // button with its factory default. kind: 0 toggle, 1 int, 2 list.
    auto regSaved = [&](KeroItem it, int kind, int def) -> KeroItem {
        if (it) { g_pageItems.push_back(it); g_reset.push_back({it, kind, def}); }
        api->item_set_saved(c, it, 1);
        return it;
    };

    // The page order is the owner's: the master switch first, then every feature toggle (all
    // switched ON by default, so flipping the master on runs the full dead city), then the
    // fine-tuning settings, then the status rows. Everything but the master hides while the
    // master is off (setItemsVisible below).
    g_itMaster = api->add_toggle(c, page, "Enable Dead City",
        "The master switch. Off, Dead City is paused: its spawns are removed, the world holds are "
        "released, the clock and the weather are handed back, the police response is restored — and "
        "the rest of this page is hidden. It ALWAYS starts OFF at every game launch — the switch state "
        "is deliberately not saved — so enable it here to run the dead city. Every feature below starts "
        "switched ON — except night and fog, the optional mood, which start off: flip this on and the "
        "full dead city runs; switch individual features off or on to taste.",
        0, onMaster, nullptr);
    // v3.6 (owner, 2026-12-19): the master is deliberately NOT item_set_saved — Dead City always
    // starts DISABLED at every game launch and the owner enables it manually. noteChange only
    // persists SAVED items, so an unsaved master never writes to values.ini and the restore queue
    // never hands a saved value back: the switch is always at its default (off) on a fresh launch.
    if (g_itMaster) g_reset.push_back({g_itMaster, 0, 0});  // the Reset button puts the master back to OFF

    reg(api->add_header(c, page, "Features"));
    g_itEmpty = regFeat(api->add_toggle(c, page, "Empty Streets",
        "No traffic, no pedestrians, no police: the random world is held at zero every frame, and every 2 s "
        "the streets are swept — ambient pedestrians within 300 m, and every vehicle within 700 m that "
        "MOVES or carries a driver. The per-frame density holds alone cannot cover "
        "every game frame, so the sweep is what keeps the streets truly empty: no cars with drivers, "
        "wherever they appear. The game's random street scenes (a cop pull-over, a biker gang, a dog "
        "walker) are swept too while the Sweep Random Events toggle below is on. Parked, empty vehicles "
        "stay — your loot. "
        "Use this instead of Kerosene's World density options — those do not know about this addon's spawns. "
        "Switching Parked Cars, Abandoned Traffic, Police Roadblocks, Wandering Zombies or Dynamic "
        "Waves on turns this on "
        "automatically, so no live drivers or pedestrians share the streets with them.",
        1, onEmpty, nullptr));
    regSaved(api->add_toggle(c, page, "Sweep Random Events",
        "Also sweeps the game's random street scenes — the cop pulling someone over, the biker gang, "
        "the person walking a dog. Those are spawned by the game's own scripts as a different "
        "population type, so the Empty Streets sweep (which removes the game's random traffic and "
        "pedestrians) would otherwise leave them standing. With this ON, every pedestrian is removed "
        "except your own, Dead City's spawns and a story mission's characters; the vehicles they left "
        "behind stay as loot, per the parked-cars rule. Switch it OFF for the old behaviour — only the "
        "game's random traffic and pedestrians are swept, and other mods' spawned characters are "
        "kept. Needs Empty Streets.",
        g_sweepEvents ? 1 : 0, onSweepEvents, nullptr), 0, 1);
    regSaved(api->add_toggle(c, page, "Keep Original Parked Cars",
        "Only the TRAFFIC goes — the game's own parked cars stay. With this ON the parked-vehicle "
        "population is left to the game (it streams, textures and collision-manages them itself), and "
        "Dead City ADOPTS the empty parked cars around you: they become part of the dead city, count "
        "toward the Parked Car Count, get the Car State dress and an occasional open door, and you can "
        "take them. This is the cheap way to a full street — those cars cost no spawn task at all, and "
        "the spawn queue is exactly what runs out while you drive fast (the half-streamed low-poly "
        "cars that vanish when hit). With this OFF the parked density is zeroed too and Dead City "
        "spawns its own cars in their place (the old behaviour). Moving traffic is held at zero "
        "either way: nobody drives. Needs Empty Streets.",
        g_keepParked ? 1 : 0, onKeepParked, nullptr), 0, 1);
    g_itNight = regFeat(api->add_toggle(c, page, "Lock Time to Night",
        "The clock is held at midnight; your original time is restored when you switch it off. "
        "The optional mood — off by default.",
        0, onNight, nullptr), 0);
    g_itFog = regFeat(api->add_toggle(c, page, "Lock Foggy Weather",
        "Sets a foggy weather and keeps it: the game's weather cycle is frozen while the toggle is on, and any "
        "weather a mission or script forces is replaced by the fog. Your weather is handed back when you switch "
        "it off. Overlaps Kerosene's own Weather menu — use one or the other. The optional mood — off by default.",
        0, onFog, nullptr), 0);
    g_itCars = regFeat(api->add_toggle(c, page, "Parked Cars",
        "Driverless cars stand around the streets near you — in real parking spots where traffic "
        "was, otherwise placed on the ground around you. They are yours to drive; far-behind ones are "
        "recycled. Switches Empty Streets on automatically, so no live traffic or pedestrians share "
        "the streets with them.",
        1, onCars, nullptr));
    regSaved(api->add_toggle(c, page, "Police Cars",
        "Some parked cars are police vehicles (lightbar and livery included), at the rarity below. They are "
        "loot only — while Dead City is enabled no police ever respond: the wanted level is kept at zero and "
        "random cops never spawn.",
        g_policeCars ? 1 : 0, onPolice, nullptr), 0, 1);
    g_itTraffic = regFeat(api->add_toggle(c, page, "Abandoned Traffic",
        "Cars left on the streets where the traffic stopped, like a city abandoned mid-rush: each "
        "spawns still on a real street — no driver, engine off, never moving on its own. They stand "
        "in the LANE to the right of their own direction of travel (v3.3), so the right-hand side of "
        "a road all faces one way and the left-hand side the other — like real two-way traffic, not "
        "a row in the middle. Ram one and it rolls like real physics; take the wheel of any of them. "
        "Distant cars are recycled and replaced; the Car State setting dresses them too. Switches "
        "Empty Streets on automatically, so the cars you see are the dead city's — never live drivers.",
        1, onTraffic, nullptr));
    g_itBlocks = regFeat(api->add_toggle(c, page, "Police Roadblocks",
        "Police roadblocks on the streets around you: a police car angled across the road behind a "
        "row of barriers, cones and drums — NO cops, no NPCs, just the cars and props. Engines off, "
        "full physics: ram them or take the police car's wheel. Switches Empty Streets on automatically.",
        1, onBlocks, nullptr));
    g_itVehMemory = regFeat(api->add_toggle(c, page, "Vehicle Memory",
        "The vehicles belong to the city, not to you: a car culled for distance (parked beyond the "
        "keep radius, traffic or roadblock beyond 300 m) is remembered — its spot, its heading, its "
        "model, its dress (burst tyre, open door, the roadblock's barrier row) — and re-forms at "
        "that exact spot when you come back within 250 m — out of sight when it matters: a record you "
        "watch up close (within 60 m) waits until you look away, but only for up to 15 s; past that a "
        "car is a speck and may appear in view. "
        "The count always stays topped up with fresh cars — a few slots are kept free so remembered "
        "vehicles still return to their exact spots when you drive back. A destroyed car is not "
        "remembered: destroyed stays destroyed. Switch off for the old behaviour: distant cars are "
        "simply gone and fresh ones spawn in their place.",
        1, onVehMemory, nullptr));
    g_itZombies = regFeat(api->add_toggle(c, page, "Wandering Zombies",
        "The three arcade zombie models wander the streets near you. They attack when you get close, "
        "and gunshots within earshot draw them towards the noise. With Zombie Memory on they persist "
        "where they are — leave and come back and the same dead are still there. Switches Empty "
        "Streets on automatically.",
        1, onZombies, nullptr));
    g_itZomMemory = regFeat(api->add_toggle(c, page, "Zombie Memory",
        "The dead belong to places, not to you: a zombie too far away (330 m) is disabled into a "
        "record — its last position, its model, whether it fell there — and re-enabled at that "
        "exact spot when you come back within 280 m — out of sight when it matters: a record you watch "
        "up close (within 80 m) waits until you look away, but only for up to 15 s; past that a zombie "
        "is a speck and may appear in view. Bodies "
        "stay where they fell across the whole city. Enabling fills the area around you (20-70 m "
        "out). The living count is always topped up to the Zombie Count on the ~100-150 m ring "
        "(ahead, out of sight), so the city always has dead in it and follows you as you "
        "move; the specific dead you left stay remembered and return to their exact spots when you "
        "come back. Switch off for the old behaviour: the dead are not remembered at all — anything "
        "past 330 m is simply gone and never returns.",
        1, onZomMemory, nullptr));
    g_itZomRegrow = regFeat(api->add_toggle(c, page, "Zombie Regrowth",
        "A cleared area slowly gets new dead: while no memories are left within 280 m of you, 1-3 fresh "
        "zombies form out of sight on the ~100-150 m ring every 2 minutes. On by default "
        "(v0.3.16) — a cleared city slowly refills even if you never move on. Switch off and the city "
        "stays depleted wherever you cleared it until you move on (Zombie Memory) or shoot (Dynamic "
        "Waves).",
        1, onZomRegrow, nullptr), 1);
    regSaved(api->add_toggle(c, page, "Zombie Vision",
        "Zombies spot you by line of sight: walls and vehicles block their view, and moving slowly "
        "(crouched or careful) halves how far they notice you. Break their line of sight and they "
        "run to the last place they saw you. Switch off to have them notice you by distance alone.",
        g_zomVision ? 1 : 0, onZomVision, nullptr), 0, 1);
    regSaved(api->add_toggle(c, page, "Hear Shots", "Gunshots you fire — and the horn you sound in a vehicle — draw nearby zombies towards the noise.", g_hearShots ? 1 : 0, onHear, nullptr), 0, 1);
    regSaved(api->add_toggle(c, page, "Engine Noise",
        "Driving is noise: zombies within the Engine Radius of your moving vehicle stop wandering and run towards it, "
        "and keep chasing while you drive. Within the Aggro Radius they attack the car.",
        g_hearEngines ? 1 : 0, onHearEngines, nullptr), 0, 1);
    g_itWaves = regFeat(api->add_toggle(c, page, "Dynamic Waves",
        "Noise calls the dead: a gunshot you fire, a horn blast, engine noise while driving — or a zombie spotting "
        "you — spawns a wave out of sight, 55 to 110 metres out and mostly behind you, running at the sound. One "
        "global cooldown (Wave Cooldown) keeps waves apart whatever the source, so driving cannot flood. Switches "
        "Empty Streets on automatically.",
        1, onWaves, nullptr));
    g_itPsych = regFeat(api->add_toggle(c, page, "Lock Psychometer",
        "The psychometer is the game's criminal profile: a score from -100 (Psycho) to +10 (Professional) "
        "that walks you down with every kill and crime, plus the Irredeemable condition on top. While this "
        "is on, the score is pinned where it stands: every movement the game makes is undone within a "
        "second — the same lock Kerosene's own Criminal Profile page uses. \"Psychometer Who\" picks the "
        "character; \"Lock Score\" optionally forces a score of your choosing (empty = keep the current "
        "one). Switch off to let the profile move as you play.",
        1, onPsyLock, nullptr));
    static const char* const kPsyWhos[] = {"Both", "Jason", "Lucia"};
    g_itPsyWho = api->add_list(c, page, "Psychometer Who", "Which character the lock holds: both, or one of them.",
                               kPsyWhos, 3, g_psyWho, onPsyWho, nullptr);
    regSaved(g_itPsyWho, 2, 0);
    g_itPsyManual = api->add_text_input(c, page, "Lock Score",
        "Optional: force the locked score to this value — a decimal number in the game's own band, -100 "
        "(Psycho) to +10 (Professional). Empty = whatever the character has when the lock engages. A "
        "forced score clears Irredeemable with it, like Kerosene's profile picker.",
        "Score (-100 to +10; empty = current)", g_psyManual, onPsyManual, nullptr);
    regSaved(g_itPsyManual, 3, 0);

    reg(api->add_header(c, page, "Settings"));
    regSaved(api->add_list(c, page, "Fog Type", "Which fog the weather is locked to.", kFogLabels, 4, g_fogType, onFogType, nullptr), 2, 1);
    regSaved(api->add_int(c, page, "Parked Car Count", "How many DRIVERLESS cars stand parked around you — the cars you loot and drive. This is NOT the total: the abandoned cars sitting on the roads are the Abandoned Traffic Count below, and roadblocks are a third kind.", g_carCount, 5, 200, 5, "%d", onCarCount, nullptr), 1, 100);
    regSaved(api->add_int(c, page, "Car Radius", "Parked cars are kept within this distance and culled beyond twice it.", g_carRadius, 60, 300, 10, "%d m", onCarRadius, nullptr), 1, 200);
    static const char* const kStates[] = {"Mixed", "Pristine", "Wrecked"};
    regSaved(api->add_list(c, page, "Car State", "Pristine repairs every car; Wrecked leaves them battered; Mixed does both.", kStates, 3, g_carState, onCarState, nullptr), 2, 0);
    regSaved(api->add_int(c, page, "Police Rarity", "One parked car in N is a police car.", g_policeRarity, 5, 500, 5, "1 in %d", onRarity, nullptr), 1, 50);
    regSaved(api->add_int(c, page, "Abandoned Traffic Count", "How many ABANDONED cars sit on the roads near you — traffic that stopped, standing in its lanes. The driverless cars parked around you are the Parked Car Count above.", g_trafficCount, 4, 200, 4, "%d", onTrafficCount, nullptr), 1, 150);
    static const char* const kRanges[] = {"Tight", "Normal", "Wide"};
    regSaved(api->add_list(c, page, "Traffic Range", "How far the abandoned traffic extends from you. Tight keeps it close (150-180 m), Normal the standard band (150-200 m), Wide lets it stretch into the distance (150-260 m). Fresh traffic never forms at your feet whatever the range.", kRanges, 3, g_trafficRange, onTrafficRange, nullptr), 2, 1);
    regSaved(api->add_int(c, page, "Roadblock Count", "How many police roadblocks are set up on the streets near you. Each one is a car plus barrier props; none of them ever contains a cop.", g_blockCount, 1, 8, 1, "%d", onBlockCount, nullptr), 1, 3);
    regSaved(api->add_int(c, page, "Zombie Count", "How many zombies may be OUT AT ONCE (default 150, max 200): the living count is always topped up to it, whether Zombie Memory is on or off. The dead arrive in paced knots rather than all at once (300 at once crashed the game in v2.2); if it stutters, lower this.", g_zombieCount, 5, 200, 5, "%d", onZomCount, nullptr), 1, 150);
    regSaved(api->add_int(c, page, "Male Zombie Rate", "Relative spawn weight of the normal male zombie (ag_beuz_m_00). The three rates are RELATIVE weights, normalized internally to 100% — any values work: 50 / 50 / 5 rolls as ~48% male / ~48% female / ~5% fat, and 70 / 80 / 30 as ~39% / ~44% / ~17%.", g_zomRate[0], 0, 100, 5, "%d%%", onZomRateMale, nullptr), 1, 50);
    regSaved(api->add_int(c, page, "Female Zombie Rate", "Relative spawn weight of the female zombie (ag_beuz_f_00) — see Male Zombie Rate.", g_zomRate[1], 0, 100, 5, "%d%%", onZomRateFemale, nullptr), 1, 50);
    regSaved(api->add_int(c, page, "Fat Male Zombie Rate", "Relative spawn weight of the fat, hulk-like male zombie (ag_beuz_m_01) — kept rare; 0 switches it off entirely.", g_zomRate[2], 0, 100, 5, "%d%%", onZomRateFat, nullptr), 1, 5);
    regSaved(api->add_int(c, page, "Aggro Radius", "Zombies attack from this distance; they lose interest beyond it.", g_aggroRadius, 5, 50, 1, "%d m", onAggro, nullptr), 1, 15);
    regSaved(api->add_int(c, page, "Noise Radius", "How far a gunshot — and the horn — carries. Default 500 m (v0.3.16): a sound anywhere around you already draws the dead.", g_noiseRadius, 30, 500, 10, "%d m", onNoise, nullptr), 1, 500);
    regSaved(api->add_int(c, page, "Engine Radius", "How far the sound of your engine carries (default 180 m).", g_engineRadius, 30, 300, 10, "%d m", onEngineRadius, nullptr), 1, 180);
    regSaved(api->add_toggle(c, page, "Footstep Noise",
        "Running is noise, and speed is the volume: crouching or walking slow stays quiet (Zombie Vision "
        "only halves how far they notice you), RUNNING draws every zombie within the Run Radius towards "
        "you — they keep chasing while you run, like the engine. The engine draws further still, a "
        "gunshot furthest of all. Does not call waves.",
        g_hearRuns ? 1 : 0, onHearRuns, nullptr), 0, 1);
    regSaved(api->add_int(c, page, "Run Radius", "How far the sound of your running carries (default 100 m) — below the engine and gunshot radii.", g_runRadius, 10, 150, 5, "%d m", onRunRadius, nullptr), 1, 100);
    regSaved(api->add_int(c, page, "Whistle Radius",
        "Aim with your weapon and press the whistle button — the pad's Y (the triangle), the game's "
        "own whistle gesture. The whistle is your voice: every living zombie within this radius of "
        "YOU runs to where you stood when you whistled. Move off afterwards and they go to that "
        "spot, not after you. How far a whistle carries.",
        g_whistleRadius, 10, 200, 5, "%d m", onWhistleRadius, nullptr), 1, 50);
    static const char* const kSpeeds[] = {"Shamble", "Slow", "Walk"};
    regSaved(api->add_list(c, page, "Zombie Speed", "How fast the horde moves.", kSpeeds, 3, g_zombieSpeed, onZomSpeed, nullptr), 2, 1);
    regSaved(api->add_int(c, page, "Wave Size", "Zombies per wave.", g_waveSize, 2, 20, 1, "%d", onWaveSize, nullptr), 1, 8);
    regSaved(api->add_int(c, page, "Wave Cooldown", "Seconds between waves.", g_waveCooldown, 5, 60, 5, "%d s", onWaveCooldown, nullptr), 1, 20);

    reg(api->add_header(c, page, "Status"));
    reg(api->add_info(c, page, "Parked Cars", "Cars spawned and still around.", txtCars, nullptr));
    reg(api->add_info(c, page, "Abandoned Traffic", "Abandoned cars sitting on the streets near you.", txtTraffic, nullptr));
    reg(api->add_info(c, page, "Police Roadblocks", "Roadblocks set up on the streets near you — cars and props, no cops.", txtBlocks, nullptr));
    reg(api->add_info(c, page, "Wandering Zombies", "Zombies spawned and still around.", txtZoms, nullptr));
    reg(api->add_info(c, page, "World", "Current holds.", txtWorld, nullptr));
    reg(api->add_action(c, page, "Clear My Spawns", "Delete every car and zombie this addon spawned, now.", onClear, nullptr));
    reg(api->add_action(c, page, "Reset Dead City Settings",
        "Factory reset: the master off, every feature switch on — night and fog off (the "
        "optional mood) — and every setting (counts, radii, "
        "rates, states, speeds) back to its default. The page hides until you flip Enable Dead "
        "City again.", onReset, nullptr));

    // The master switch starts off (a saved value has already arrived through its callback, if
    // there was one): hide the page to match, so a paused addon really shows just the one switch.
    setItemsVisible(g_masterOn);

    g_api->log(c, KEROSENE_LOG_INFO, "Dead City loaded");
    return KEROSENE_OK;
}

// Switched off or Kerosene unloading: leave the game as it was (natives only — no api calls here).
KEROSENE_EXPORT void KEROSENE_CALL kerosene_addon_shutdown(void) {
    g_masterOn = false;  // v3.1: any job still in flight sees the addon as paused and stops spawning
    g_resetPending = false;  // v0.3.12: no pending reset survives shutdown
    releaseWorld();
    nightOff();
    fogRelease();
    policeGive();
    // v3.8: with a spawn job still waiting inside the game's create task, deleting entities and emptying
    // the lists here is the same access-violation class the deferred clears fix — and there is no later
    // tick to run them. So a job in flight means the spawns are simply LEFT (the game drops them with the
    // addon; nothing of ours keeps touching them). Adopted cars are the game's own and never deleted.
    if (!jobBusy()) {
        for (Car& c : g_cars) {
            if (c.adopted) releaseAdopted(c.v, c.openDoor);  // v0.3.12: hand the game's cars back as we found it
            else deleteEntity(c.v);
        }
        for (Traf& t : g_traf) deleteEntity(t.v);
        for (Block& b : g_blocks) {
            if (exists(b.car)) deleteEntity(b.car);
            for (int k = 0; k < b.nProps; ++k)
                if (exists(b.props[k])) deleteEntity(b.props[k]);
        }
        for (Zom& z : g_zoms) deleteEntity(z.p);
    }
    g_cars.clear();
    g_traf.clear();
    g_blocks.clear();
    g_zoms.clear();
    g_recs.clear();
    g_vrecs.clear();
    g_api = nullptr;
    C = nullptr;
}
}

#else
// ---------------------------------------------------------------- standalone build (no Kerosene)
//
// The same dead city, driven without Kerosene: DllMain registers two script fibers — the main one
// runs deadCityTick every frame and draws the menu, the worker one runs the spawn jobs that
// postJob queues (they wait on the game's spawn system, so they cannot run on the tick) — plus the
// keyboard handler. Settings persist to DeadCity.ini beside this DLL. The menu mirrors the
// Kerosene page item for item (the same toggles, counts, radii, rates and states, the same Clear
// and Reset actions, wired to the very same callbacks); the game is NOT paused while the menu is
// open, exactly like the addon page. Built by build_standalone.bat (/DDC_STANDALONE) ->
// DeadCityStandalone.asi. Drop it in the mods folder next to ViceHook.dll; press the menu key in
// game (F5 by default; rebind it with menukey= in DeadCity.ini, v0.3.20).

// The version identification for the two places the standalone build names itself: ViceHook.log at
// load and the menu title. Both read kDeadCityVersion, so there is exactly one number to bump.
// v0.3.20: the menu key is rebindable from DeadCity.ini (owner: "add a .ini near the .asi file ...
// to rebind F5 to like F3"). menukey= accepts F1-F12 by name, a few common keys, or a raw
// virtual-key code (decimal or 0x hex); anything unknown logs once and falls back to F5. The name is
// kept for display (boot line, menu hints) and written back canonically by saveConfig.
DWORD g_menuKey = VK_F5;
char g_menuKeyName[16] = "F5";

bool parseMenuKey(const wchar_t* in, DWORD& outVk, char* outName, size_t cap) {
    struct KN { const wchar_t* name; DWORD vk; };
    static const KN kNames[] = {
        { L"F1", VK_F1 }, { L"F2", VK_F2 }, { L"F3", VK_F3 }, { L"F4", VK_F4 },
        { L"F5", VK_F5 }, { L"F6", VK_F6 }, { L"F7", VK_F7 }, { L"F8", VK_F8 },
        { L"F9", VK_F9 }, { L"F10", VK_F10 }, { L"F11", VK_F11 }, { L"F12", VK_F12 },
        { L"INSERT", VK_INSERT }, { L"INS", VK_INSERT }, { L"DELETE", VK_DELETE }, { L"DEL", VK_DELETE },
        { L"HOME", VK_HOME }, { L"END", VK_END },
        { L"PAGEUP", VK_PRIOR }, { L"PGUP", VK_PRIOR }, { L"PAGEDOWN", VK_NEXT }, { L"PGDN", VK_NEXT },
        { L"BACKSPACE", VK_BACK }, { L"BKSP", VK_BACK },
        { L"SPACE", VK_SPACE }, { L"TAB", VK_TAB }, { L"ENTER", VK_RETURN },
    };
    // Trim surrounding whitespace, then match the table (case-insensitive) or a raw key code.
    const wchar_t* s = in;
    while (*s == L' ' || *s == L'\t') ++s;
    size_t len = wcslen(s);
    while (len > 0 && (s[len - 1] == L' ' || s[len - 1] == L'\t')) --len;
    wchar_t tmp[40];
    if (len >= sizeof(tmp) / sizeof(tmp[0])) len = (sizeof(tmp) / sizeof(tmp[0])) - 1;
    wmemcpy(tmp, s, len);
    tmp[len] = 0;
    s = tmp;
    for (const KN& k : kNames)
        if (_wcsicmp(s, k.name) == 0) { outVk = k.vk; snprintf(outName, cap, "%ls", k.name); return true; }
    wchar_t* end = nullptr;
    const unsigned long v = wcstoul(s, &end, 0);  // base 0: decimal or 0x hex
    if (end && end != s && v >= 8 && v <= 254) {
        outVk = (DWORD)v;
        snprintf(outName, cap, "0x%02lX", v);
        return true;
    }
    return false;
}

const char* dcStandaloneBootLine() {
    static char buf[192];
    snprintf(buf, sizeof buf, "Dead City (standalone) %s loaded \u2014 %s opens the menu", kDeadCityVersion, g_menuKeyName);
    return buf;
}
const char* dcMenuTitle() {
    static char buf[64];
    snprintf(buf, sizeof buf, "DEAD CITY %s \u2014 standalone", kDeadCityVersion);
    return buf;
}

// ---- time ------------------------------------------------------------------------------------
uint64_t saNowMs() {
    static uint64_t freq = 0;
    if (!freq) { LARGE_INTEGER q; QueryPerformanceFrequency(&q); freq = q.QuadPart ? (uint64_t)q.QuadPart : 1000; }
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (uint64_t)((double)c.QuadPart * 1000.0 / (double)freq);
}

// ---- persistent settings (DeadCity.ini beside the DLL) ---------------------------------------
std::wstring g_saDir;
std::wstring g_saIni;
bool g_cfgDirty = false;
uint64_t g_cfgDirtyAt = 0;

void markDirty() { g_cfgDirty = true; g_cfgDirtyAt = saNowMs(); }

std::wstring utf8ToWideLocal(const char* s);  // defined below (used by saveConfig for the one text setting)

int iniGet(const wchar_t* key, int def) { return GetPrivateProfileIntW(L"deadcity", key, def, g_saIni.c_str()); }
void iniSet(const wchar_t* key, int v) {
    wchar_t buf[32];
    swprintf(buf, 32, L"%d", v);
    WritePrivateProfileStringW(L"deadcity", key, buf, g_saIni.c_str());
}
void iniSetStr(const wchar_t* key, const wchar_t* v) {
    WritePrivateProfileStringW(L"deadcity", key, v, g_saIni.c_str());
}

void saveConfig() {
    // v3.6: the master switch is deliberately NOT saved (Dead City always starts disabled — owner,
    // 2026-12-19). Every other setting below is still persisted.
    iniSet(L"empty", g_emptyStreets ? 1 : 0);
    iniSet(L"sweepevents", g_sweepEvents ? 1 : 0);
    iniSet(L"keepparked", g_keepParked ? 1 : 0);
    iniSet(L"night", g_night ? 1 : 0);
    iniSet(L"fog", g_fogOn ? 1 : 0);
    iniSet(L"cars", g_carsOn ? 1 : 0);
    iniSet(L"police", g_policeCars ? 1 : 0);
    iniSet(L"traffic", g_trafficOn ? 1 : 0);
    iniSet(L"blocks", g_blocksOn ? 1 : 0);
    iniSet(L"vehmem", g_vehMemory ? 1 : 0);
    iniSet(L"zombies", g_zombiesOn ? 1 : 0);
    iniSet(L"zommem", g_zomMemory ? 1 : 0);
    iniSet(L"zomregrow", g_zomRegrow ? 1 : 0);
    iniSet(L"zomvision", g_zomVision ? 1 : 0);
    iniSet(L"hear", g_hearShots ? 1 : 0);
    iniSet(L"engine", g_hearEngines ? 1 : 0);
    iniSet(L"runs", g_hearRuns ? 1 : 0);
    iniSet(L"waves", g_wavesOn ? 1 : 0);
    iniSet(L"psych", g_lockPsych ? 1 : 0);
    iniSet(L"psywho", g_psyWho);
    iniSet(L"fogtype", g_fogType);
    iniSet(L"carcount", g_carCount);
    iniSet(L"carradius", g_carRadius);
    iniSet(L"carstate", g_carState);
    iniSet(L"rarity", g_policeRarity);
    iniSet(L"trafcount", g_trafficCount);
    iniSet(L"trafrange", g_trafficRange);
    iniSet(L"blockcount", g_blockCount);
    iniSet(L"zomcount", g_zombieCount);
    iniSet(L"zomrate0", g_zomRate[0]);
    iniSet(L"zomrate1", g_zomRate[1]);
    iniSet(L"zomrate2", g_zomRate[2]);
    iniSet(L"aggro", g_aggroRadius);
    iniSet(L"noise", g_noiseRadius);
    iniSet(L"engradius", g_engineRadius);
    iniSet(L"runradius", g_runRadius);
    iniSet(L"whistleradius", g_whistleRadius);
    iniSet(L"zomspeed", g_zombieSpeed);
    iniSet(L"wavesize", g_waveSize);
    iniSet(L"wavecooldown", g_waveCooldown);
    // Lock Score (text): empty clears it.
    WritePrivateProfileStringW(L"deadcity", L"psyscore",
                               g_psyHasManual ? utf8ToWideLocal(g_psyManual).c_str() : L"", g_saIni.c_str());
    // v0.3.20: the menu key is written back in its canonical form, so an edited menukey= entry
    // normalises itself (and survives every save untouched).
    iniSetStr(L"menukey", utf8ToWideLocal(g_menuKeyName).c_str());
}

void loadConfig() {
    // v3.6 (owner, 2026-12-19): the master switch is NOT saved — Dead City always starts DISABLED and
    // the owner enables it manually (the menu key). An "enabled" key in an old DeadCity.ini is deliberately ignored.
    g_masterOn = false;
    g_emptyStreets = iniGet(L"empty", 1) != 0;
    g_sweepEvents = iniGet(L"sweepevents", 1) != 0;
    g_keepParked = iniGet(L"keepparked", 1) != 0;
    g_night = iniGet(L"night", 0) != 0;
    g_fogOn = iniGet(L"fog", 0) != 0;
    g_carsOn = iniGet(L"cars", 1) != 0;
    g_policeCars = iniGet(L"police", 1) != 0;
    g_trafficOn = iniGet(L"traffic", 1) != 0;
    g_blocksOn = iniGet(L"blocks", 1) != 0;
    g_vehMemory = iniGet(L"vehmem", 1) != 0;
    g_zombiesOn = iniGet(L"zombies", 1) != 0;
    g_zomMemory = iniGet(L"zommem", 1) != 0;
    g_zomRegrow = iniGet(L"zomregrow", 1) != 0;
    g_zomVision = iniGet(L"zomvision", 1) != 0;
    g_hearShots = iniGet(L"hear", 1) != 0;
    g_hearEngines = iniGet(L"engine", 1) != 0;
    g_hearRuns = iniGet(L"runs", 1) != 0;
    g_wavesOn = iniGet(L"waves", 1) != 0;
    g_lockPsych = iniGet(L"psych", 1) != 0;
    g_psyWho = iniGet(L"psywho", 0);
    g_fogType = iniGet(L"fogtype", 1);
    g_carCount = iniGet(L"carcount", 100);
    g_carRadius = iniGet(L"carradius", 200);
    g_carState = iniGet(L"carstate", 0);
    g_policeRarity = iniGet(L"rarity", 50);
    g_trafficCount = iniGet(L"trafcount", 150);
    g_trafficRange = iniGet(L"trafrange", 1);
    g_blockCount = iniGet(L"blockcount", 3);
    g_zombieCount = iniGet(L"zomcount", 150);
    g_zomRate[0] = iniGet(L"zomrate0", 50);
    g_zomRate[1] = iniGet(L"zomrate1", 50);
    g_zomRate[2] = iniGet(L"zomrate2", 5);
    g_aggroRadius = iniGet(L"aggro", 15);
    g_noiseRadius = iniGet(L"noise", 500);
    g_engineRadius = iniGet(L"engradius", 180);
    g_runRadius = iniGet(L"runradius", 100);
    g_whistleRadius = iniGet(L"whistleradius", 50);
    g_zombieSpeed = iniGet(L"zomspeed", 1);
    g_waveSize = iniGet(L"wavesize", 8);
    g_waveCooldown = iniGet(L"wavecooldown", 20);
    // v0.3.20: the menu key (menukey=F3 — the owner's ask). An unknown value warns once and stays on F5.
    wchar_t mk[32] = {};
    GetPrivateProfileStringW(L"deadcity", L"menukey", L"F5", mk, 32, g_saIni.c_str());
    DWORD mkVk = VK_F5;
    char mkName[16] = "F5";
    if (parseMenuKey(mk, mkVk, mkName, sizeof mkName)) {
        g_menuKey = mkVk;
        snprintf(g_menuKeyName, sizeof g_menuKeyName, "%s", mkName);
    } else {
        g_menuKey = VK_F5;
        snprintf(g_menuKeyName, sizeof g_menuKeyName, "F5");
        logLine("Dead City (standalone): DeadCity.ini menukey is not a key I know (F1-F12, INSERT, DELETE, HOME, END, PAGEUP, PAGEDOWN, BACKSPACE, SPACE, TAB, ENTER, or a key code 8-254 in decimal or 0x hex) — using F5");
    }
    wchar_t score[32] = {};
    GetPrivateProfileStringW(L"deadcity", L"psyscore", L"", score, 32, g_saIni.c_str());
    if (score[0]) {
        snprintf(g_psyManual, sizeof g_psyManual, "%ls", score);
        g_psyHasManual = true;
        g_psyManualScore = (float)strtod(g_psyManual, nullptr);
    } else {
        g_psyManual[0] = 0;
        g_psyHasManual = false;
    }
    logLine("Dead City (standalone): settings loaded from DeadCity.ini");
}

// ---- the F5 menu ------------------------------------------------------------------------------
// One row per Kerosene item. Toggles, ints and lists carry the addon's OWN callbacks (the same
// onMaster / onCars / onCarCount ... the Kerosene build registers), so changing a row here does
// exactly what flipping the item in the Kerosene page does: set the global and run its side effects.
enum { RK_HEADER = 0, RK_TOGGLE, RK_INT, RK_LIST, RK_TEXT, RK_ACTION, RK_INFO };
struct SRow {
    int kind = RK_HEADER;
    const char* label = "";
    const char* desc = "";
    void (*fn)(void*, int32_t) = nullptr;  // toggle / int / list callback
    void* val = nullptr;                    // toggle: bool*, int / list: int*
    int imin = 0, imax = 0, istep = 1;
    const char* fmt = "%d";
    const char* const* opts = nullptr;
    int nopts = 0;
    void (*act)() = nullptr;                       // action
    void (*inf)(void*, char*, uint32_t) = nullptr;  // info
};
std::vector<SRow> g_rows;
int g_sel = 0;
bool g_menuOpen = false;
bool g_typing = false;
char g_typed[64] = {};
std::deque<DWORD> g_keys;

// The option lists the Kerosene page builds locally during registration, repeated here (the
// standalone build never runs that registration). kFogLabels is already at namespace scope.
const char* const kPsyWhoOpts[] = {"Both", "Jason", "Lucia"};
const char* const kCarStateOpts[] = {"Mixed", "Pristine", "Wrecked"};
const char* const kTrafficRangeOpts[] = {"Tight", "Normal", "Wide"};
const char* const kZomSpeedOpts[] = {"Shamble", "Slow", "Walk"};

void buildRows() {
    g_rows.clear();
    auto head = [&](const char* label) { SRow r; r.kind = RK_HEADER; r.label = label; g_rows.push_back(r); };
    auto tog = [&](const char* label, const char* desc, bool* v, void (*cb)(void*, int32_t)) {
        SRow r; r.kind = RK_TOGGLE; r.label = label; r.desc = desc; r.val = v; r.fn = cb; g_rows.push_back(r);
    };
    auto nit = [&](const char* label, const char* desc, int* v, int mn, int mx, int st, const char* f, void (*cb)(void*, int32_t)) {
        SRow r; r.kind = RK_INT; r.label = label; r.desc = desc; r.val = v; r.imin = mn; r.imax = mx; r.istep = st; r.fmt = f; r.fn = cb; g_rows.push_back(r);
    };
    auto lst = [&](const char* label, const char* desc, int* v, const char* const* o, int n, void (*cb)(void*, int32_t)) {
        SRow r; r.kind = RK_LIST; r.label = label; r.desc = desc; r.val = v; r.opts = o; r.nopts = n; r.fn = cb; g_rows.push_back(r);
    };
    auto act = [&](const char* label, const char* desc, void (*fn)()) { SRow r; r.kind = RK_ACTION; r.label = label; r.desc = desc; r.act = fn; g_rows.push_back(r); };
    auto inf = [&](const char* label, void (*fn)(void*, char*, uint32_t)) { SRow r; r.kind = RK_INFO; r.label = label; r.inf = fn; g_rows.push_back(r); };

    head("Master");
    tog("Enable Dead City", "The master switch. Always starts OFF (its state is not saved) — flip it on to run the dead city. Off, the whole dead city is paused and the world is handed back.", &g_masterOn, onMaster);
    head("Features");
    tog("Empty Streets", "No traffic, no pedestrians, no police; the streets are swept every 2 s.", &g_emptyStreets, onEmpty);
    tog("Sweep Random Events", "Also sweeps the game's street scenes (cop pull-overs, biker gangs, dog walkers).", &g_sweepEvents, onSweepEvents);
    tog("Keep Original Parked Cars", "Only the traffic goes: the game's own parked cars stay and are adopted (no spawn cost).", &g_keepParked, onKeepParked);
    tog("Lock Time to Night", "The clock is held at midnight. Optional mood — off by default.", &g_night, onNight);
    tog("Lock Foggy Weather", "Fogs the weather and holds it. Optional mood — off by default.", &g_fogOn, onFog);
    tog("Parked Cars", "Driverless cars stand on the streets — yours to drive.", &g_carsOn, onCars);
    tog("Police Cars", "Some parked cars are police vehicles. Loot only — no police ever respond.", &g_policeCars, onPolice);
    tog("Abandoned Traffic", "Cars left on the streets where traffic stopped, standing in their lanes.", &g_trafficOn, onTraffic);
    tog("Police Roadblocks", "Driverless police cars + barrier rows. No cops, just cars and props.", &g_blocksOn, onBlocks);
    tog("Vehicle Memory", "Culled cars are remembered and return exactly where they stood.", &g_vehMemory, onVehMemory);
    tog("Wandering Zombies", "The three arcade zombie models wander the streets and attack.", &g_zombiesOn, onZombies);
    tog("Zombie Memory", "The dead belong to places: they sleep far away and return where they fell.", &g_zomMemory, onZomMemory);
    tog("Zombie Regrowth", "A cleared area slowly gets new dead. On by default (v0.3.16).", &g_zomRegrow, onZomRegrow);
    tog("Zombie Vision", "Zombies spot you by line of sight; sneaking halves how far they notice.", &g_zomVision, onZomVision);
    tog("Hear Shots", "Gunshots and the horn draw nearby zombies towards the noise.", &g_hearShots, onHear);
    tog("Engine Noise", "A moving vehicle draws the horde like a gunshot does.", &g_hearEngines, onHearEngines);
    tog("Dynamic Waves", "Noise (shot, horn, engine) or a spot calls a wave of the dead.", &g_wavesOn, onWaves);
    tog("Lock Psychometer", "Pin the criminal-profile score where it stands.", &g_lockPsych, onPsyLock);
    lst("Psychometer Who", "Which character the lock holds.", &g_psyWho, kPsyWhoOpts, 3, onPsyWho);
    { SRow r; r.kind = RK_TEXT; r.label = "Lock Score"; r.desc = "Force the locked score (-100 to +10). Empty = whatever the character has."; g_rows.push_back(r); }

    head("Settings");
    lst("Fog Type", "Which fog the weather is locked to.", &g_fogType, kFogLabels, 4, onFogType);
    nit("Parked Car Count", "How many driverless cars stand parked around you — the cars you loot (not the total).", &g_carCount, 5, 200, 5, "%d", onCarCount);
    nit("Car Radius", "Cars are kept within this distance.", &g_carRadius, 60, 300, 10, "%d m", onCarRadius);
    lst("Car State", "Pristine repairs, Wrecked batters, Mixed does both.", &g_carState, kCarStateOpts, 3, onCarState);
    nit("Police Rarity", "One parked car in N is a police car.", &g_policeRarity, 5, 500, 5, "1 in %d", onRarity);
    nit("Abandoned Traffic Count", "How many abandoned cars sit on the roads near you (traffic that stopped).", &g_trafficCount, 4, 200, 4, "%d", onTrafficCount);
    lst("Traffic Range", "How far the abandoned traffic extends.", &g_trafficRange, kTrafficRangeOpts, 3, onTrafficRange);
    nit("Roadblock Count", "How many police roadblocks are set up.", &g_blockCount, 1, 8, 1, "%d", onBlockCount);
    nit("Zombie Count", "How many zombies may be out at once.", &g_zombieCount, 5, 200, 5, "%d", onZomCount);
    nit("Male Zombie Rate", "Relative spawn weight of the normal male zombie — the three rates are normalized internally to 100%.", &g_zomRate[0], 0, 100, 5, "%d%%", onZomRateMale);
    nit("Female Zombie Rate", "Relative spawn weight of the female zombie — see Male Zombie Rate.", &g_zomRate[1], 0, 100, 5, "%d%%", onZomRateFemale);
    nit("Fat Male Zombie Rate", "Relative spawn weight of the fat male zombie; 0 switches it off.", &g_zomRate[2], 0, 100, 5, "%d%%", onZomRateFat);
    nit("Aggro Radius", "Zombies attack from this distance.", &g_aggroRadius, 5, 50, 1, "%d m", onAggro);
    nit("Noise Radius", "How far a gunshot — and the horn — carries. Default 500 m.", &g_noiseRadius, 30, 500, 10, "%d m", onNoise);
    nit("Engine Radius", "How far your engine carries.", &g_engineRadius, 30, 300, 10, "%d m", onEngineRadius);
    tog("Footstep Noise", "Running is noise: it draws the horde towards you.", &g_hearRuns, onHearRuns);
    nit("Run Radius", "How far your running carries.", &g_runRadius, 10, 150, 5, "%d m", onRunRadius);
    nit("Whistle Radius", "How far a whistle carries.", &g_whistleRadius, 10, 200, 5, "%d m", onWhistleRadius);
    lst("Zombie Speed", "How fast the horde moves.", &g_zombieSpeed, kZomSpeedOpts, 3, onZomSpeed);
    nit("Wave Size", "Zombies per wave.", &g_waveSize, 2, 20, 1, "%d", onWaveSize);
    nit("Wave Cooldown", "Seconds between waves.", &g_waveCooldown, 5, 60, 5, "%d s", onWaveCooldown);

    head("Status");
    inf("Parked Cars", txtCars);
    inf("Abandoned Traffic", txtTraffic);
    inf("Police Roadblocks", txtBlocks);
    inf("Wandering Zombies", txtZoms);
    inf("World", txtWorld);
    act("Clear My Spawns", "Delete every car and zombie this build spawned, now.", [] { onClear(nullptr); });
    act("Reset Dead City Settings", "Factory reset, then the world is handed back.", [] { onReset(nullptr); markDirty(); });
}

// ---- keyboard ----------------------------------------------------------------------------------
void onKey(DWORD key, WORD, BYTE, BOOL, BOOL, BOOL wasDownBefore, BOOL isUpNow) {
    if (isUpNow || g_keys.size() >= 32) return;
    if (!wasDownBefore) g_keys.push_back(key);
}

void handleKeys() {
    while (!g_keys.empty()) {
        const DWORD k = g_keys.front();
        g_keys.pop_front();
        if (k == g_menuKey) {  // v0.3.20: rebindable via DeadCity.ini menukey=
            g_menuOpen = !g_menuOpen;
            if (g_menuOpen) { buildRows(); g_sel = 0; g_typing = false; }
            else if (g_cfgDirty) { saveConfig(); g_cfgDirty = false; }
            continue;
        }
        if (!g_menuOpen) continue;
        const int n = (int)g_rows.size();
        if (n == 0) continue;
        if (g_typing) {  // Lock Score text entry
            if (k == VK_RETURN) { g_typing = false; onPsyManual(nullptr, g_typed); markDirty(); }
            else if (k == VK_ESCAPE) { g_typing = false; }
            else if (k == VK_BACK) {
                size_t len = strlen(g_typed);
                while (len > 0 && ((unsigned char)g_typed[len - 1] & 0xC0) == 0x80) --len;  // skip UTF-8 continuation bytes
                if (len > 0) --len;
                g_typed[len] = 0;
            } else if (k >= 32 && k < 127) {
                const size_t len = strlen(g_typed);
                if (len < sizeof(g_typed) - 1) { g_typed[len] = (char)k; g_typed[len + 1] = 0; }
            }
            continue;
        }
        const SRow& r = g_rows[g_sel];
        const bool lr = k == VK_LEFT || k == VK_RIGHT || k == VK_NUMPAD4 || k == VK_NUMPAD6;
        if (k == VK_UP || k == VK_NUMPAD8 || k == VK_GAMEPAD_DPAD_UP) { g_sel = (g_sel + n - 1) % n; continue; }
        if (k == VK_DOWN || k == VK_NUMPAD2 || k == VK_GAMEPAD_DPAD_DOWN) { g_sel = (g_sel + 1) % n; continue; }
        if (k == VK_RETURN || k == VK_NUMPAD5 || k == VK_GAMEPAD_A) {
            if (r.kind == RK_ACTION && r.act) r.act();
            else if (r.kind == RK_TEXT) { g_typing = true; snprintf(g_typed, sizeof g_typed, "%s", g_psyManual); }
            continue;
        }
        if (k == VK_ESCAPE || k == VK_BACK || k == VK_GAMEPAD_B) {
            g_menuOpen = false;
            if (g_cfgDirty) { saveConfig(); g_cfgDirty = false; }
            continue;
        }
        if (lr) {
            const int dir = (k == VK_RIGHT || k == VK_NUMPAD6) ? 1 : -1;
            if (r.kind == RK_TOGGLE && r.fn) { r.fn(nullptr, *(bool*)r.val ? 0 : 1); markDirty(); }
            else if (r.kind == RK_INT && r.fn) {
                int v = *(int*)r.val + dir * r.istep;
                if (v < r.imin) v = r.imin;
                if (v > r.imax) v = r.imax;
                r.fn(nullptr, v);
                markDirty();
            } else if (r.kind == RK_LIST && r.fn) {
                r.fn(nullptr, (*(int*)r.val + dir + r.nopts) % r.nopts);
                markDirty();
            }
            continue;
        }
    }
}

// ---- drawing -----------------------------------------------------------------------------------
void saText(const char* s, float x, float y, float size, uint32_t col, int align) {
    drawText(s, x + size * 0.06f, y + size * 0.08f, size, 0x000000B4u, align);  // shadow
    drawText(s, x, y, size, col, align);
}
void saWrap(const std::string& s, float x, float y, float size, uint32_t col, int maxChars, int maxLines) {
    size_t i = 0;
    int ln = 0;
    float yy = y;
    while (i < s.size() && ln < maxLines) {
        size_t end = s.size();
        if (s.size() - i > (size_t)maxChars) {
            end = i + (size_t)maxChars;
            const size_t sp = s.rfind(' ', end);
            if (sp != std::string::npos && sp > i) end = sp;
        }
        saText(s.substr(i, end - i).c_str(), x, yy, size, col, 0);
        yy += size * 1.22f;
        ++ln;
        i = end;
        while (i < s.size() && s[i] == ' ') ++i;
    }
}

void drawMenu() {
    const float size = 0.0195f;       // text height (fraction of window height)
    const float rowH = size * 1.62f;  // row height
    const float L = 0.030f, T = 0.050f, W = 0.345f;
    const int n = (int)g_rows.size();
    const int perPage = 17;
    int top = 0;
    if (n > perPage) {
        top = g_sel - perPage / 2;
        if (top < 0) top = 0;
        if (top + perPage > n) top = n - perPage;
    }
    const float panelH = size * 2.4f + perPage * rowH + size * 5.6f;

    drawRect(L - 0.010f, T - 0.012f, W + 0.020f, panelH, 0x0B0B0ED8u);
    drawRect(L - 0.010f, T - 0.012f, W + 0.020f, size * 2.0f, 0x1C1C26E8u);
    saText(dcMenuTitle(), L, T, size * 1.05f, 0xE8E8F0FFu, 0);
    char closeHint[32];
    snprintf(closeHint, sizeof closeHint, "%s / ESC close", g_menuKeyName);
    saText(closeHint, L + W, T + size * 0.20f, size * 0.68f, 0x9A9AB4FFu, 2);

    float y = T + size * 2.4f;
    for (int i = top; i < n && i < top + perPage; ++i) {
        const SRow& r = g_rows[i];
        if (r.kind == RK_HEADER) {
            y += rowH * 0.30f;
            drawRect(L, y + rowH * 0.52f, W, 0.0015f, 0x55555FA8u);
            saText(r.label, L + 0.004f, y + rowH * 0.10f, size * 0.82f, 0xCBCBD8FFu, 0);
            y += rowH * 1.05f;
            continue;
        }
        const bool sel = i == g_sel;
        if (sel) drawRect(L - 0.004f, y - rowH * 0.14f, W + 0.008f, rowH, 0x2E3A5AE6u);
        saText(r.label, L + 0.006f, y, size, sel ? 0xFFFFFFFFu : 0xBEBECCE6u, 0);
        char buf[160];
        if (r.kind == RK_TOGGLE) {
            const bool on = *(bool*)r.val;
            saText(on ? "[ ON ]" : "[off]", L + W - 0.006f, y, size, on ? 0x7CD97CFFu : 0x80808CC8u, 2);
        } else if (r.kind == RK_INT) {
            snprintf(buf, sizeof buf, r.fmt, *(int*)r.val);
            saText(buf, L + W - 0.006f, y, size, 0xE2C878FFu, 2);
        } else if (r.kind == RK_LIST) {
            const int v = *(int*)r.val;
            snprintf(buf, sizeof buf, "< %s >", (v >= 0 && v < r.nopts) ? r.opts[v] : "?");
            saText(buf, L + W - 0.006f, y, size, 0x8FB4FFE0u, 2);
        } else if (r.kind == RK_TEXT) {
            if (g_typing) snprintf(buf, sizeof buf, "< %s_", g_typed);
            else snprintf(buf, sizeof buf, "< %s >", g_psyManual[0] ? g_psyManual : "current");
            saText(buf, L + W - 0.006f, y, size, 0x8FB4FFE0u, 2);
        } else if (r.kind == RK_ACTION) {
            saText("ENTER", L + W - 0.006f, y, size * 0.82f, 0x9A9AB4FFu, 2);
        } else if (r.kind == RK_INFO && r.inf) {
            r.inf(nullptr, buf, sizeof buf);
            saText(buf, L + W - 0.006f, y, size * 0.88f, 0xA2A2B2E0u, 2);
        }
        y += rowH;
    }

    // Description of the selected row + the controls hint.
    y += size * 0.5f;
    drawRect(L, y, W, 0.0015f, 0x55555FA8u);
    y += size * 0.7f;
    const SRow& sr = g_rows[g_sel];
    if (sr.desc && sr.desc[0]) saWrap(sr.desc, L + 0.004f, y, size * 0.80f, 0xB8B8C8E0u, 54, 3);
    char navHint[96]; snprintf(navHint, sizeof navHint, "UP/DOWN move· LEFT/RIGHT change · ENTER act · %s close", g_menuKeyName);
    saText(navHint, L, T + panelH - size * 1.5f, size * 0.70f, 0x8A8A9AE0u, 0);
}

// ---- the two script fibers ---------------------------------------------------------------------
void mainFiber() {
    char bootMsg[128]; snprintf(bootMsg, sizeof bootMsg, "Dead City (standalone): main fiber started — press %s for the menu", g_menuKeyName);
    uint64_t last = saNowMs();
    bool firstFrame = true;
    while (true) {
        const uint64_t t = saNowMs();
        double dt = (double)(t - last) / 1000.0;
        last = t;
        if (dt > 0.25) dt = 0.25;  // clamp after a stall (alt-tab, a loading screen)
        if (firstFrame) {
            firstFrame = false;
            // v3.6: the master is no longer saved, so it is always off here — Dead City starts
            // disabled and the owner enables it with the menu key. This stays as a no-op safety net.
            if (g_masterOn) applyAll();
        }
        handleKeys();
        deadCityTick(dt);
        if (g_cfgDirty && t - g_cfgDirtyAt > 1500) { saveConfig(); g_cfgDirty = false; }
        if (g_menuOpen) {
            drawMenu();
            blockGameInput(VH_BLOCK_KEYBOARD | VH_BLOCK_PAD_NAV);
        }
        WAIT(0);
    }
}

// v0.3.22: runs one queued job under SEH. An access violation inside a job must NOT kill the worker
// fiber: ViceHook parks a faulted script's fiber forever (core.cpp scriptEntry sets dead = true and
// never restarts it), so a single AV used to stop every spawn for the rest of the session — the
// owner's "drive far away and nothing spawns anymore". Kerosene's own worker guards jobs the same way
// (its "faulted in job" log line); this is the standalone parity. No C++ objects in this function, so
// __try is legal (C2712) — the job's own objects unwind in the job's frame, not here.
static bool runJobGuarded(void (*fn)(void*)) {
    __try {
        fn(nullptr);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

void workerFiber() {
    while (true) {
        if (!g_jobs.empty()) {
            void (*fn)(void*) = g_jobs.front();
            g_jobs.pop_front();
            if (!runJobGuarded(fn))
                logLine("Dead City: a job faulted — caught, the worker keeps running (city unaffected)");
        }
        WAIT(0);
    }
}

// utf8 -> wide, for the one string setting (Lock Score).
std::wstring utf8ToWideLocal(const char* s) {
    if (!s) return std::wstring();
    const int len = (int)strlen(s);
    std::wstring w(size_t(len) + 1, L'\0');
    w.resize((size_t)MultiByteToWideChar(CP_UTF8, 0, s, len, &w[0], len + 1));
    return w;
}

// ---- DllMain: the standalone entry point (no Kerosene) -----------------------------------------
BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        wchar_t path[MAX_PATH];
        // ViceHook hooks GetModuleFileNameW, so a plugin copy loaded from %TEMP%\ViceHook\... answers
        // with its REAL mods-folder path — DeadCity.ini is written beside the .asi and persists.
        GetModuleFileNameW(module, path, MAX_PATH);
        g_saDir = path;
        g_saDir.resize(g_saDir.find_last_of(L"\\/"));
        // VISE hot reload loads a copy from plugins\.vise-hot: the real files are one folder up.
        if (g_saDir.size() > 10 && _wcsicmp(g_saDir.c_str() + g_saDir.size() - 10, L"\\.vise-hot") == 0)
            g_saDir.resize(g_saDir.size() - 10);
        g_saIni = g_saDir + L"\\DeadCity.ini";
        resetDefaults();  // factory defaults first ...
        loadConfig();     // ... then whatever the owner saved
        g_carJobPending = g_trafficJobPending = g_blockJobPending = g_zomJobPending = g_waveJobPending = false;
        g_recallJobPending = g_vehJobPending = false;
        g_pending.clear();  // v0.3.9: a fresh start owns no in-flight creates / queued presets
        g_presetQ.clear();
        g_presetJobPending = false;
        g_savedHour = -1;
        g_nextWave = g_nextPolice = g_nextFire = 0;
        g_savedMaxWanted = -1;
        g_nextWhistle = 0;
        g_waveNoise = Vector3{};
        g_psyCap = false;
        g_hasDiscover = false;
        g_lastRegrow = 0;
        g_carsAlive = g_trafAlive = g_blocksAlive = g_zomsAlive = g_zomsDown = 0;
        scriptRegister(module, mainFiber);
        scriptRegister(module, workerFiber);
        keyboardHandlerRegister(onKey);
        logLine(dcStandaloneBootLine());
    } else if (reason == DLL_PROCESS_DETACH) {
        // Minimal, like leonida's standalone DllMain: stop the fibers and the key handler, persist.
        // The world holds are re-asserted every frame by the tick, so they simply stop when the
        // fibers unregister and the game repopulates on its own; no natives are called here (the
        // game may already be tearing them down). The spawned cars/zombies go with the process.
        keyboardHandlerUnregister(onKey);
        scriptUnregister(module);
        if (g_cfgDirty) saveConfig();
    }
    return TRUE;
}

#endif  // DC_STANDALONE
