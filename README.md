<img src="media/banner.png" width="100%" alt="PokePebble Survivor — Pikachu and Gengar face off across a forest clearing with Bulbasaur, Charmander and Squirtle.">

# PokePebble Survivor 4.5

PokéTide by Mnilax (https://x.com/Mnilax). Original repository: https://github.com/Mnilax/poketide

**How long can you outrun Arceus on a Pebble?** In Judgment, you can’t knock it out. Dodge its attacks while more legendary Pokémon join the chase.

Judgment is one of 13 solo modes in this free, offline arena survival game for Pebble Time 2. Your partner attacks automatically. You steer through the swarm, collect XP and decide when to unleash a special. Other supported Pebbles run the compact game.

[Get it on the Pebble Appstore](https://apps.repebble.com/15b1ad4fadd44e7b89ae8a56) · [Download 4.5 for sideloading](https://github.com/anthonyc450/PokePebble-Survivor/releases/download/v4.5.0/PokePebble-Survivor-4.5.0.pbw) · [Download the 4.2 trailer (MP4)](https://github.com/anthonyc450/PokePebble-Survivor/raw/refs/heads/main/media/gameplay.mp4) · [Sprite credits](resources/encounters-credits.md)

| 4.2 gameplay trailer | Wrist Mode | Off Wrist Mode |
|:--:|:--:|:--:|
| [![Time 2 gameplay with Squirtle, Bulbasaur and Pikachu evolving into Raichu](media/emery_gameplay.gif)](https://github.com/anthonyc450/PokePebble-Survivor/raw/refs/heads/main/media/gameplay.mp4) | ![Wrist Mode with Classic controls](media/emery_wrist.png) | ![Off Wrist Mode with Sideways controls](media/emery_offwrist.png) |

## On Pebble Time 2

- **Choose from 25 partners.** Pick Pikachu or one of 24 starters from Kanto through Galar. Evolve during a run. Between runs, spend coins in the Partner Lab to raise your favorites’ starting HP.
- **Pick a challenge.** Clear six waves in Quick Play, race the two-minute clock in Legendary Rift or try the Daily Challenge. Four difficulty settings range from Standard to +3.
- **Use the terrain.** Explore 31 arenas. Duck behind trees to block enemy shots, then slip into the next clearing. Wounded enemies can follow you there.
- **Build a move set.** Combine up to four automatic moves and unlock special attacks from a pool of 16. Chain Thunderbolt through a crowd or cut off a pursuit with Avalanche.
- **Play upright or sideways.** Wrist Mode and Off Wrist Mode remember separate button layouts. Adjust the speaker volume and toggle vibration in Settings.

## What’s new in 4.5

On Pebble Time 2, **[31 legendary bosses](BOSSES.md) each have a signature attack**. Dodge Zacian’s crossing blades, slip between Kyogre’s waves and watch for Arceus’s nova. Seven sound cues and animated effects help you spot attacks. A **+** beside the move name signals phase two at half health, or after 45 seconds against Arceus.

- **Bosses hit harder.** Standard ground strikes deal 4 HP, rising to 5 in phase two. Add 1 HP at +2 or +3 difficulty. Boss contact normally costs 4 HP. Mega, deep cave floors and Judgment have their own scaling.
- **Upgrades take longer.** Ordinary choices are at least six seconds apart. In Legendary Rift, earn choices at 70%, 50%, 30% and 15% boss health, at least four seconds apart. Judgment grants one survival XP per second.
- **Other supported Pebbles** keep the compact 4.4 gameplay.

## Changes in 4.4

Bosses and minibosses stay clear of the health and XP bars. Messages move to an open part of the arena so you can see your partner and the boss during attacks. At the edge of the field, only the artwork moves inward. Hitboxes, movement, attacks and difficulty are unchanged.

## Changes in 4.3

Bosses and minibosses are easier to spot in a crowd. Their longest visible side now measures 25 pixels, compared with up to 21 for your partner. On Aplite, those sizes are 19 and 16 pixels. Regular enemies keep their original size, even when they share artwork with a boss. Hitboxes, damage and dodge timing are unchanged.

## Changes in 4.2

Coming from 3.9? Choose from 24 starters across eight generations plus Pikachu. Your partner turns to aim, grows stronger at levels 5 and 10, and faces [rival starters](media/rivals-311.mp4) that appear in stronger forms as the waves advance.

### Pebble Time 2

- In standalone Legendary Rift, Pikachu starts with 10 HP before Lab training. Thunder Shock gains 1 damage and takes 0.7 seconds between shots at rank one. Water starters fire Water Gun every 1.0 seconds on +2 and +3, retaining their extra damage. Grass starters can use Vine Whip at 54 pixels. Temporary rifts keep the regular moves.
- Standalone Judgment awards an extra XP every four seconds until level 10.
- Quick Play +3 increases regular enemy HP by 26% and boss HP by 30% over Standard. Attack warnings, spawn timing and contact damage stay the same.
- The Time 2 holds 96 sprite frames in memory. Combat waits when a system overlay takes focus or the previous update is still waiting to be drawn.

## Changes in 4.1

- Shots expire when their target falls. A new enemy can safely reuse the same slot. Pursuers wait for a clear entrance when a shoreline blocks the next panel.
- In standalone Judgment, survival grants 1 XP per second. Arceus closes in faster at each difficulty, and summoned enemies gain HP and arrive more frequently.
- Legendary Rift starts at 160 boss HP before difficulty modifiers. Temporary rifts retain their own scaling.
- A Water starter's Water Gun gains 1 damage on +2 and +3. This also applies when an altar raises the difficulty during play. Other partners and attacks keep their normal damage.
- Quick Play keeps its six waves, 420 base HP final boss, warning periods, contact damage and dodge timing.

This is an unofficial fan adaptation.

The Pebble port adds physical button controls, scrolling between arena panels, watch-sized artwork and a new combat and progression system. The [original license](resources/poketide-LICENSE), [component notices](resources/poketide-NOTICE) and [upstream attribution files](third-party-notices.zip) accompany this adaptation.

## Start a run

Choose from 24 starters from Kanto through Galar plus Pikachu. Tap Up or Down to browse, hold Down to jump three slots or hold Up for Settings. Tap Up from Charmander to reach the Partner Lab. Each Pokémon saves its own training. Fire starters learn Ember, Grass starters learn Vine Whip, Water starters learn Water Gun and Pikachu learns Thunder Shock.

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

## Evolution

[Watch the evolution demo](media/evolution-40.mp4)

Your starter evolves at **level 5** and **level 10**. Each milestone gives you 1 HP, raises your max HP by 1 and adds 1 damage to automatic moves and specials. Combat pauses for the transformation, then you choose a boon. Tap Select after the reveal to go straight to the cards. Open Moves to see your current form. Starting a new run returns you to your original partner and keeps your Lab training.

All 24 starter lines have two evolutions. Pikachu becomes Raichu at level 5 and gets the same stat boost at level 10. If you selected an alternate Mega appearance, the appearance stays active and you still get both boosts.

### Type advantages

| Attack type | Strong against | Resisted by | Moves |
| --- | --- | --- | --- |
| Fire | Grass | Water | Ember, Heat Wave |
| Grass | Water | Fire | Vine Whip, Leaf Storm |
| Water | Fire | Grass | Water Gun, Bubble, Hydro Pump |

Each hit uses the move's type and the target's element. Strong hits deal 1.5× damage. Resisted hits deal 0.75×. Damage rounds to whole HP, with a minimum of 1. Other matchups are neutral. The Time 2 boon preview shows which type each of these moves beats.

## Wild starters

Regular spawns alternate between starter Pokémon and the arena's original enemies. The game cycles through all 24 starters, skipping your current partner. Pikachu remains a player choice. The first starter in Kanto through Galar comes from that region. Shady Forest favors Grass starters, Ash Volcano favors Fire starters and Shore Expedition favors Water starters.

New rivals arrive in their middle form from wave 3 and their final form from wave 5. They gain 1 base HP per stage. Pursuers keep their original form across panels. In standalone Judgment, the two stages start at 60 and 120 seconds. Legendary Rifts stay one-on-one fights.

On Pebble Time 2, wild starters can fire attacks of their own type. Watch for the targeting markers and dodge behind cover. They share the existing enemy shot timer.

## Difficulty

Standard starts with no modifiers. Each of up to three altar levels adds 15% enemy density, 10% enemy HP and 20% coins in eligible modes. Quick Play +3 uses the regular enemy HP adjustment described above. The 10 Hz clock rounds spawn intervals. Stand on a red altar for two seconds to raise the tier during a run. Daily fixes the setup. Some modes replace normal gold or spawn rules.

Long runs now increase enemy strength past the first eight minutes. The first six tiers begin at 0, 75, 150, 240, 340 and 450 seconds. Later waves keep growing in strength while the spawn rate stays bounded. XP costs rise more steeply after level 12. Collecting a large group of drops banks the extra XP and gives you at least six seconds of combat between ordinary upgrade cards. The footer shows a countdown if another level is already earned. Standalone rifts use boss-health milestones.

### Dodging

Bosses mark the ground before they strike. A two-note cue and a countdown give you 1.8 to 2 seconds to move. Leave every marked area. Move sideways out of vertical lanes and up or down out of horizontal lanes. The marks stay at the original target even when you move. The Quick Play final boss cycles through four shapes and shortens the time between warnings as its health drops.

Some wild enemies stop and charge a ranged attack for 1.2 seconds. Four small markers show where the shot is aimed. The red ring distinguishes an incoming projectile. It travels along the original aim and stops at trees, rocks and water. Move off that line or interrupt the shooter before launch. Only one enemy shot can be active. Enemies use their PokéTide types, including poison for Zubat, flying for the regional birds, grass for Smoliv and fire for Numel. Rift bosses use the selected element. A regular shot costs 1 HP, or 2 HP if your partner is weak to it. Boss shots cost 2 or 3 HP respectively. Resisting a shot extends protection after a hit from 1.2 to 1.8 seconds.

Automatic attacks now take 0.1 to 0.2 seconds longer between shots at rank 1. Rank and haste bonuses still shorten those intervals. Special attacks retain their separate 12-second recharge.

## Modes

- Quick Play has six 35-second waves with paired attackers and a seven-second surge near the end of each wave. Minibosses arrive at 35 and 105 seconds. The final fight starts at 3:30.
- Classic lasts 30 minutes before the finale. Kanto, Johto, Hoenn and Sinnoh feature Mewtwo, Lugia, Kyogre and Dialga with circle, column, tide and diagonal attacks. The other maps lead into Judgment.
- Endless is practice without Lab payouts. Clear the survivors of each 60-second wave. Every fifth wave adds a boss. HP scales by 5% of base per wave.
- Daily Challenge uses the UTC date to seed a partner, region, spawns and cards. Lab bonuses are disabled. This is a local rotation, independent of the website's server seed.
- Mega Mode keeps your chosen partner and grants two starting moves. On Ready, Up or Down toggles an optional alternate appearance for this run. This leaves your moves and power unchanged. Enemy strength rises from double to triple over 25 minutes.
- Gengar's Cave uses three waves per floor, darkness and six healing candles. Defeat Gengar on floor seven and continue through endless floors.
- Amber Ebb and Shore Expedition are local extraction variants in the Drowned Vale and on the coast. Collect gold crates. Reach the green pad near the lower center at minutes 3, 7, 11, 15 or 18. Stay for five seconds, or eight in the last window. Only successful evacuation banks your haul. The run closes at 20:30.
- Legendary Rift gives you two minutes to defeat a legendary. In the standalone fight, the boss awards level-up choices when its health reaches 70%, 50%, 30% and 15%. The XP bar tracks damage toward the next choice. Each choice requires at least four seconds of active play after the previous one. The fourth choice brings your first evolution. Charm and Circle Throw need smaller enemies, so they stay out of the standalone draft. During eligible runs a blue rift can take you to a temporary fight and then return you to your previous panel with your evolution and boons intact.
- Judgment starts in the ruins. Arceus is invincible. Survive its attacks and incoming legendaries. Standalone Judgment grants one XP per second. With no kills, the first two upgrades arrive after 7 and 16 seconds. From Standard through +3, Arceus takes 6, 7, 8 or 9 steps every two seconds. Summons arrive every 6.5, 5.8, 5.1 or 4.4 seconds while space is available. Contact with Arceus costs 20%, 25%, 30% or 35% of maximum HP, rounded up with a minimum of 3 HP. Ground strikes cost at least 33% in phase one and 40% in phase two. Protection after contact lasts 1.9, 1.6, 1.3 or 1.0 seconds. Judgment finales after a long run retain their faster chase and summon schedule.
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
gcc -Iqa -O2 qa/facing_test.c -o build/facing_test && build/facing_test
gcc -Iqa -O2 qa/visibility_test.c -o build/visibility_test && build/visibility_test
gcc -Iqa -O2 qa/legendary_test.c -o build/legendary_test && build/legendary_test
gcc -Iqa -O2 qa/rivals_test.c -o build/rivals_test && build/rivals_test
gcc -Iqa -O2 qa/evolution_test.c -o build/evolution_test && build/evolution_test
gcc -Iqa -O2 qa/release41_test.c -o build/release41_test && build/release41_test
gcc -Iqa -O2 qa/time2_balance_test.c -o build/time2_balance_test && build/time2_balance_test
gcc -DPBL_PLATFORM_EMERY -O2 qa/combat_test.c -o build/combat_test && build/combat_test
python3 qa/check_bundle.py "build/$(basename "$PWD").pbw"
python3 qa/check_sprites.py /path/to/poketide-main.zip
python3 qa/sound_check.py
python3 qa/balance.py balance-350
python3 qa/rotate_emulator.py
python3 qa/layout_emulator.py
```

Run `python3 qa/soak.py build/qa-hour 36030 100` from the project directory on Linux for a real-time hour in each mode. The 13 parallel host processes compile the actual C game with memory and undefined-behavior checks. They use a Pebble API test harness for graphics, timers, speaker and motor calls. The last argument is milliseconds per gameplay tick. Set it to 0 for an accelerated run.

To repeat the million-case suite with GCC on Linux, run `python3 qa/million.py build/qa42 5` and `python3 qa/million_report.py build/qa42`. This runs 100,000 seeded matches and 900,000 focused scenarios.

For a separate Time 2 test installation, run `python3 qa/time2_playtest.py build/playtest` with the SDK on your path. This test app has its own save data. The public installer uses the original game's ID.

`python3 qa/playtest.py` installs the release on the Emery emulator and uses the buttons to exercise all modes, saving screens under `build/`. For a controlled recording, run `python3 preview.py --specials`, build inside `build/preview`, then run `python3 qa/capture.py` and `python3 qa/recording.py` from the main project. This separate demo uses a different app ID, fixed enemy positions and a shortened Metal Burst charge. To record incoming fire, replace `--specials` with `--ranged` and pass `--ranged` to the capture and recording scripts too.

## Artwork

For 4.5, run `.\legend_art.ps1 -Archive D:\poketide-main.zip` in PowerShell to rebuild `resources/legend-fx.bin`. The compiler reads the frame catalogue from `js/data/vfx-sheets.js` and samples 38 frames from seven PokéTide sheets in `assets/vfx/`. Each 16 × 16 frame uses a four-bit palette. The sheets cover boss slam, boss firework, fire, water, grass, darkburst and zap. See the [PixelFX credits](resources/pixelfx-NOTICE.md) and [license](resources/pixelfx-LICENSE).

[SpriteCollab](https://github.com/PMDCollab/SpriteCollab) art from the supplied PokéTide archive is used under [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/). Noncommercial use only. Idle frames were cropped and converted to Pebble colors and monochrome. The encoded frames are included in src/c/art.h.

- Charmander, Bulbasaur and Rattata by CHUNSOFT and ShyStarryRain
- Squirtle by CHUNSOFT, ShyStarryRain and SilverDeoxys563
- Pikachu by CHUNSOFT and SilverDeoxys563
- Zubat by CHUNSOFT and Tacocoa
- Gengar by CHUNSOFT, Emboarger and Tacocoa

Pokémon © Nintendo / Creatures Inc. / GAME FREAK inc.

In 3.10, arena sprites follow their movement in eight directions and turn to aim during attacks. The game mirrors right-facing art for the three leftward directions. The 24 starter portraits come from the supplied six-column sheet. Pikachu and all field animations come from the PokéTide archive.

Version 4.0 uses PokéTide's Walk and Shoot sheets for all 49 evolved forms. The transformation samples the back and front layers of `assets/vfx/evo.png` and `evo-light.png` at 10 frames per second. The original 3.4-second timing and the 2.1-second form change are preserved. The watch uses a reduced palette, smaller sprites and mirrored left-facing frames. Run `world_art.py` with Pillow to regenerate all sprite banks and their matching `src/c/sprite_codes.h` table together. The sprite check compares the watch renderer's output with every imported frame before compression.

To rebuild the starter portraits in PowerShell, run `.\starters.ps1 -Sheet path\to\sheet.png` with the supplied 1200 × 943 sheet. This writes `resources/starters.dat`. After any changes to the portraits or level animation, run `python world_art.py /path/to/poketide-main.zip` to pack the final actor, encounter and level resources.
Arena terrain uses adapted tiles from PokéTide assets/regions/kanto.png. Trees, rocks and water block player and enemy movement. Grass and flowers are walkable.

The Time 2 build includes SpriteCollab walking, shooting and damage frames and the PokéTide level-up effect. The encoded art is included. Use motion.py with the supplied ZIP path to regenerate the action frames.
Version 2.1 slows automatic moves, lowers damage and reduces Haste scaling. On Time 2 tap Select in combat to see damage per hit and cooldown in seconds.
Version 2.2 adds directional cast poses, distinct move animation and impact art. PokéTide fire, water, grass, zap and dust effects are adapted from pixelfx (Patch and Hugo Duprez). See resources for the supplied license and provenance. Rock Slide uses the supplied rollout boulder frames. Run preview.py from this directory to create a separate emulator fixture in build/preview.
