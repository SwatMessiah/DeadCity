# Credits & Licenses

Dead City is built on — and vendors — material from other projects. **Every part keeps its own
license**; the terms in [LICENSE.md](LICENSE.md) govern Dead City's own code and files only.

| Component | What it is here | License | Where |
|---|---|---|---|
| **Kerosene** — [ACDevkit](https://github.com/ACDevkit/Kerosene) | The host mod: the addon page Dead City plugs into; the world-hold, weather and vehicle-preset recipes; the criminal-profile lock recipe | MIT — (c) 2026 ACDevkit and the Kerosene contributors | license text: `include/Kerosene-LICENSE`; credited in `src/deadcity.cpp` |
| **Kerosene addon API v1.1** — [NaVAWU](https://github.com/NaVAWU) (PR #30) | The addon API the Kerosene build is written against | MIT (as Kerosene) | `include/kerosene_addon.h` (license: `include/Kerosene-LICENSE`) |
| **ViceHook** — [trustno1-coder](https://github.com/trustno1-coder/ViceHook) | The natives layer, spawn system, on-screen overlay and keyboard that both builds run on | MIT | `sdk/vicehook/LICENSE` |
| **GTA VI NativeDB via ScriptHook VI** — [modpapi](https://github.com/modpapi/scripthook-vi) | The native names, ids and types behind `natives.h` — data only; no ScriptHook VI code is used | CC BY 4.0 (data only) | `sdk/vicehook/NOTICE.md` + the `natives.h` header |
| **MinHook** — Tsuda Kageyu | Inside ViceHook itself (fetched at ViceHook's build time; not vendored in this repo) | BSD 2-Clause | noted in `sdk/vicehook/NOTICE.md` |
| **leonida-undead** — [ssyst3mfr](https://github.com/ssyst3mfr) | The zombie techniques and model choices Dead City's zombie behaviour is modelled on (verified in game on this build) | MIT | credited in the `src/deadcity.cpp` header |

## The game

GTA VI is a trademark of Rockstar Games / Take-Two Interactive. Dead City is an **independent
project** and is not affiliated with Rockstar Games, Take-Two, or the authors of any tool above.
The mod contains no game code, data or assets — it needs your own copy of the game. Any
screenshots or artwork shown with the mod display the game's own art, which belongs to its
publisher.