# Legendary bosses on Pebble Time 2

The countdown names the attack. Move your partner’s centre outside **all** the marked areas before zero. A moving row of sparks runs down each dangerous lane. The border turns red for the last half-second. When two marks overlap, the attack still deals damage only once.

A **+** means phase two. It starts on the next cast at half health or below. In Judgment, the switch happens after 45 seconds of active play. Scenery can remove an outer strike to keep a route open. The timer and impact stay locked to the same spot when you switch panels.

| Boss | Attack | How to dodge |
|---|---|---|
| Mewtwo | Psystrike | Psychic bursts switch diagonals. Step straight away from the centre and watch for a second pair. |
| Lugia | Aeroblast | Three columns squeeze together. Slip sideways into the nearest gap. |
| Kyogre | High Tide | A second wave swaps shores. Move vertically into the gap before the third wave arrives in phase two. |
| Dialga | Time Rift | Three time lanes switch slope. Cross a border instead of running along it. |
| Reshiram | Blue Flare | A fire column splits two embers. Cut sideways, then stop short of the ember. |
| Xerneas | Geomancy | Crystals branch from the centre. Move between the tips, especially once the fourth branch grows. |
| Solgaleo | Sunsteel | A solar disc fires a ray that swaps axes. Clear the disc and watch for a diagonal ray at half health. |
| Zacian | Blade Rush | Two blades cross. Move straight along one axis and clear the diamond at the intersection. |
| Koraidon | Collision | A charge ends in an offset crater. Move across the charge on the side away from the crater. |
| Celebi | Time Bloom | Buds trace a clock face. Leave through the open side before another bud appears. |
| Regirock | Rock Tomb | Boulders flank a central diamond. Aim for the gap before the next pair lands. |
| Groudon | Fault Line | A diagonal fissure cuts between lava vents. Cross it far enough to clear the line without entering a vent. |
| Regigigas | Crush Grip | Two fists close on the centre. Move above or below the row of impacts. |
| Moltres | Fire Wing | Flames form a V that flips each cast. Move through the open side, away from the wings. |
| Suicune | Aurora | A ribbon spans the arena with a crest on either side. Cross the ribbon near the centre. |
| Shaymin | Seed Flare | Pods close in vertically. Step toward the open flank before extra seeds bloom. |
| Zapdos | Volt Fork | A bolt splits into a column and a diagonal. Move sideways away from the fork. |
| Articuno | Ice Shard | A line of ice crystals switches slope. Cross the chain between two points. |
| Terrakion | Rock Slide | A wall of stones gains a side barrier. Move away from the extra mark. |
| Nihilego | Venom Pool | Pools alternate between tilted formations. Look for clear ground beside the central pool. |
| Landorus | Sand Spire | Two sand pillars flank a ground burst. Move vertically to stay between the pillars. |
| Tornadus | Cyclone | Four gusts spiral around the eye. Move diagonally between them. |
| Mew | Mirage | Two copies swap between horizontal and vertical. Dodge across the row and watch for a late diagonal. |
| Genesect | Tech Blast | The cannon alternates axes. Dodge the first beam and stop before the parallel afterbeam. |
| Diancie | Diamond | A laser runs between paired gems. Step across the beam into the gap. |
| Giratina | Shadow Rip | Two parallel tears flank a burst. Leave the centre while staying between the tears. |
| Rayquaza | Ascent | A diagonal dash bulges into two spirals. Cross the thin segment near the middle. |
| Darkrai | Dark Void | A dark core grows between two horizontal bands. Escape sideways through the gap. |
| Registeel | Iron Grid | Two crossbars close on a vertical beam. Step to either side while staying between the bars. |
| Tapu Koko | Volt Cage | A live wire switches axes between four electrodes. Cross the wire near its midpoint. |
| Arceus | Judgment | Pillars, crossing beams and a nova repeat. Dodge the cross diagonally. The pattern intensifies after 45 seconds. |

The first four attacks adapt the regional mechanics in PokéTide’s `js/data/boss-final.js`. Arceus draws on `js/systems/judgment.js`. The remaining attack combinations and watch timing were designed for this port. See [the source](src/c/legend.h) for the cast layouts and [the test](qa/legendary_test.c) for dodge checks.
