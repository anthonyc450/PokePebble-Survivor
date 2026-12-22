![PokePebble Survivor at sunset in the volcanic valley](media/cover.png)

# PokePebble Survivor 3.9

PokéTide by Mnilax (https://x.com/Mnilax). Original repository: https://github.com/Mnilax/poketide

Pick a partner, dodge elemental attacks and build a set of moves that can carry you through the next wave. Cross the edge of a clearing to escape a crowded fight. The Pokémon chasing you can follow you into the next one.

[Install from the Pebble Appstore](https://apps.repebble.com/15b1ad4fadd44e7b89ae8a56) · [Download the PBW](https://github.com/anthonyc450/PokePebble-Survivor/releases/download/v3.9.0/PokePebble-Survivor-3.9.0.pbw) · [Watch Mega Mode](media/gameplay.mp4) · [Sprite credits](resources/encounters-credits.md)

| Mega Mode | Wrist Mode | Off Wrist Mode |
|:--:|:--:|:--:|
| ![Mega Mode on the Time 2 emulator](media/emery_gameplay.gif) | ![Wrist Mode with Classic controls](media/emery_wrist.png) | ![Off Wrist Mode with Sideways controls](media/emery_offwrist.png) |

**Pebble Time 2** includes 13 solo modes, four difficulty settings, 31 arenas and 16 special attacks. Other supported Pebbles run the compact game. Both versions play offline. This is a free, unofficial fan adaptation.

The Pebble port adds physical button controls, scrolling between arena panels, watch-sized artwork and a new combat and progression system. The [original license](resources/poketide-LICENSE), [component notices](resources/poketide-NOTICE) and [upstream attribution files](third-party-notices.zip) accompany this adaptation.

## Start a run

Choose a partner, press Select and use Up or Down to change the highlighted setting. Select advances through mode, how you hold the watch, region, rift type and difficulty, skipping fixed options. Select on Ready starts. Back goes to mode selection or back to the roster.

After choosing a game mode, select **Wrist Mode** for an upright display or **Off Wrist Mode** for a sideways display. Off Wrist turns the game and menus immediately, even on a flat table. It starts with the three buttons above the screen on the first use. Tilt the opposite edge down for about half a second to flip the view. Flat and upright positions keep the last side. The game remembers your choice on launch. Select Wrist Mode to return to upright.

For manual rotation, highlight **Off Wrist Mode** and hold Select to cycle through Auto, 3 buttons on top and 3 buttons below. Tap Select to confirm. During play, press Back, then Up for Settings. Hold Select to lock the current side or unlock it. A short Select press in Settings still toggles vibration. Wrist Mode always stays upright.

Cross a screen edge to enter the adjacent panel. The coordinate banner shows your new location. Red marks indicate offscreen enemies. Gold marks indicate bosses. Trees, rocks, water and other large props block movement. The world layout is repeatable when you return. Pursuers retain their HP and travel through the previous panels to reach you. Rifts, the cave, Judgment and final fights are enclosed.

### Movement layouts

**Wrist Mode** defaults to **Classic**. Tap Up or Down for vertical steps. Hold Up to move left or Down to move right.

**Off Wrist Mode** defaults to **Sideways**. The two outer buttons on the three-button edge follow the display in either grip. Tap left or right to step that way. Hold left to move up or hold right to move down. Select, Back and menu navigation keep their usual functions.

Each mode remembers its own layout. In Settings, hold Up or Down to open Controls for the current mode. Tap Up or Down to compare layouts. Select saves the displayed layout. Back leaves it unchanged. You can also hold Up or Down while highlighting Off Wrist Mode to edit its layout. Sideways is available only for Off Wrist. The four other layouts use the physical Up and Down button names in either orientation.

| Layout | Tap Up | Tap Down | Hold Up | Hold Down |
| --- | --- | --- | --- | --- |
| Classic | Up | Down | Left | Right |
| Side taps | Left | Right | Up | Down |
| Flip holds | Up | Down | Right | Left |
| Flip side taps | Right | Left | Up | Down |

Automatic moves, up to four at once, fire as enemies enter range. Tap Select to see your moves. Back pauses. Choose Up while paused for sound and haptics. From Charmander, Up once selects the Lab, twice selects Settings and three times selects Credits. Level-up cards grant moves, ranks and stat upgrades.

In Settings, Up and Down adjust speaker volume in 10% steps. Zero mutes it. Select toggles vibration and Back returns. A successful hit on a monster gives a short pulse. Taking damage gives two longer pulses and takes priority over an outgoing hit. The Time 2 uses synthesized speaker notes for combat, special attacks, leveling up and game results.

## Special attacks on Pebble Time 2

At level-up, highlight any card and press Select to read its description. Up and Down compare the other offers while time is frozen. Back returns to the list and keeps your point. Press Select on the description to take the displayed upgrade. For attacks, the numbers show damage before conditional bonuses and the recharge time for the proposed rank.

All specials start locked each run. At level-up, spend your choice on a named special boon to unlock just that attack at rank 1. The first offer matches your partner, then offers rotate through the other specials. You can pass on an offer and take a different card. Each extra point in a special adds one damage per hit, up to rank 5. Automatic moves and Lab upgrades never unlock specials.

After your first unlock, hold Select for half a second during combat, then release it. The action freezes while you choose with Up or Down. The cursor skips locked moves across four pages of four. Press Select again to fire or Back to cancel. The menu remembers the last one fired during the run.

- Heat Wave hits all nearby enemies at once.
- Leaf Storm follows you and hits nearby enemies three times.
- Hydro Pump aims at the nearest enemy and pierces enemies in a straight line.
- Thunderbolt jumps between up to four different enemies.

### The twelve new PokéTide attacks

| Special | Effect |
| --- | --- |
| Venoshock | Splashes poison around a target, then hits that spot again. |
| Metal Burst | Stores damage taken for three seconds and releases a counterattack. |
| Avalanche | Places a row of ice blocks that stop and damage enemies. |
| Phantom Force | Blinks past the target and strikes on landing. |
| Tailwind | Sends repeated gusts that push smaller enemies away. |
| Electroweb | Links up to six targets so each shares a portion of subsequent hits. |
| Knock Off | Finishes weakened foes and chains to the next target after a knockout. |
| Attack Order | Sends six homing insects after nearby targets. |
| Rollout | Rolls a boulder that grows stronger with each hit. |
| Circle Throw | Hurls a smaller enemy and damages the area where it lands. |
| Charm | Turns up to three smaller enemies against other foes. |
| Scale Shot | Fires eight curving scales that grant brief protection on hit. |

For a quick test, pick Charmander and choose Heat Wave at level 2 and Venoshock at level 3. Hold Select, release, press Down to change pages, then tap Select to fire. The other partners' second offers are Phantom Force, Rollout and Scale Shot.

The footer shows Locked until you choose a special boon. The lightning bolt then shows Ready or the seconds remaining. All 16 share a 12-second recharge measured in active gameplay. If there is no valid target in range, the charge stays ready. Special attacks are separate from your four automatic move slots.

The supplied PokéTide archive's `assets/moves12` provides the 12 icons and 14 effect sheets. The importer verifies the original PNGs against their hashes, frame shapes and shades. The game plays all 33 source frames with the game's element colors mapped to the 64-color display. Positions, sizes and directions follow the watch combat system. The one-frame Scale Shot sprite animates through its curved flight.

## Difficulty

Standard starts with no modifiers. Each of up to three altar levels adds 15% enemy density, 10% enemy HP and 20% coins in eligible modes. The 10 Hz clock rounds spawn intervals. Stand on a red altar for two seconds to raise the tier during a run. Daily fixes the setup. Some modes replace normal gold or spawn rules.

Long runs now increase enemy strength past the first eight minutes. The first six tiers begin at 0, 75, 150, 240, 340 and 450 seconds. Later waves keep growing in strength while the spawn rate stays bounded. XP costs rise more steeply after level 12. Collecting a large group of drops banks the extra XP and gives you at least four seconds of combat between ordinary upgrade cards. The footer shows a countdown if another level is already earned. Standalone rifts use boss-health milestones.

### Dodging

Bosses mark the ground before they strike. A two-note cue and a countdown give you 1.8 to 2 seconds to move. Get outside a circle or a diagonal strip. Move sideways out of vertical lanes and up or down out of horizontal lanes. The on-screen dodge prompt follows the saved control layout. The marks stay at the original target even when you move. The final boss cycles through all four shapes and shortens the time between warnings as its health drops.

Some wild enemies stop and charge a ranged attack for 1.2 seconds. Four small markers show where the shot is aimed. The red ring distinguishes an incoming projectile. It travels along the original aim and stops at trees, rocks and water. Move off that line or interrupt the shooter before launch. Only one enemy shot can be active. Enemies use their PokéTide types, including poison for Zubat, flying for the regional birds, grass for Smoliv and fire for Numel. Rift bosses use the selected element. The attack costs one HP on contact.

Automatic attacks now take 0.1 to 0.2 seconds longer between shots at rank 1. Rank and haste bonuses still shorten those intervals. Special attacks retain their separate 12-second recharge.

## Modes

- Quick Play has six 35-second waves with paired attackers and a seven-second surge near the end of each wave. Minibosses arrive at 35 and 105 seconds. The final fight starts at 3:30.
- Classic lasts 30 minutes before the finale. Kanto, Johto, Hoenn and Sinnoh feature Mewtwo, Lugia, Kyogre and Dialga with circle, column, tide and diagonal attacks. The other maps lead into Judgment.
- Endless is practice without Lab payouts. Clear the survivors of each 60-second wave. Every fifth wave adds a boss. HP scales by 5% of base per wave.
- Daily Challenge uses the UTC date to seed a partner, region, spawns and cards. Lab bonuses are disabled. This is a local rotation, independent of the website's server seed.
- Mega Mode gives each roster position a corresponding powered partner and two starting moves. Enemy strength rises from double to triple over 25 minutes.
- Gengar's Cave uses three waves per floor, darkness and six healing candles. Defeat Gengar on floor seven and continue through endless floors.
- Amber Ebb and Shore Expedition are local extraction variants in the Drowned Vale and on the coast. Collect gold crates. Reach the green pad near the lower center at minutes 3, 7, 11, 15 or 18. Stay for five seconds, or eight in the last window. Only successful evacuation banks your haul. The run closes at 20:30.
- Legendary Rift gives you two minutes to defeat a legendary. In the standalone fight, the boss awards level-up choices at 75%, 50% and 25% health. Charm and Circle Throw need smaller enemies, so they stay out of the standalone draft. During eligible runs a blue rift can take you to a temporary fight and then return you to your previous panel with your special boons intact.
- Judgment starts in the ruins. Arceus is invincible. Survive its attacks and incoming legendaries. Standalone Judgment grants one XP every two seconds of survival.
- Fusion starts with two partners' signature moves. This is an offline interpretation of the Fusion event. It does not redeem cosmetic skins.
- Training runs without Lab payouts. Random rolls both a partner and region.

## Maps

Choose the nine regions, Shady Forest, Crystal Cave, Ash Volcano, or Cycle Biomes. Cycling switches every four minutes. The 18 elemental rifts are Eternal Meadow, Igneous Volcano, Sea Grotto, Emerald Jungle, Volt Plant, Eternal Glacier, Ancient Dojo, Toxic Swamp, Red Desert, Sky Peak, Mind Temple, Hive Forest, Ancient Quarry, Gloomy Graveyard, Dragon Sanctuary, Dark Alley, Steel Fortress and Enchanted Forest. Judgment uses the Ruins of Judgment.

The maps and event systems are watch-scale adaptations with smaller encounter pools and local rewards. Server rankings, online inventory, event calendars, remote claims, co-op and duel are omitted.

## Build and checks

Build with `pebble build` in the SDK 4.44 shell. The PBW filename follows the project folder. All generated artwork is included. To regenerate the extended sprites use `python world_art.py /path/to/poketide-main.zip`. Full additional artist credits are in resources/encounters-credits.md.

To refresh the other assets from the supplied archive, run `python motion.py /path/to/poketide-main.zip` with Pillow. In PowerShell, run `.\special_art.ps1 -Archive D:\poketide-main.zip` and `.\scenery.ps1 -Archive D:\poketide-main.zip`. Rebuild after changing the artwork.

```sh
gcc -O3 -DPBL_PLATFORM_EMERY modes_test.c -o build/world && build/world
gcc -O3 -DPBL_PLATFORM_EMERY test.c -o build/game && build/game
gcc -O3 -DPBL_PLATFORM_EMERY feedback_test.c -o build/feedback && build/feedback
gcc -O3 -DPBL_PLATFORM_EMERY special_test.c -o build/special && build/special
gcc -O3 -DPBL_PLATFORM_EMERY pack_test.c -o build/pack && build/pack
gcc -Iqa -O2 qa/art_test.c -o build/art_test && build/art_test
gcc -Iqa -O2 qa/rotation_test.c -o build/rotation_test && build/rotation_test
gcc -DPBL_PLATFORM_EMERY -O2 qa/combat_test.c -o build/combat_test && build/combat_test
python3 qa/check_bundle.py build/reefguard.pbw
python3 qa/sound_check.py
python3 qa/balance.py balance-350
python3 qa/rotate_emulator.py
python3 qa/layout_emulator.py
```

Run `python3 qa/soak.py build/qa-hour 36030 100` from the project directory on Linux for a real-time hour in each mode. The 13 parallel host processes compile the actual C game with memory and undefined-behavior checks. They use a Pebble API test harness for graphics, timers, speaker and motor calls. The last argument is milliseconds per gameplay tick. Set it to 0 for an accelerated run.

`python3 qa/playtest.py` installs the release on the Emery emulator and uses the buttons to exercise all modes, saving screens under `build/`. For a controlled recording, run `python3 preview.py --specials`, build inside `build/preview`, then run `python3 qa/capture.py` and `python3 qa/recording.py` from the main project. This separate demo uses a different app ID, fixed enemy positions and a shortened Metal Burst charge. To record incoming fire, replace `--specials` with `--ranged` and pass `--ranged` to the capture and recording scripts too.

## Artwork

[SpriteCollab](https://github.com/PMDCollab/SpriteCollab) art from the supplied PokéTide archive is used under [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/). Noncommercial use only. Idle frames were cropped and converted to Pebble colors and monochrome. The encoded frames are included in src/c/art.h.

- Charmander, Bulbasaur and Rattata by CHUNSOFT and ShyStarryRain
- Squirtle by CHUNSOFT, ShyStarryRain and SilverDeoxys563
- Pikachu by CHUNSOFT and SilverDeoxys563
- Zubat by CHUNSOFT and Tacocoa
- Gengar by CHUNSOFT, Emboarger and Tacocoa

Pokémon © Nintendo / Creatures Inc. / GAME FREAK inc.
Arena terrain uses adapted tiles from PokéTide assets/regions/kanto.png. Trees, rocks and water block player and enemy movement. Grass and flowers are walkable.

The Time 2 build includes SpriteCollab walking, shooting and damage frames and the PokéTide level-up effect. The encoded art is included. Use motion.py with the supplied ZIP path to regenerate the action frames.
Version 2.1 slows automatic moves, lowers damage and reduces Haste scaling. On Time 2 tap Select in combat to see damage per hit and cooldown in seconds.
Version 2.2 adds directional cast poses, distinct move animation and impact art. PokéTide fire, water, grass, zap and dust effects are adapted from pixelfx (Patch and Hugo Duprez). See resources for the supplied license and provenance. Rock Slide uses the supplied rollout boulder frames. Run preview.py from this directory to create a separate emulator fixture in build/preview.
