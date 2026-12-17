# Sonic 3AM

A classic 2D Sonic fan game set in your bedroom at 3 in the morning, written in C++17 with [raylib](https://github.com/raysan5/raylib).

Sonic is woken up by a runaway alarm clock. Cross the bedroom, the hallway and the kitchen, dodging clocks, moths, bunny slippers and toasters, beat the giant clock and turn on every light in the house. Lamps along the way are checkpoints.

## Controls

| Action | Keyboard | Gamepad | Android |
| --- | --- | --- | --- |
| Move | Arrows / A D | D-pad / left stick | Analog stick on the left side |
| Crouch / roll | Down / S | Down | Stick down |
| Jump | Space / Z / W | A | Jump button |
| Spin dash | Down + jump, release down | Down + A | Stick down + jump |
| Pause | Esc / P | Start | Pause button / back |

## Building

Windows:

```
cmake -S . -B build
cmake --build build --config Release
```

Android, with the Android SDK, NDK 27.2.12479018 and CMake 3.22.1 installed:

```
cd android
./gradlew assembleRelease
```

Physics tests:

```
cmake -S . -B build -DSONIC3AM_TESTS=ON
cmake --build build --config Release
ctest --test-dir build -C Release
```

Every push to `main` publishes an APK and a Windows zip as a pre-release.

## Custom assets

Enemies and sounds use original placeholders until matching files are placed in `assets`.

| File | Contents |
| --- | --- |
| `assets/sprites/player.png` + `player.txt` | `idle`, `walk`, `run`, `roll`, `crouch`, `charge`, `skid`, `hurt`, `death`, `life`, `spring`, `sleep`, `scream`, `point` |
| `assets/sprites/ring.png` + `ring.txt` | `spin` |
| `assets/sprites/enemy.png` + `enemy.txt` | `clock`, `moth`, `slipper`, `toaster`, `toast`, `gear`, `shockwave` |
| `assets/sounds/*.wav` | `jump`, `ring`, `roll`, `charge`, `release`, `hit`, `hurt`, `switch`, `alarm`, `toast`, `spring`, `checkpoint`, `boom`, `enemy` |
| `assets/music/bedroom.ogg` | Looping level music |

`player.xml` is a Sparrow atlas with every frame of the sheet. `player.json` sets the background colors, the frame center and the animations, each with its `ticks` per frame and frame names from the atlas. `ring` uses the same layout and `enemy` accepts the same pair of files or a single `.txt`.

A sprite `.txt` describes its sheet with one entry per line. Sprites face right.

| Entry | Meaning |
| --- | --- |
| `background auto` | Makes the color of the top left pixel transparent |
| `background RRGGBB` | Makes that color transparent, can be repeated |
| `strip name x y width height ticks` | Finds every frame inside the area, split by empty columns |
| `frame name x y width height` | Adds one frame standing on the ground |
| `frame name x y width height originX originY` | Adds one frame with a custom center |
| `grid width height originX originY` | Sets the cell size and center used by `cells` |
| `cells name ticks row:column ...` | Adds grid cells as frames, `row:column*count` repeats one |
| `ticks name value` | Sets how long each frame lasts, at 60 ticks per second |
| `name x y width height frames ticks` | Adds a row of equally sized frames, centered |

`walk`, `run` and `roll` speed up with the player. `background` entries must come before `strip` entries. Example:

```
background auto
strip idle 0 0 40 48 6
strip walk 0 48 300 48 6
strip roll 0 96 200 40 3
```

## Credits

The player sheet in `assets/sprites/player.png` is [Sonic (Sonic 1-Style, Expanded)](https://www.spriters-resource.com/custom_edited/sonicthehedgehogcustoms/asset/265141/), submitted by CopperTheFox to The Spriters Resource.

## Disclaimer

Unofficial, non-commercial fan project. Not affiliated with or endorsed by SEGA. Sonic the Hedgehog is a trademark of SEGA.
