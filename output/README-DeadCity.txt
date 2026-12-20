================================================================================
 DEAD CITY 0.3.19 - a Kerosene addon — or the standalone F5 build — for GTA VI (Xbox build 1.0.2.1)
================================================================================

 VERSIONING: the mod is pre-1.0. The version markers in the source and the older
 entries below keep the old 3.x numbers for the same work: v3.9 = 0.3.9,
 v3.8 = 0.3.8, v3.7 = 0.3.7, v2.9 = 0.2.9.

 Empties the streets, parks driverless cars (some of them police or
 military), leaves abandoned traffic standing on the streets like a city
 abandoned mid-rush (about three cars in four with a door hanging open),
 sets up driverless police roadblocks (cop and military cars, concrete and
 barrels, never a cop), looses a wandering zombie horde that hears your
 running and your gunshots, calls waves of the dead to them, pins your
 criminal profile where it stands, and — if you want the mood — can lock
 the world in fog and midnight (night and fog start OFF). The dead AND the
 cars BELONG TO PLACES (Zombie / Vehicle Memory): leave an area and they
 are remembered — come back and the same dead and the same cars are still
 there, bodies where they fell; clear a corner and it stays cleared until
 you move on. The page is ordered the way you use it: the ENABLE DEAD CITY
 master switch first, then every feature switch — all ON by default, night and fog
 excepted — then the fine-tuning settings (counts,
 radii, rates), then the status rows. Your settings are remembered between
 sessions.

The master switch starts OFF each session: flip it on and the full dead
city runs, exactly what the feature switches say. Switch it off and
everything the addon does is undone — the game is back to normal — while
the feature switches keep their state, so switching back on restores
exactly what you had. (v2.6: when you switch off, the world release is re-asserted for 20 s (v3.0: was a few seconds - after a long hold the game re-populates slowly; if the streets stay quiet, drive a little or LOAD YOUR LAST SAVE (v3.6: the reliable, instant way to bring the living city back — the game reseeds on its own schedule, which can be slow after a long enabled session); v3.1: the switch-off clear is now complete - a spawn job still running when you switch off no longer leaves a stray car or zombie standing, and anything that slipped through is cleared within the restore window; v3.2: a roadblock that faulted mid-build no longer orphans its car and props, and the disable notice tells you the city reseeds on its own schedule) — the per-area vehicle-generator disable gets its inverse and the release is repeated — so the normal traffic and pedestrians really come back. v0.3.13: the release is NOT re-fired every second anymore - that per-second burst raced save-load teardowns (the load-save crash fix); the one-shot release on the disable frame already ran, so loading your last save is the reliable way back.) Two promises come with it: the streets your spawns
stand in are EMPTY (switching Parked Cars, Abandoned Traffic, Police
Roadblocks, Wandering Zombies or Dynamic Waves on turns Empty Streets on
automatically — no live drivers or pedestrians share them), and NO POLICE
EVER RESPOND: the parked police cars are loot only, the wanted level is
kept at zero and random cops never spawn while the addon is on.

 SAVING - READ THIS FIRST
 --------------------------------------------------------------------------------
 DO NOT SAVE while the mod is enabled. A save made inside the dead city keeps
 the dead city - the zombies, the abandoned cars, the empty streets - baked into
 that save file permanently.

 WANT TO PLAY NORMALLY AGAIN? Disable the mod, then restart the game and LOAD
 your last save (the one you made BEFORE enabling). That is the instant and
 reliable way back to a normal city. After disabling, the mod hands the world
 back, but the game's own traffic and pedestrians reseed on their own schedule -
 slow after a long session - so loading your last save is the way back.

 Save a slot BEFORE you enable, and never overwrite it while the mod is on.


--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.19 (2026-12-20) - roadblock props remember their rotation + sit flat on the road
--------------------------------------------------------------------------------
  Two roadblock fixes from the owner: "store the rotation pos when respawning
  them after player revisits" and "some float tiny bit above the road ... spawn
  them directly without offset".
  * ROADBLOCK PROPS REMEMBER THEIR ROTATION. A roadblock's barriers, cones and
    barrels are now saved with their EXACT rotation (GET_ENTITY_ROTATION then
    SET_ENTITY_ROTATION - the same matched pair ViceHook's own menu uses on this
    build, so the units cancel and the round-trip is exact, with no
    degrees/radians guess). Knock a barrier over, drive away, come back: it
    respawns the way you left it. Saved per prop in the vehicle-memory record
    and restored on both the async recall path (carried on the pending create)
    and the sync fallback path. Fresh roadblocks are still spawned un-rotated
    (the barrier row spans the road; the car does the angling).
  * PROPS SIT FLAT ON THE ROAD. The barrier row used to be placed a flat +0.05 m
    above the probed ground, and a dormant prop spawned far out is never
    simulated down onto the tarmac, so the whole row hovered. Props are
    placement objects with a bottom pivot, so the origin now goes exactly ON the
    collision ground - no lift, no hover. Cars keep their spawn lift because
    they are meant to drop and settle; a barrier is not.

--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.18 (2026-12-20) - the world-restore fix, zombie ejection, the speed-scaled forward ring
--------------------------------------------------------------------------------
  The owner, after the 0.3.17 session: "when i disable the mod and enable it and
  disable it and play or load a save game no traffic no npc walking around only
  saw a police car so there needs to be a flag reset on disable", "i saw zombies
  driving cars - not allow zombies driving a car but they should still be able to
  drag the player out of the car", and "try based on player speed and driving
  direction - detect and spawn more in front of him, maybe put the spawn range
  circle center forward based on the speed". Three changes:
  * THE WORLD RESTORE (the empty-world-after-load fix). holdRoadPopulation
    disabled the vehicle generators in a 2000 m box around the player position
    EVERY SECOND - so driving a few km and then disabling left the whole driven
    path generators disabled, because the one-shot release at disable only
    re-enabled the box around the disable point. Every box is now remembered
    (g_holdBoxes, capped, cleared on the next enable) and releaseWorld re-enables
    ALL of them. On top of that, a save load can leave the ambient-population
    state stuck, so once a load is OBSERVED and the world has SETTLED (3 s), the
    release is re-asserted exactly once (postLoadReleasePass) - the same single
    release the disable frame fires, just fired later, once, after the world has
    verifiably settled (NOT the per-second burst that raced load teardowns in
    v0.3.13; the idle load watcher only READS the two probe natives every 0.5 s).
  * ZOMBIE EJECTION. The game ambient AI (and the wander / go-to-noise tasks)
    can seat an ambient-model zombie ped in a car - the owner saw zombies DRIVING.
    zomPass now ejects any riding zombie every pass (GET_VEHICLE_PED_IS_USING ->
    TASK_LEAVE_ANY_VEHICLE); the zombie own task is re-issued right after, so it
    does not simply climb back in. It attacks the player car from OUTSIDE (that
    is how the player gets dragged out of it), never rides in one.
  * THE FORWARD RING. The biased 60% of fresh spawns now ALSO shift the ring
    CENTER forward by a speed-scaled offset (ringAngle writes the pick shift,
    ringCenter applies it) - the faster the player drives, the further ahead the
    city stocks up (up to ~110 m at highway speed). The shift applies ONLY to the
    biased picks, so the no-pop-in band holds for every spawn; the uniform 40%,
    the prefill and standing still are unchanged. Recall batches (recorded
    positions) are untouched.

--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.17 (2026-12-20) - the vehicle-ownership budget, the landing overlap check, the wider bands
--------------------------------------------------------------------------------
  The owner, after the 0.3.16 session: "when dead city is enabled loading a game
  crashed again, some cars sometimes spawn inside cars glitching them, and increase
  the range so roadblocks and cars spawn further away and never like 10m in front,
  BUT WITH EXCEPTION FOR INITIAL ENABLE THERE THEY CAN SPAWN CLOSE". Four changes:
  * THE VEHICLE OWNERSHIP BUDGET (the car twin of the 0.3.15 ped leak). The 0.3.16
    log caught the vehicle-side refusal: "spawnVehicle: refused: this script already
    owns 98/100 vehicles, the most the game lets one script own". Parked + traffic +
    roadblock cars + the ADOPTED parked cars + recalls all compete for one script's
    ~98-vehicle allowance; past it every create is refused, the sync fallbacks burn
    300 frames per refusal, and the refusals were counted as MODEL failures (the log
    blacklisted a recalled car: "vehicle recall: spawnVehicle refused asterope2
    (blacklisted)"). Dead City now keeps its TOTAL owned vehicles - every car it holds
    + vehicle creates in flight - at or below 90, and a refusal near the budget is the
    game's cap, not the model's (no more blacklisting on a capacity refusal).
  * CARS NO LONGER LAND INSIDE EACH OTHER. A car that would overlap another vehicle
    at the moment it lands is dropped (its memory kept for a later pass) instead of
    bursting the two apart through the physics solver. The spawn-time spacing check
    only knew the mod's own cars; this last-moment check also sees the game's own
    parked cars and anything that moved onto a reserved spot while the create streamed.
    The traffic lane offset is re-checked after its 2 m shift too.
  * THE BANDS MOVED OUT. Parked cars and roadblocks 150..200 -> 180..230 m, traffic
    inner edge 120 -> 150 m (outer edge still the Traffic Range setting). The enable
    prefill keeps its close bands (cars/traffic from 25 m, roadblocks 40..140 m) -
    the owner's explicit exception - and the runway guard now SPARES the prefill.
  * CRASH HARDENING (the load-save class). A save/load tears the world down BEFORE the
    loading screen appears, so the loading-screen probe can miss the window. The player
    ped is now a second transition signal: while it is gone the mod goes silent for the
    frame ("Dead City: player ped gone" in the log).

--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.16 (2026-12-20) - the 500 m earshot, silent waves, regrowth on by default
--------------------------------------------------------------------------------
  The owner, after the 0.3.15 session: "okok its getting better !!! now pls
  increasr shoot honk zombie hear range to like 500m so it detects more or less all
  arpund and remove the message fully 'The dead are cpming' after i shoot / dynamic
  wave, and enable zombie regrow slso by default". Three changes:
  * NOISE RADIUS 250 -> 500 m. A gunshot - and the horn - now carries up to 500 m
    (slider max raised 300 -> 500), so a sound anywhere around you already draws the
    dead - "more or less all around". The engine (180 m) and running (100 m) radii are
    unchanged. NOTE: a saved Noise Radius in values.ini overrides the new default -
    press RESET DEAD CITY SETTINGS once (or set the row to 500) to pick it up.
  * THE "DEAD ARE COMING" MESSAGE IS GONE. Waves still spawn and still run at the
    noise (gunshot / horn / engine / a spot), but the corner notify that announced
    each wave was removed fully - waves are now silent.
  * ZOMBIE REGROWTH STARTS ON (was opt-in). A cleared area now slowly gets new dead by
    default: while nothing is known within 280 m of you, 1-3 fresh zombies form out of
    sight on the ~100-150 m ring every 2 minutes. Switch the toggle off and the city
    stays depleted wherever you cleared it, like before.

--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.15 (2026-12-20) - the ped-ownership leak, the proactive spawn throttle, noise-spawned waves
--------------------------------------------------------------------------------
  * "0 ZOMBIES WHEN I DRIVE AWAY" - FIXED AT THE ROOT. The owned-ped estimate
    that 0.3.14 added to stay under the game's per-script cap was UNDERCOUNTING:
    zombies the player drove away from were forgotten (slept into a memory record
    or culled by distance) WITHOUT their ped being deleted, so every one of them
    stayed owned by the script while the estimate no longer saw it. The game hit
    its real cap anyway ("this script already owns 148 peds"), the refusals were
    misread as model failures, all three zombie models were blacklisted and the
    horde drained to 0. Both cull paths now DELETE the ped (the memory respawns a
    fresh ped at the recorded spot, so memory and the ownership count agree), and
    the budget drops 110 -> 96 for margin under the ~120 stop / ~123 crash.
  * CARS POPPING IN ~10 M IN FRONT WHILE DRIVING - FIXED. A fresh vehicle is
    issued 120 m+ out, but its create task streams for seconds while the player
    (biased FORWARD) closes the gap, so it landed on top of him. New landing-
    distance guard: the collector deletes a fresh parked/traffic vehicle that
    lands inside the player's runway (8 m + 2 m per m/s of his speed) instead of
    adopting it; the batch re-issues later. Recalls and roadblocks keep their own
    spot logic (a recall lands where you drove back to - that is the memory).
  * ZOMBIES SPAWNING IN WATER - FIXED. The steady zombie refiller now rejects
    water like every other placement (zomSpot already did); no more dead on the
    sea surface.
  * NOISE NOW SPAWNS THE DEAD, NOT JUST STEERS THEM. The owner: "when the player
    makes noise like shooting honk driving, spawn zombies out of sight and they
    should move towards the sound location". Gunshots and detection already called
    a wave; the HORN and the ENGINE now call it too - a wave of fresh dead spawns
    out of sight (55-110 m, mostly behind you) and runs to the sound. The GLOBAL
    Wave Cooldown throttles it whatever the source, so driving cannot flood.
  * THE SPAWN THROTTLE IS PROACTIVE (the loading-screen hang fix). The old drown
    gate waited for 8 stalled creates before throttling; the 0.3.14 log showed 14
    pinned before it reacted - and a save-load landing on that pile could catch the
    game's loader on create tasks that never complete, so the world never settled
    (stuck on the loading screen, no crash). Now the moment even ONE create goes
    late, issuance drops to a trickle, so the pile stays small, and the mod issues
    nothing at all during a load/transition.
  * ZOMBIE RATES ARE RELATIVE WEIGHTS, NORMALISED INTERNALLY. The three rate
    settings (Male / Female / Fat Male) no longer have to add up to 100: the pick
    rolls inside their sum, so 50/50/5 rolls as ~48/48/5% and 70/80/30 as
    ~39/44/17%. Defaults are now 50/50/5 (the fat ag_beuz_m_01 kept rare). Press
    RESET DEAD CITY SETTINGS once to pick the new defaults up.

--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.14 (2026-12-20) - the per-script ped cap (the zombie-crash fix)
--------------------------------------------------------------------------------
  * THE HORDE IS CAPPED BY THE GAME, NOT JUST BY YOUR SETTING. The report: "now
    it crashed short after enabling, maybe to much / fast spawn at the beginning?
    check logs i thknk its just because to much zombies spawning at once". The
    logs proved it: ViceHook 0.27.0 decoded the create refusals - "this script
    already owns 143 peds, the most the game lets one script own" (then 148).
    GTA VI stops a SINGLE script at the peds it owns as mission entities (~120
    documented in ViceHook's own SDK; the refusal lands at ~143-148 on this
    build), and Dead City issues every create from ONE script thread. A Zombie
    Count of 150 (+ up to 25 corpses) sits past that ceiling.
  * WHAT WENT WRONG ON 0.3.13: the creates were refused at the cap, and the
    refusals were counted as MODEL failures - all three zombie models got
    blacklisted within ~20 s ("recall: ag_beuz_* refused 3x - memory forgotten")
    and the memories were discarded. Two crashes (0x80000003 at the same
    larp-image offset) landed at 123 and 148 owned mission peds, both minutes
    into the enable fill - the crash class tracks the owned-ped count.
  * THE FIX: Dead City now keeps its TOTAL owned peds - living + corpses +
    creates still in flight - at or below 110 (kPedOwnBudget), comfortably under
    the documented ~120 stop and the observed ~123 crash. Every zombie spawn
    path (fresh, wave, recall) checks the budget before issuing, and a refusal
    while near the budget is NEVER counted against the model (no blacklist) and
    never loses a memory (the recall record is re-inserted for a later pass).
    The Zombie Count setting still caps the LIVING count; this caps what the one
    script may own. 110 is still far beyond what a zombie game needs (leonida
    runs 16, Kerosene's Zombie Mode 40).
  * The status can now read "110 of 150" - that is the game's limit, not a bug.
--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.13 (2026-12-20) - the load-safe disable + the spawn throttle
--------------------------------------------------------------------------------
  * DISABLED MEANS FULLY INERT - THE LOAD-SAVE CRASH FIX. The ask: "LOADING A
    SAVE GAME AFTER ENABLE/DISABLE THE DEADCITY MOD IT CRASHES ... WITHOUT IT
    WORKS", and the A/B test: DeadCity loaded but DISABLED still crashed on load;
    remove DeadCity.asi and loads work. Root cause (ViceHook-crash.txt): a
    disabled mod still ran its always-on tick, and above all the 20 s restore
    window re-fired the WORLD-RELEASE burst (SET_ALL_VEHICLE_GENERATORS_ACTIVE,
    ENABLE_AMBIENT_ROAD_POPULATION, SET_RANDOM_TRAINS/BOATS) every second - right
    as a save load was tearing the world down (0x80000003 in game script code).
    Two fixes: (a) a disabled-and-idle Dead City now calls ZERO game natives -
    no creates in flight, restore window expired, nothing queued = the tick
    returns immediately; (b) the restore window no longer re-fires the world
    release (the one-shot release on the disable frame already ran; re-firing it
    every second only raced the load). Loading a save with the mod off is now
    inert. The load/transition gate (0.3.10) still guards an enabled mod.
  * SPAWNS KEEP FLOWING WHILE DRIVING - THE DROWN GATE IS A THROTTLE. The ask:
    "when i drive like 2 kilometers away nothing spawns again". Root cause: a
    burst of creates all stalled at once the moment you started driving (the
    game's create system competes with road streaming), every one went late, and
    the old HARD stop (>= 8 late = issue NOTHING) silenced the whole pipeline for
    75 s - repeat. Now a late list only throttles issuance down to a trickle (3
    creates in flight) so the game keeps being fed a few at a time and recovers
    the moment you ease off; only a truly deep late list (24) stops issuing.
  * ZOMBIES SPAWN CLOSER AND ARE ACTUALLY VISIBLE. The ask: "it says 40 but i
    cant see them ... it should SPAWN 100M AWAY". The steady zombie ring moved in
    from 230-270 m to 100-150 m (discovery + regrowth knots too) - out at 250 m
    the ped models never streamed while driving (they counted but stayed
    invisible) and the creates stalled; 100-150 m is far enough that nothing pops
    in at your feet (the forward ring bias keeps them ahead) yet close enough to
    load and be seen. The traffic inner edge moved in from 150 m to 120 m for the
    same reason (models stream better up close).
--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.12 (2026-12-20) - the fresh reset + the exact hand-back
--------------------------------------------------------------------------------
  * ENABLE -> DISABLE -> ENABLE NOW REALLY RESETS. The ask: "SHOULD RESET
    EVERYTHING NOTHING REMEMBERED NOTHING SPAWNED LIKE A FRESH ENABLE". Before,
    a disable that landed while a spawn job was in flight QUEUED its clear, and
    the re-enable then CANCELLED that queue - so the last session's dead, cars
    and memories survived, the counts read as met and no fresh fill ran. Now a
    re-enable with anything still around finishes a full reset FIRST: every
    spawn and memory is cleared, any create still in flight is reaped (deleted,
    not adopted), the reset also waits for the async create queue to drain (with
    a 30 s safety valve), and only then does the enable fill repopulate the
    neighbourhood from scratch. The spawn manager and the waves stay gated until
    the city is genuinely empty, so nothing spawns into a half-cleared world.
  * DISABLING NOW RESTORES THE ORIGINAL GAME STATE EXACTLY. "Keep Original
    Parked Cars" ADOPTS the game's own parked cars (mission entity, engine off,
    fires off, dressed, a door flung open); "releasing" one used to just FORGET
    it, so all of that stuck around forever after the mod was disabled. Now every
    place a car is handed back (clear, distance cull, toggle-off, shutdown)
    reverts it: door shut, body repaired, the game's fires back on, and the
    mission-entity flag cleared - the game simply owns it again, left where it
    stands.
  * The log says "Dead City: re-enabled with the last session still around -
    finishing a full reset before the prefill" and "Dead City: fresh reset
    complete - prefill starting" when a reset runs.
--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.11 (2026-12-20) - the dynamic-spawn fix + the driving bias
--------------------------------------------------------------------------------
  * NOTHING SPAWNS WHILE DRIVING ANYMORE. The 0.3.10 log proved the async create
    pipeline JAMMED: the enable prefill (24 creates at once) saturated the game's
    create system the moment driving started, ~24 tasks stalled and went "late",
    and a late task was only given up after 10 MINUTES - longer than most sessions.
    They pinned the pipeline's total cap, createCapFull() stayed true, and EVERY
    spawn kind died for the rest of the session (the streets drained to 0 while
    driving). Three fixes: concurrency halved (12 creates in flight, so the prefill
    no longer floods the system into a stall), a stalled task is given up after 75 s
    instead of 10 minutes (the pipeline self-heals), and once 8 tasks are stalled
    the mod STOPS ISSUING into the drowning create system instead of forcing more
    creates into it.
  * THE CITY STOCKS UP AHEAD OF YOU. About six fresh spawns in ten now form in a
    ~120 degree cone around the way you are facing (cars, traffic, roadblocks and
    zombies), so the wrecks and the dead gather in your path as you drive into it.
    The other 40% stays uniform, and the enable fill itself is still all-around.
    Remembered spawns (the ones that return where they fell) are unaffected.
  * Spawn bands are unchanged: fresh spawns already form 150 m+ out (traffic
    150-180/260 m, parked cars 150-200 m, zombies 230-270 m). What felt "too
    close" was the jam killing the refills, not the bands.
--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.10 (2026-12-20) - the load-safe disable + the traffic fix
--------------------------------------------------------------------------------
  * LOADING RIGHT AFTER DISABLING NO LONGER CRASHES. The controlled test: Dead
    City enabled, then disabled, then LOAD the last save = crash (an assert inside
    the game's own script code); Kerosene alone loads fine. The cause: the 20 s
    "restore window" (which re-asserts the world release after a disable) and the
    create collector were calling game natives WHILE the game was tearing the world
    down to load the save. 0.3.10 detects any load / scene transition and makes Dead
    City go COMPLETELY SILENT - no game natives at all - until the world settles.
    The log says "Dead City: load/transition detected" when it happens.
  * ABANDONED TRAFFIC NO LONGER STARVES BEHIND A JAMMED CREATE PIPELINE. The
    in-flight cap used to count EVERY outstanding create, including ones the game
    had stalled: a few stuck parked/zombie creates could block abandoned traffic at
    "0 of 150" for minutes. Now a stalled create is still watched to the end (no
    ghost cars) but stops counting against the cap, so the other spawn kinds keep
    flowing. A hard total cap still bounds the list.
  * MORE DIAGNOSTICS IN THE LOG. "traffic: N alive + N in flight of N (cap ...)"
    whenever a traffic job runs, "Empty Streets: found N peds / N vehs, removed N"
    every 10 s (so a collection problem is tellable apart from a rule problem), and
    the in-flight create count at the moment of a disable.
--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.9 (2026-12-20) — the async spawn pipeline
--------------------------------------------------------------------------------
  * SPAWNS ARE NOW ASYNC AND PARALLEL. 0.3.8 (and earlier) spawned one entity at
    a time through ViceHook's spawn task, which BLOCKS the worker until the game
    streams it - at the far bands that is up to ~12 seconds per car, and the game
    often times out at 300 frames. 0.3.9 fires the game's own create native
    directly for many entities at once (up to two dozen in flight), preloads the
    model first, and lets the game build them in parallel. The enable prefill
    fills your block in seconds instead of minutes, and the streets keep stocking
    while you drive.
  * NO MORE GHOST CARS. A timed-out spawn task used to complete LATER as an
    entity no Dead City list knew about - an unstreamed low-poly car that
    vanished when you touched it. The new collector reaps EVERY create it
    issued: when the game finishes one it adopts it (mission entity, dressed,
    counted) or removes it, so nothing half-built is ever left standing.
  * THE STREETS STAY EMPTY. Because a spawn job no longer waits on the game's
    stream, jobs finish in a frame and the 2-second sweep actually runs - the
    NPCs and random street scenes you used to see linger until you got close are
    swept on schedule.
  * REFUSALS ARE FORGIVEN. The game refuses creates when its spawn system is
    saturated - that is the SYSTEM's problem, not the model's. A refusal now only
    counts against a model when other spawns are landing in the same moment; the
    blacklist self-heals (a blacklisted model gets another chance every 10 s), so
    a flood no longer kills all three zombie models for the session.
  * MEMORIES SURVIVE A REFUSAL. A recalled car or zombie whose create is refused
    has its memory record put back for a later pass, so a transient refusal never
    loses a remembered car or the dead where they fell.

--------------------------------------------------------------------------------
 WHAT IS NEW IN 0.3.8 (2026-12-19/20) — the smooth-everywhere pass
--------------------------------------------------------------------------------
 * ENABLE FILLS YOUR BLOCK. For the first ~20 seconds after Enable every spawn
   band works CLOSE (parked cars and traffic from 25 m out, roadblocks from 40 m,
   the dead across 30..250 m), so the neighbourhood is a dead city right away
   instead of an empty circle with a thin ring of cars 150 m out. When the counts
   are met (or the 20 s are up) the no-pop-in bands come back: cars and traffic
   150..200 m, zombies 230..270 m — so driving never catches a car appearing in
   front of the camera.
 * KEEP ORIGINAL PARKED CARS (new switch, ON by default): only the TRAFFIC goes.
   The game's own parked cars stay and Dead City ADOPTS them (see the feature row
   below) - they cost no spawn task and no streaming, which is exactly what the
   game runs out of while you drive fast.
 * THE TICK GOT CHEAP. Spot occupancy is a cache now and the memory-record scans
   are pure arithmetic: the old per-record native storms made 85..120 ms frames
   (the "tick took" lines in ViceHook.log, roughly 8 fps while driving, which also
   starved the streaming and spawn systems). The vehicle sweep radius came down
   from 1500 m to 700 m with the same effect.
 * NO MORE "faulted in job" ACCESS VIOLATIONS: a spawn job announces itself to
   the tick, which keeps its culls, sweeps and clears off the entity lists while a
   job waits inside the game's create task. A clear asked for mid-job is queued
   and applied the moment the worker is quiet (so switching off empties the street
   as soon as the last spawn lands, never later than before).
 * THE MOD NOW COORDINATES WITH THE GAME: when a spawn call stalls, the whole mod
   backs off for a few seconds (one spawn per job, jobs 1.5 s apart) and while you
   drive fast the batches halve. Fewer cars, but fully streamed ones - the pile of
   half-streamed low-poly orphans came from forcing spawns into a queue that was
   already 300 frames deep. Recall jobs that can bring nothing back wait 2 s
   instead of spinning on a full scan four times a second.
 * The criminal-profile (psychometer) corrections are quiet now: one log line per
   character per minute instead of one per second.

REQUIRES:  Kerosene 0.10.0 or later (addon API 1.1) running under ViceHook,
           offline story mode. Not for online.
           The standalone build (see STANDALONE BUILD below) skips Kerosene
           and only needs ViceHook.

--------------------------------------------------------------------------------
 INSTALL
--------------------------------------------------------------------------------
1. Copy  DeadCity.asi  into the same folder as  Kerosene.asi  (your mods
   folder).
2. Start the game — or, if it is already running, press  Insert  in game
   (ViceHook's reload key) to load the new file.
3. Open the Kerosene menu and go to  Addons > Dead City.  A corner message
   confirms it loaded.

If it does not appear, see TROUBLESHOOTING below.

--------------------------------------------------------------------------------
 STANDALONE BUILD  (no Kerosene)
--------------------------------------------------------------------------------
 The SAME dead city, without Kerosene.  build_standalone.bat  compiles the
 very same  src\deadcity.cpp  (with /DDC_STANDALONE) into
 DeadCityStandalone.asi: instead of the Kerosene page it runs its own two
 script fibers and an on-screen menu you open with  F5.  It STILL NEEDS
 ViceHook (ViceHook.dll — the natives, spawning, the overlay and the keyboard
 all come from it); only Kerosene is gone.  This is the portable build — the
 one to put on git.

 INSTALL (standalone):
 1. Copy  DeadCityStandalone.asi  into the mods folder, next to
    ViceHook.dll.
 2. Start the game (or press Insert).  ViceHook.log  gains
    "plugin DeadCityStandalone.asi loaded" and
    "Dead City (standalone) loaded — F5 opens the menu".
 3. Press  F5  in game: the Dead City menu opens — the same page as the
    Kerosene addon, item for item (the same switches, counts, radii, rates
    and states, the same Clear My Spawns and Reset actions), driven from the
    keyboard.

 CONTROLS (standalone menu):
   F5          open / close the menu
   Up / Down   move            (or the d-pad)
   Left/Right  change a value  (or the d-pad)
   Enter       run an action   (or type into Lock Score)
   Esc / Back  close
 The game is NOT paused while the menu is open, exactly like the Kerosene
 page.  Your settings save to  DeadCity.ini  beside the .asi.

 ONE AT A TIME:  DeadCity.asi (the Kerosene addon) and
 DeadCityStandalone.asi are the same mod.  Both may sit in the mods folder —
 each starts PAUSED (the addon off until its page is enabled; the standalone
 master off until you flip it with F5) — but enable only ONE at a time, or
 the city runs twice (double spawns, two menus).  To test the standalone,
 remove DeadCity.asi or leave the Kerosene Dead City page off.

--------------------------------------------------------------------------------
 THE SWITCHES  (Addons > Dead City)
--------------------------------------------------------------------------------
WORLD
  Enable Dead City .... The master switch (v3.6: NOT saved — it ALWAYS starts OFF at every game launch; enable it manually each session). Off, Dead City
                        is paused: spawns removed, world holds released, clock
                        and weather handed back, police response restored —
                        and the rest of the page hides until you switch it
                        back on. Every feature below starts ON — night and fog
                        excepted (the optional mood): flipping this on runs the full
                        dead city; switch features off to taste.
                        WORLD RESTORE (v0.3.18): switching off re-enables
                        EVERY generator area the mod switched off while you
                        drove (not just the one around the disable point), and
                        after a save load the release is re-asserted once the
                        world settles - so the loaded save's traffic and
                        pedestrians are not left blocked (the empty-world-
                        after-load fix).
  Empty Streets ....... No traffic, no pedestrians, no police, NO FIRES. The random world
                        is held at zero every frame, and every 2 seconds the
                        streets are SWEPT: ambient pedestrians within 300 m,
                        and every vehicle within 700 m that MOVES or carries a
                        driver — its occupants included, so nobody is left
                        standing in the street — and every fire still burning within 400 metres is
                        put out once a second (every Dead City car is born fireproof: engine and
                        petrol-tank fires off). There are no fire trucks in any table; what you saw
                        were the fires themselves. (The per-frame density holds
                        alone cannot cover every game frame — the sweep is what
                        keeps the streets truly empty; these are leonida-
                        undead's proven radii.) PARKED WORLD VEHICLES STAY: a
                        car, boat or helicopter standing still with no one in
                        it is left where it is, yours to take — and so is
                        anything a story mission owns, anything riding with a
                        protected ped, and you / your ride. With Dead City
                        enabled the only things that move on their own are
                        Dead City's zombies: every Dead City car sits still
                        until you, or a crash, moves it.
                        NOTE: this overlaps Kerosene's own World density and
                        "Keep Area Clear" options — use ONE of them, not both.
                        Unlike Kerosene's, this one leaves Dead City's own
                        cars and zombies alone.
                        Switching Parked Cars, Abandoned Traffic, Police
                         Roadblocks, Wandering Zombies or Dynamic Waves on
                         turns this ON automatically, so no live drivers or
                         pedestrians share the streets with your spawns.
  Sweep Random Events . Also sweeps the game's RANDOM STREET SCENES - the cop
                        pulling someone over, the biker gang, the person walking
                        a dog. Those are spawned by the game's own event scripts
                        as a different population type, which the Empty Streets
                        sweep (it only removes the game's random types 1-5) would
                        otherwise leave standing forever. With this ON, every
                        pedestrian is removed except your own, Dead City's spawns
                        and a story mission's characters - the rule leonida-undead
                        and Kerosene both use. The vehicles a scene left behind
                        STAY AS LOOT (the parked-cars rule). Switch OFF for the
                        old, conservative behaviour. Needs Empty Streets.
                        (saved; default ON)
  Keep Original Parked  Only the TRAFFIC goes: the game's OWN parked cars stay.
  Cars .............. With this ON (the default) the parked-vehicle population
                        is left to the game and Dead City ADOPTS the empty
                        parked cars around you: they are made part of the dead
                        city (the game cannot take them back while Dead City is on; when it is released they are handed back - door shut, body repaired - left where they stand), get the Car State
                        dress and an occasional open door, and count toward your
                        Parked Car Count. They cost NO spawn task and no
                        streaming — which is exactly the resource the game runs
                        out of while you drive fast (the half-streamed low-poly
                        cars that vanish when hit). With this OFF the parked
                        density is zeroed too and Dead City spawns its own cars
                        in their place (the pre-0.3.8 behaviour). Moving traffic
                        is held at zero either way: nobody drives. Needs Empty
                        Streets. (saved; default ON)
  Lock Time to Night .. The optional mood - starts OFF. Holds the clock at
                         00:00. Your original time is put back when you
                         switch it off.
  Lock Foggy Weather .. The optional mood - starts OFF. Forces a foggy
                         weather and keeps it: the game's weather cycle is
                         frozen while the toggle is on, and any weather a
                         mission or script forces is replaced by the fog.
                         Your weather is handed back when you switch it off.
                         NOTE: overlaps Kerosene's own Weather menu — use one
                         or the other.
  Fog Type ............ Fog / Thick Fog (default) / Sea Fog / Misty.

PARKED CARS
  Parked Cars ......... Driverless cars stand on the streets around you
                        (default 100, within 200 m). Each is placed in the
                        exact spot of a nearby empty ambient car when there is
                        one — real parking positions, real heading — otherwise
                        on a REAL ROAD NODE in the 180-230 m no-pop-in band
                        (never at your feet, never in the water — the
                        ground-snapped fallback refuses submerged spots too).
                        They are yours to drive. About three cars in four get a
                        door, bonnet or trunk left hanging open (v3.3, cabin doors weighted). Cars left far
                        behind are recycled and replaced — with Vehicle Memory
                        on (default) they are REMEMBERED and return on the way
                        back, exactly where they stood.
  Parked Car Count .... 5..200, default 100 — the DRIVERLESS cars parked around you (your loot). NOT the total: the abandoned cars on the roads are the Abandoned Traffic Count below, and roadblocks are a third kind.
  Car Radius .......... Metres kept around you (default 200); culled beyond
                        2.2x it.
  Car State ........... Mixed (75% intact / 25% wrecked, default), Pristine
                        (repaired), or Wrecked (battered, tyres burst).
  Police Cars ......... Some parked cars are police or MILITARY vehicles (cop
                        and military cars only — the same 13-model table the
                        roadblocks use), lightbar and livery included, using
                        the game's own police presets.
                        They are LOOT ONLY: while Dead City is enabled no
                        police ever respond (leonida-undead's hold set,
                        re-held four times a second) — the max wanted level is
                        capped at 0, the wanted level is disabled, police
                        ignore you, random cops never spawn, and any star that
                        somehow appears is cleared. Your original max wanted
                        level is restored when you switch it off.
  Police Rarity ....... One parked car in N is a police car (default 50, so
                        roughly 1 in 50 — rare, as asked).

ABANDONED TRAFFIC
  Abandoned Traffic ... Cars left on the streets where the traffic stopped
                        (default 150) — the city abandoned mid-rush. Each
                        spawns still on a real road (from 150 metres out, the
                        no-pop-in band) and stands in the lane to the RIGHT of
                        its own direction of travel (v3.3 - the right side of a
                        road all faces one way, the left the other, like real
                        two-way traffic), with no driver and no
                        engine: it never moves on its own. Its speed is zero
                        because nothing moves it, NOT locked - ram one with
                        your car and it rolls like real physics. About three cars
                        in four gets a door, bonnet or trunk left hanging
                        open. Cars left far behind (past 300 metres) are
                        recycled and replaced — with Vehicle Memory on
                        (default) they are REMEMBERED and return on the way
                        back, exactly where they stood. The Car State setting
                        dresses them too, and you can take the wheel of any of
                        them. Switching this on turns Empty Streets on
                        automatically — the cars you see are the dead city's,
                        never live drivers.
  Abandoned Traffic Count  4..200, default 150 — the ABANDONED cars on the roads (traffic that stopped, standing in its lanes). The driverless parked cars are the Parked Car Count above.
  Traffic Range ....... (v2.9) how far the abandoned traffic extends from
                        you: TIGHT (150..180 m), NORMAL (150..200 m,
                        default) or WIDE (150..260 m). The inner edge never
                        moves - fresh traffic still never forms at your feet
                        whatever the range. Saved.

POLICE ROADBLOCKS
  Police Roadblocks .... Roadblocks on the streets around you (default 3) -
                         like the police set them up before the city fell:
                         a POLICE OR MILITARY CAR angled across the road
                         (cop and military cars ONLY — the 13-model table,
                         re-verified against Kerosene's vehicles.txt; boats,
                         trucks and the tank are out), lightbar preset
                         included, behind a ROW OF 2-3 CONCRETE/PLASTIC
                         BARRIERS with cones, drums and BARRELS flanking it.
                         NO COPS, NO NPCs - cars and props
                         only: no driver, no engine, no task, and none of
                         them ever gets out of the car. Full physics stay -
                         ram the barriers or the car, take the police car's
                         wheel. Barrier props are models the game is verified
                         to have (Kerosene's objects.txt "Roadworks &
                         Barriers"), snapped to the ground where they stand (v0.3.19: placed exactly ON the collision ground, no hover);
                         the car follows the same rules as every other
                         spawned car: Car State dresses it, and about three in
                         four get a door left open. A model the game refuses
                         3 times is blacklisted and the rest keep going
                          (v3.7: a spawn-system timeout no longer counts as a
                          refusal - see TROUBLESHOOTING).
                         Roadblocks more than 300 metres behind you are
                         recycled and replaced — with Vehicle Memory on the
                         whole block (the car and every prop's exact spot and rotation) is
                         REMEMBERED and re-forms exactly where it stood; one
                         you are sitting in is never touched. Switching this
                         on turns Empty Streets on automatically.
                         Roadblocks keep at least 14 metres apart (v2.9) - fresh and
                         recalled alike - so two barrier rows never pile into one
                         confused mess, and the barrier props are obstacles too
                         (v2.9): no car spawns through a barrier row and no barrier
                         spawns through a car.
  Roadblock Count ...... 1..8 roadblocks, default 3.

VEHICLE MEMORY
  Vehicle Memory ...... (v2.5, default ON) THE CARS BELONG TO THE CITY, NOT
                        TO YOU: a car culled for distance — a parked car past
                        2.2x your Car Radius, traffic or roadblock past 300
                        metres — is DISABLED into a record: its spot, its
                        heading, its model, its dress (pristine or battered,
                        the same burst tyre, the same open door), and for a
                        roadblock every prop's exact spot and rotation — and re-forms
                        EXACTLY WHERE IT STOOD when you come back within 250
                        metres, out of sight when it matters (a record you
                        watch up close — within 60 m — waits until you look
                        away, for up to 15 seconds; past that a car is a
                        speck and may materialise in view). THE COUNT IS
                        ALWAYS TOPPED UP (v3.5): fresh spawns of that kind
                        fill the cap minus the slots held for the memories
                        in range, and the recall job claims those held
                        slots, so coming back brings your remembered cars
                        home while the city stays full. NO TWO CARS EVER FORM ON THE SAME SPOT (v2.7): every placement — fresh or recalled — is refused when another car (a live one, yours, or a remembered car on its way back to that spot) already holds it, so cars stop stacking on one road node and bursting apart; a roadblock whose car spot is taken is built car-less (its barrier row still goes down), and a record whose spot is taken waits for it to clear instead of blocking the whole kind. 0.3.17 adds the last-moment check: a car that would overlap another vehicle at the moment it lands is dropped instead of bursting the two apart. A
                        DESTROYED car is not remembered: destroyed stays
                        destroyed. Up to 200 vehicles are remembered; past
                        that the farthest memory is forgotten. Memories last
                        the session — a restart starts a fresh city. Switch
                        off for the old behaviour: distant cars are simply
                        gone and fresh ones spawn in their place.

ZOMBIES
  Wandering Zombies ... The three arcade zombie models wander the streets near
                        you (default 100, 5..200), in CROWDS: every spawn spot gathers
                        1-7 of the dead, fanned out a few metres — dead
                        congregate where they fell. They arrive PACED, never
                        as a flood. The living count is ALWAYS topped up (v3.5): paced crowds (one batch
                        every half second, from 100-150 m out) keep arriving
                        around you whether Zombie Memory is on or off, and with
                        memory on some of those slots are held for the specific
                        dead returning where they fell (below). Spawned by weight: 40%
                        normal male, 40% female, 20% the fat hulk-like male
                        (ag_beuz_m_01) — the rates are settings below. They
                        shamble, they do not chase from far away. Get close and
                        they attack.
                        THEY NEVER DRIVE (v0.3.18): a zombie the
                        game's ambient AI seats in a car is ejected every
                        half-second (TASK_LEAVE_ANY_VEHICLE) - they attack
                        your car from OUTSIDE (that is how you get dragged
                        out of it), never ride in one.
                        They are not knocked over by small impacts — but a
                        MOVING CAR puts one down for good instead of shoving
                        it around on its feet (v2.8: the car's reach is now a
                        BOX in the car's own space - whole car plus a metre,
                        bonnet and roof included - and only has to be faster
                        than a crawl, 1.5 m/s, so a bumped survivor can no
                        longer ride the bonnet alive until the next hit; a
                        zombie riding a STOPPED car is put down too, and a
                        crawl below 1.5 m/s still just pushes). EVERY DEATH IS
                        FINAL AND EVERY CORPSE FALLS THE
                        LEONIDA WAY: a per-frame death pass ragdolls and
                        finishes off any dead zombie the instant it dies —
                        shot, run over, slammed into a wall (v2.4 noticed
                        deaths on a half-second poll, so some bodies stood or
                        slid a beat; v2.5's death pass runs every frame).
                        WHY THE CAP: 300 active peds at once crashed the game
                        within seconds of enabling (v2.2), so this build tops
                        out at 200 — both reference mods stay far lower
                        (leonida-undead's zombie mode: 16 alive max, paced
                        spawns; Kerosene's Zombie Mode: 40). Arrivals stay
                        PACED regardless, so the flood cannot come back; if
                        the game stutters at a high count, lower Zombie Count.
                        Switching this on turns Empty Streets on
                        automatically.
                        KILLED ZOMBIES STAY: the body lies on the ground where
                        it fell, and dead bodies never get up for noise. Past
                        25 corpses the oldest are removed, and any body older than 90
                        seconds goes; "Clear My Spawns"
                        (or switching Dead City off) removes them all at once.
                        With Zombie Memory on, distant bodies sleep as
                        memories and are re-laid EXACTLY where they fell when
                        you return.
  Zombie Memory ...... (v2.4, default ON) THE DEAD BELONG TO PLACES, NOT TO
                        YOU: a zombie past 330 m is DISABLED into a record —
                        its last position, its model, whether it fell there —
                        and re-enabled AT THAT EXACT SPOT when you come back
                        within 280 m, OUT OF SIGHT when it matters: a record
                        you watch UP CLOSE (within 80 m) waits until you look
                        away, for up to 15 seconds after it fell asleep; past
                        that a re-enabled zombie is a speck and may
                        materialise in view — an unbounded gate never fired
                        on an open street and the city drained into memories
                        that never came back (the v2.5 "no zombies are
                        coming" fix). Bodies stay where they fell across the whole
                        city. ENABLING FILLS THE AREA AROUND YOU (v2.6): four
                        close knots (20-70 m) of 2-5 each appear at once —
                        pre-aged, so they do not wait out of sight — plus two
                        far knots (70-140 m) of 3-8 that wait like any other
                        memory. Clear a corner and it STAYS cleared: move 150
                        m+ and fresh knots (up to two, of 3-10 each - v3.0) form on the ~100-150 m ring
                        (100-150 m AHEAD), out of sight — you have to travel
                        to find new dead. Up to 300
                        places are remembered; past that the farthest memory
                        is forgotten. Memories last the session — a restart
                        starts a fresh city. Switch off and the dead are not remembered at all —
                        anything past 330 m is simply gone and never returns
                        (the living count is still topped up either way).
  Zombie Regrowth .... (v2.4; v0.3.16 default ON) A cleared area slowly
                        gets new dead: while nothing is known within 280 m of
                        you, 1-3 fresh zombies form out of sight on the
                        ~100-150 m ring every 2 minutes. On by default - a
                        cleared city slowly refills even if you never move on.
                        Switch it off and the city stays depleted wherever you
                        cleared it until you move on (Zombie Memory) or shoot
                        (Dynamic Waves).
  Zombie Count ........ 5..200, default 150 — the cap on how many
                        zombies may be OUT AT ONCE. NOTE (0.3.14): the game
                        stops ONE script at the peds it owns (~120-148 on this
                        build), so the mod caps its TOTAL owned peds - living +
                        corpses + in-flight creates - at 96 (0.3.15). A Zombie
                        Count above that reads as "96 of 150" and is the game's
                        limit, not a bug (see WHAT IS NEW IN 0.3.14 and 0.3.15). The
                        living count is always topped up to it (v3.5), and with
                        Zombie Memory on some slots are held for the specific
                        dead returning. Waves count against it.
                        The cap stands at 200 — 300 at once crashed it (v2.2)
                        and arrivals stay paced — but on a slow machine drop
                        this.
  Male Zombie Rate .... Spawn weight of the normal male zombie
                        (ag_beuz_m_00), in percent (default 40).
  Female Zombie Rate .. Spawn weight of the female zombie
                        (ag_beuz_f_00), in percent (default 40).
  Fat Male Zombie Rate  Spawn weight of the fat, hulk-like male zombie
                        (ag_beuz_m_01), in percent (default 20). The three
                        rates are relative weights (40/40/20 = 40% male, 40%
                        female, 20% fat); 0 switches a model off entirely and
                        all three at 0 falls back to a uniform pick. Waves use
                        the same rates.
  Aggro Radius ........ Metres at which they notice and attack you (default
                        15). They lose interest again when you get far away.
  Zombie Vision ....... SIGHT IS LINE OF SIGHT (default ON): walls and
                        vehicles block a zombie's view of you, and moving
                        slowly (crouched or careful) halves how far it notices
                        you. Break their line of sight and a chasing zombie
                        runs to the LAST PLACE IT SAW YOU, not to where you
                        are — sneaking around corners and behind parked cars
                        works. Within 5 m they notice you through anything.
                        Switch off to have them notice you by distance alone.
  Hear Shots .......... Gunshots you fire - and the HORN you sound in a
                         vehicle (v3.3) - within earshot (default 500 m since v0.3.16) draw
                        nearby zombies: they stop wandering and run towards the
                        noise, then go back to wandering once they arrive or
                        the excitement dies down.
  Noise Radius ........ How far a gunshot - and the horn - carries (default
                         500 m since v0.3.16, 30-500 - the longest reach of
                         the three noise radii; a sound anywhere around you
                         already draws the dead).
  Engine Noise ........ Driving is noise (default ON): zombies within the
                        Engine Radius of your MOVING vehicle stop wandering
                        and run towards it, and keep chasing while you drive —
                        within the Aggro Radius they attack the car. Parked or
                        crawling (under ~7 km/h) makes no draw.
  Engine Radius ....... How far the sound of your engine carries (default
                         180 m, 30-300).
  Footstep Noise ...... Running is noise, and speed is the volume: crouching
                         or walking slow stays quiet (Zombie Vision only
                         halves how far they notice you), RUNNING draws every
                         zombie within the Run Radius towards you — they keep
                         chasing while you run, like the engine. The engine
                         draws further (180 m), a gunshot and the horn furthest of all
                         (500 m, v0.3.16). Does not call waves.
  Run Radius .......... How far the sound of your running carries (default
                         100 m, 10-150).
  Whistle Radius ...... The game's own whistle gesture, amplified: AIM WITH
                        YOUR WEAPON and press the whistle button (the pad's
                        Y, the triangle). The whistle is YOUR voice: every
                        living zombie within this radius of you runs to
                        WHERE YOU STOOD when you whistled (default 50 m).
                        The aim is only the game's gesture, not the
                        destination — move off afterwards and they go to
                        that spot, not after you.
  Zombie Speed ........ Shamble / Slow / Walk (default Slow).
  Dynamic Waves ....... Noise (gunshot, horn, engine, a spot) calls a
                        wave: more zombies (default 8) spawn OUT OF SIGHT, 55
                        to 110 metres out, in knots of 1-7 per spot and about
                        half of them behind you, and run at the noise; up close
                        they attack like the rest of the horde. Waves are SILENT
                        since 0.3.16 (the corner message was removed). Waves add
                        on top of the wander
                        count (hard cap 200 zombies) and work on their own:
                        with Wandering Zombies off, wave zombies still wander,
                        attack and are culled normally.
  Wave Size ........... Zombies per wave, 2..20, default 8.
  Wave Cooldown ....... Seconds between waves, 5..60, default 20.

CRIMINAL PROFILE
  Lock Psychometer ..... (v2.5, default ON) The psychometer is the game's
                          CRIMINAL PROFILE: a score from -100 (Psycho) to +10
                          (Professional) that walks you down with every kill
                          and crime, plus the Irredeemable condition on top of
                          it. While this is on the score is PINNED where it
                          stands: every movement the game makes is undone
                          within a second — the same lock Kerosene's own
                          Criminal Profile page uses. A build without the
                          profile natives does nothing and says so once in the
                          log.
  Psychometer Who ...... Both / Jason / Lucia (saved): whose profile the lock
                          holds.
  Lock Score ........... (saved) Optional forced score — a decimal in the
                          game's own band, -100 to +10. EMPTY = whatever the
                          character has when the lock engages. A forced score
                          clears Irredeemable with it, like Kerosene's profile
                          picker.

STATUS
  Live counts of what is spawned (cars parked, traffic abandoned, roadblocks
  set, zombies wandering, zombies down) — each also showing how many are
  REMEMBERED asleep in the world (Vehicle Memory / Zombie Memory) — plus the
  current world state (streets /
  night / fog / waves / police rarity), and two buttons:
  "Clear My Spawns" — deletes every car, traffic car, roadblock, zombie and
  body Dead City made, now.
  "Reset Dead City Settings" - factory reset of DEAD CITY ONLY: master
  off, every feature switch on — night and fog off, the optional
  mood — and every setting (counts, radii, rates,
  states, speeds) back to its default. It never touches Kerosene itself,
  other addons or your game saves.

--------------------------------------------------------------------------------
 SAFE BY DESIGN
--------------------------------------------------------------------------------
* Enable Dead City (the master switch, v3.6: NOT saved) ALWAYS starts OFF at
  every game launch — you enable it manually each session; the feature
  switches all start ON — night and fog excepted, the optional
  mood starts OFF — so flipping the master on runs
  the full dead city.
  Master off hands the game back but remembers your switches — switching
  back on restores exactly what you had. Kerosene's "Turn Everything Off"
  is the explicit reset: master off AND every feature switch off; the
  page's "Reset Dead City Settings" button factory-resets Dead City in
  one click (master off, switches on — night and fog off — all
  settings default).
  Sub-settings (counts, radii, states, fog type, wave size, wave cooldown,
  zombie spawn rates) are saved in
  mods\Kerosene\addons\local.deadcity\  and can be reset by deleting that
  folder — or by pressing the button.
  NOTE (2.5): saved values override the new defaults — a saved Zombie
  Count of 300 is clamped to the new max of 200, but to get the new
  default of 100 (or any changed default) press "Reset Dead City Settings"
  (or delete that folder) once.
* Kerosene's  "Turn Everything Off"  (and switching the addon off, and closing
  the game) undoes everything: world density and police restored, clock
  restored, weather handed back to the game, all spawned cars and zombies
  deleted.
* The addon is switchable and restartable at any time from  Addon Settings.

--------------------------------------------------------------------------------
 TROUBLESHOOTING
--------------------------------------------------------------------------------
* Addon missing from the menu? Open  ViceHook.log  (next to ViceHook.dll) and
  look for lines starting with  "addon ":
    - nothing at all  -> DeadCity.asi is not next to Kerosene.asi, or the game
      was not restarted (or Insert not pressed) since you copied it.
    - "rejected"      -> another addon already uses the id local.deadcity, or
      the file is damaged.
    - "Faulted"       -> it crashed; Kerosene switches addons off after 3
      crashes in 30 s. The "Last error" line in Addon Settings says what
      happened — please report it with the log lines around it.
* Random street scenes (a cop pulling someone over, a biker gang, a person
   walking a dog) were still standing (v3.3 and earlier): those are spawned by
   the game's own event scripts as a different population type, and the Empty
   Streets sweep only removed the game's random types 1-5, so the scenes stood
   forever. Fixed in v3.4 - the new "Sweep Random Events" toggle (ON by
   default) sweeps every ped except yours, Dead City's and a story mission's.
   Make sure it is ON (and Empty Streets too). The vehicles a scene leaves
   behind stay as loot, per the parked-cars rule.
* Cars or zombies not appearing: since 0.3.9 enabling FILLS YOUR BLOCK first - the async
  spawn pipeline fills it in SECONDS (many creates in flight at once), and every band
  works close (parked cars and traffic from 25 m out, roadblocks from 40 m, the dead
  across 30..250 m), so the neighbourhood is a dead city right away. Once the counts
  are met the no-pop-in bands apply: fresh cars, roadblocks and traffic
  come 180-230 m out (traffic from 150 m) on real roads, never at your feet and never in the
  water; the living zombie count is topped up on the ~100-150 m ring (0.3.13; was
  230-270 m, so the models actually stream and the dead are visible); and the memories you left behind return exactly where they fell. Move a
  little and watch the counts under Status.
* Zombies stop near 96 even with Zombie Count 150 (0.3.14, value 0.3.15): NOT a bug. The game
  stops one script at the peds it owns as mission entities (~120 documented, the
  refusal lands at ~143-148 on this build), and Dead City issues every create from
  one script thread - so it caps its TOTAL owned peds (living + corpses + in-flight)
  at 96 to stay clear of the crashes that limit caused (two identical crashes at
  123 and 148 owned mission peds). The old behaviour - pushing past the cap - is
  what blacklisted all three zombie models and crashed the game minutes into the
  enable fill. See WHAT IS NEW IN 0.3.14.
* Cars in extreme LOW POLY that disappear when you hit them (v3.7 and earlier):
  those are ViceHook spawn tasks that timed out at 300 frames and completed
  LATER - a car appeared that no Dead City list ever got, was never made a mission
  entity and was never dressed: an unstreamed proxy the game deletes on contact.
  Fixed in v0.3.9 from the root: the mod now fires its own create natives and REAPS
  every one it issued - when the game finishes a create (or times out) the entity is
  adopted or removed by the mod itself, so nothing half-built is ever left standing.
  0.3.8's back-off (fewer, better-placed cars while the game stalls) still applies as
  a fallback. If you still see one, report it with the log.
* Stutter / low fps while driving (v3.7 and earlier): the tick itself cost up to
  120 ms in a full city (the "tick took" lines in ViceHook.log). Fixed in v0.3.8 -
  the placement probes read a cache and the memory-record scans are arithmetic.
  If your machine still struggles, lower the counts: the sweep and the caps are
  what is left.
* "addon local.deadcity faulted in job (access violation)" in the log (v3.7 and
  earlier, usually right after switching the mod off): the tick emptied an entity
  or record list while a spawn job was waiting inside the game create task, and
  the job wrote through the freed entry. Fixed in v0.3.8 - jobs announce
  themselves, the tick keeps its housekeeping off those lists while one runs, and
  clears asked for mid-job are queued until the worker is quiet.
* The game parked cars you wanted to keep are gone: that is the pre-0.3.8
  behaviour. v0.3.8 has "Keep Original Parked Cars" (ON by default) - with it only
  the moving traffic is removed, and the parked fleet stays and is adopted.
  * Nothing spawned for minutes after driving away (v3.6 and earlier): the
    game's spawn system stalls while you drive ("not done after 300 frames"
    in the log) and those timeouts used to count as model refusals, so three
    stalls blacklisted a model for the whole session - all three zombie
    models died, the memories were consumed one by one and the waves gave
    up. Fixed in v3.7: a spawn call is timed - a genuine refusal returns in
    about a frame, a stall burns 300 - and only a genuine refusal counts
    toward the blacklist. A blacklisted model's memories are now forgotten
    once, silently, instead of re-failing every pass. 0.3.9 goes further: the async
    pipeline fires many creates at once (no 300-frame stalls to count), a refusal
    only counts against a model when other spawns are landing in the same moment,
    and the blacklist self-heals so a flood cannot kill all three zombie models.
   * The whole session stopped spawning while driving (v0.3.10 and earlier): the
     async create pipeline JAMMED. The enable prefill (24 creates at once)
     saturated the game's create system, ~24 tasks stalled and went "late", and a
     late task was only given up after 10 MINUTES - longer than most sessions. They
     pinned the pipeline's total cap, createCapFull() stayed true, and EVERY spawn
     kind died for the rest of the session (the log showed the cap frozen at
     "0-2 active / 39-40 total" and endless "not done after 300 frames"). Fixed in
     v0.3.11: concurrency halved (12 in flight, so the prefill no longer floods the
     system into a stall), a stalled task is given up after 75 s instead of 10
     minutes (the pipeline self-heals), and once 8 tasks are stalled the mod stops
     issuing into the drowning create system instead of forcing more creates into
     it. If the streets still drain while driving, report the log - the new
     "traffic: ... cap N active / N total" line shows exactly what is happening.
 * The city used to stay empty when you drove away (v2.9 and earlier):
   zombie discovery formed only one small knot per 250 m, so the streets
   ahead stayed empty and the city drained into memories. Fixed in v3.0 -
   the move-from gate is now 150 m and a discovery forms up to two knots.
   If the streets ahead still stay empty, note where and report it.
 * After switching Dead City off, no ambient traffic or pedestrians came
   back (v2.9 and earlier): the world release is now re-asserted for 20 s
   instead of a few. The game's population system restarts slowly after a
   long hold - if the streets stay quiet, drive a little and wait; they
   should return on their own. (v3.6: the reliable, instant fix is to LOAD
   YOUR LAST SAVE - it brings the living city back at once, because the game
   reseeds its population on its own schedule and that can be slow after a
   long enabled session.) v0.3.18: the mod now re-enables EVERY generator area it switched off while you drove (not just the one around the disable point) and re-asserts the release once after a save load settles, so the loaded save is not left blocked. If they never do, report it with the log.
 * Zombies or cars were still standing around after switching Dead City
   off (v3.0 and earlier): a spawn job that was already running when you
   switched off finished its current spawn AFTER the clear, and the straggler
   stood there forever. Fixed in v3.1 - every batch re-checks the master
   switch on every iteration, the restore window re-clears anything that
   slipped through, and shutting the addon down pauses it. If one still
   stands, note it and report it.
 * Cars clipping into the road or glitching when they spawn (v3.0 and
   earlier): street spawns took their height from the road NODE, and node
   heights are unreliable - a stale-low node put the car inside the tarmac
   and the physics shoved it. Fixed in v3.1 - every street spawn (parked
   cars, traffic, roadblock cars, recalled cars) now probes the real ground
   at the spot and spawns a hair above it, so the car drops and settles.
  * Roadblocks and props were still standing after switching Dead City
    off (v3.1 and earlier): the roadblock build recorded itself in the
    tracked list only AFTER building, so a job that faulted mid-build
    (an access violation - it happens, see the log) left the car and the
    props already spawned in no list at all, and nothing ever deleted them.
    Fixed in v3.2 - the block is tracked from the start and every spawn is
    recorded the moment it lands, so the switch-off clear and the restore
    window always find it. If one still stands, note it and report it.
  * The game crashed when you enabled Dead City, disabled it, then LOADED
    your last save (0.3.9 and earlier): the 20 s restore window and the create
    collector were calling game natives while the game tore the world down to
    load. Fixed in v0.3.10 - any load / scene transition makes Dead City go
    completely silent (no game natives) until the world settles; the log says
    "Dead City: load/transition detected". 0.3.17 adds a second transition signal: while the player ped is gone the mod also goes silent for the frame ("Dead City: player ped gone"), covering a teardown that starts before the loading screen appears. If it still crashes, report the log.
  * Abandoned traffic stuck at "0 of N" while parked cars filled (0.3.9 and
    earlier): the in-flight cap counted EVERY outstanding create, so a few
    stalled parked/zombie creates blocked traffic for minutes. Fixed in v0.3.10
    - a stalled create is watched but no longer counts against the cap. The log's
    "traffic: N alive + N in flight (cap ...)" line shows the state if it happens.
* Cars used to stack on one spot and burst apart (v2.6 and earlier): the
  road-node snap could put several cars on the same node, and a recalled car
  could be overlapped by a fresh one. Fixed in v2.7 — every placement is now
  refused when another car (live, yours, or a remembered car returning to that
  spot) already holds it, so cars keep a 3.5 m gap and never burst. 0.3.17 adds a last-moment check: a car that would overlap another vehicle AT THE MOMENT IT LANDS is dropped (its memory kept for a later pass), so a car that streamed onto a taken spot no longer bursts the two apart. If you
  still see it, note where and report it.
* Zombies used to bug over the car alive and only fall on the second hit
  (v2.7 and earlier): the anti-knockdown setup keeps a bumped zombie on its
  feet, and the old run-over net was too narrow to catch survivors (a 4 m
  circle around the car, and only above 4 m/s), so a zombie shoved onto the
  bonnet stayed there alive until the next, faster hit. Fixed in v2.8 - the
  car's reach is now a box in the car's own space (whole car plus a metre,
  bonnet and roof included) and any car faster than a crawl (1.5 m/s) puts
  every zombie in reach down, every frame; a zombie riding a stopped car is
  put down too. If one still stands on the car, note the speed and report it.
* Zombies driving / sitting in cars (v0.3.17 and earlier): the game's ambient
  AI (and the wander / go-to-noise tasks) can seat an ambient-model zombie ped
  in a car, so a zombie could end up DRIVING one. Fixed in v0.3.18 - every
  half-second pass ejects any riding zombie (GET_VEHICLE_PED_IS_USING ->
  TASK_LEAVE_ANY_VEHICLE), and its own task is re-issued right after so it does
  not climb back in. They attack your car from OUTSIDE (that is how you get
  dragged out of it), never ride in one. If you still see one driving, report
  the log.
* Roadblocks piling into one mess, or a car spawning through a barrier
  (v2.8 and earlier): roadblocks now keep at least 14 m apart and the
  barrier props are obstacles like cars are, so fresh and recalled
  blocks never overlap and no car spawns through a barrier row. Fixed
  in v2.9. If two blocks still touch, note the distance and report it.
* A roadblock car sat ON the barriers or barrels and jumped when you got
  close (v3.2 and earlier): the police car stood only 3 m off the barrier
  row, so a large military vehicle angled 60 degrees reached its nose back
  into the row, rested on it, and the physics solver popped it when the game
  activated the car near you. Fixed in v3.3 - the car now stands 5.5 m off
  the line (clear of the row, the cones and its own footprint at every
  angle) and takes its height from the real ground at the car. If one still
  rests on a barrier, note it and report it.
* Abandoned traffic too close or too far: the Traffic Range setting
  (v2.9) controls how far it extends (Tight 150-180 / Normal 150-200 /
  Wide 150-260 m). The inner edge is always 150 m (0.3.17; was 120 in 0.3.13) - traffic never
  forms at your feet. Set it to taste.
* "spawnVehicle refused <model>" / "spawnPed refused <model>" / "spawnObject
  refused <model>" lines in the log mean the game does not have that model on
  this build; Dead City blacklists it after 3 tries and keeps going with the
  rest of the pool.
* Fog not appearing: a line  fog: "am_..." isn't a weather this game has loaded
  means that fog type isn't loaded on this build — pick another Fog Type.
* Waves not coming: they need a trigger (you fire a shot, or a zombie spots
  you) and the cooldown to have passed; "wave: N zombies" lines in the log
  confirm each one.
* Slow machine: reduce Parked Car Count / Abandoned Traffic Count / Zombie Count / Wave
  Size; spawning is batched so the game never hitches, but big numbers
  still cost a little.

--------------------------------------------------------------------------------
 REBUILDING FROM SOURCE
--------------------------------------------------------------------------------
See README.md in the project root (what the project is, the license, and the
build). Short version: install Visual Studio 2022 Build Tools with "Desktop
development with C++", then run  build.bat  — it finds the compiler itself and
produces DeadCity.asi. The ViceHook SDK is vendored in  sdk\vicehook.
  build_standalone.bat  produces DeadCityStandalone.asi — the same mod,
  same source, no Kerosene, F5 menu (see STANDALONE BUILD above).

--------------------------------------------------------------------------------
 CREDITS
--------------------------------------------------------------------------------
* Kerosene addon API (kerosene_addon.h, API 1.1) — NaVAWU, Kerosene pull
  request #30. Kerosene — ACDevkit (MIT).
* ViceHook SDK headers and natives — MIT; GTA VI natives generated from
  NativeDB via ScriptHook VI (CC BY 4.0), build 1.0.2.1.
* Zombie models and zombie-combat techniques — leonida-undead by ssyst3mfr
  (MIT): the three "ag_beuz" arcade zombie models, ground-snapping, the
  delete-by-reference trick, combat task setup.
* Weather force/freeze/hand-back recipe and the fog weather names - Kerosene's
  weather module (ACDevkit, MIT), catalogued from the game's weather.xml.
* The criminal-profile (psychometer) lock recipe - Kerosene's Criminal
  Profile module (ACDevkit, MIT).
* The driverless drive task (no-driver drive-to-coord) and road-node
  snapping - Kerosene's Auto Drive module (ACDevkit, MIT).
* Roadblock barrier models - Kerosene's data\objects.txt, verified in game on build 1.0.2.1.
* Model hashing scheme verified against Kerosene's data files (low 64 bits of
  MurmurHash3_x64_128, seed 0, of the lower-case model name).

Have fun in the dead city.
================================================================================