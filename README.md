# Sonic 3AM

A classic 2D Sonic fan game set in your bedroom at 3 in the morning, written in C++17 with [raylib](https://github.com/raysan5/raylib).

Run over the bed, through toy track loops and past the alarm clocks to reach the light switch.

## Controls

| Action | Keyboard | Gamepad | Android |
| --- | --- | --- | --- |
| Move | Arrows / A D | D-pad / left stick | Left and right buttons |
| Crouch / roll | Down / S | Down | Down button |
| Jump | Space / Z / W | A | Jump button |
| Spin dash | Down + jump, release down | Down + A | Down + jump |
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

The game ships with original placeholder art and generated sounds. Files placed in `assets` replace them at startup on both platforms.

| File | Contents |
| --- | --- |
| `assets/sprites/player.png` + `player.txt` | `idle`, `walk`, `run`, `roll`, `crouch`, `charge`, `skid`, `hurt` |
| `assets/sprites/ring.png` + `ring.txt` | `spin` |
| `assets/sprites/enemy.png` + `enemy.txt` | `walk` |
| `assets/sounds/*.wav` | `jump`, `ring`, `roll`, `charge`, `release`, `hit`, `hurt`, `switch` |
| `assets/music/bedroom.ogg` | Looping level music |

Each line of a sprite `.txt` describes one animation as `name x y width height frames ticks`. Frames are laid out left to right, sprites face right, and the PNG background must be transparent. The player is centered 20 pixels above the ground.

```
idle 0 0 40 40 1 1
walk 0 40 40 40 6 6
```

## Disclaimer

Unofficial, non-commercial fan project. Not affiliated with or endorsed by SEGA. Sonic the Hedgehog is a trademark of SEGA.
