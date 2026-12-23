# Time 2 stress suite for PokePebble Survivor 4.1.0

This suite uses isolated test watches under the Linux Pebble SDK. The installed release can stay open in another emulator. Test variants change only staged copies. The QA UUID and release UUID are different. These tests do not connect to a phone or a physical watch.

## Reproducible setup

Run from the 4.1 project root on Linux with Python 3, GCC with ASan and UBSan, the Pebble CLI in ~/.local/bin, and the Emery SDK 4.44 in ~/.local/share/pebble-sdk/SDKs. Use a fresh directory for each repetition. The commands below assume these directories are unused. The scripts create the bench directories once and intentionally reject accidentally reusing a build.

```bash
set -e
export PATH="$HOME/.local/bin:$PATH" PYTHONUNBUFFERED=1 PYTHONDONTWRITEBYTECODE=1
root="$HOME/.local/share/pps-bench-410-$(date +%Y%m%d-%H%M%S)"
private_emery() {
  base="$root$1"
  export XDG_DATA_HOME="$base/data" TMPDIR="$base/temp"
  export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy
  mkdir -p -m 700 "$TMPDIR" "$XDG_DATA_HOME/pebble-sdk/oauth_firebase"
  if [ ! -e "$XDG_DATA_HOME/pebble-sdk/SDKs" ]; then
    ln -s "$HOME/.local/share/pebble-sdk/SDKs" "$XDG_DATA_HOME/pebble-sdk/SDKs"
  fi
}
```

The functions above only change the environment of the shell that runs them. Sequential tests work, and separate shells can run each group concurrently. Set root to the same newly generated path in each shell. Do not launch concurrent SDK commands against the same virtual watch.

### Release and buttons

```bash
private_emery -release
python3 qa/emery_release.py results 0 tilt 1 2 3 4 5 6 7 8 9 10 11 12 idle battery10 cycles12 battery5 0 battery100
```

This exercise validates the installer hash, samples changing frames, checks the wear setting, injects short and long button presses, compares pause screens, sends custom accelerometer readings and tests the orientation lock. The repeat-pause check in Judgment must acknowledge the level 2 choice first. The initial QA attempt encountered that choice and its screenshots are included. The timed idle segment deliberately leaves an upgrade screen open.

### Full arena

```bash
private_emery ""
python3 qa/emery_stress.py "$base/soak"
python3 qa/emery_log.py "$base/soak"
```

In another shell after the first STAT line and after the release helper setup, use the same environment and run `python3 qa/emery_screen.py` to sample brightness. In a separate shell run `python3 qa/soak.py "$root/ordinary" 18000 100` from the project root for the parallel host tests.

The watch build keeps the 100 ms timer, normal rendering, real SDK resources, AI, combat, feedback APIs and rotation paths. The fixture injects motion, tops up HP, holds back upgrades, fills all 24 opponents including a boss, 12 outgoing projectiles, one incoming projectile and all 32 drops, and grants every special. A new special fires every 50 ticks. These deliberately extreme conditions make this unsuitable for tuning win rates. The test stops at a 100-tick checkpoint after about 30 minutes of emulator time. The summary independently checks the host monotonic elapsed time from the BEGIN line. Watch elapsed time can drift in QEMU.

### Rendering and heap comparisons

```bash
compare_builds() {
  for tag in "$@"; do
    python3 qa/emery_stress.py "$base/$tag" "$tag"
    if [[ "$tag" == density* ]]; then
      pebble emu-battery --emulator emery --percent 10
      sleep 4
    fi
    python3 qa/emery_log.py "$base/$tag"
  done
}
private_emery -diag
compare_builds control blit cache both pressure
private_emery -size
compare_builds cache32 cache96
private_emery -density
compare_builds density density_blit
python3 qa/emery_results.py "$root" "$root/summary"
```

The comparison builds replay 1,200 ticks in each configuration with the same seed and 400 ticks per orientation. They hash the entire 200 by 228 display after each draw and report a cumulative checksum at tick 1 and every 100 ticks. The control uses the normal 12-slot cache. The cache variants test 32, 64 or 96 slots for compressed sprite frames. The blit variant writes actors directly to the framebuffer. Both uses direct drawing and 64 slots. Pressure reserves most of the app heap and checks the reserved bytes before freeing it.

Each density run uses 2,100 ticks across three orientations. In every 100-tick block it draws a different count of opponents while keeping the full AI and projectile load and repeating the same two specials. The displayed counts are 0, 4, 8, 12, 16, 20 and 24. BatteryChargeState verifies the simulated 10% reading. The 0 group still includes the partner, world, HUD and visual effects.

## Interpretation

Rates use elapsed host time including instrumentation. Draw and game durations use the subsecond watch clock with wrap handling for individual calls shorter than one second. Hashing is outside the measured draw call. The simulation reports completed game updates, and does not measure LCD refresh timing. Heap samples include the test harness. The release's static build budget is separate. An enabled light request and changing, bright screenshots cannot prove physical backlight behavior. Audio and vibration counters count software requests. Emulated charge settings cannot measure power draw. PC resource contention, SDK differences and physical storage latency can all affect performance.

Reference materials include [Pebble emulator architecture](https://developer.repebble.com/pebbleos/docs/development/emulation/emulator/) and [Pebble heap counters](https://developer.repebble.com/docs/c/Foundation/Memory_Management/).
