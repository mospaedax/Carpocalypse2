# Carpocalypse 2

<p align="center">
  <img src="packaging/icon_source.png" width="256" />
</p>

Decompilation and native port of 1998's Carmageddon 2.

> **About this fork — "VibeCoded"**
>
> This is an unofficial fork of [Link4Electronics/Carpocalypse2](https://github.com/Link4Electronics/Carpocalypse2).
> Unlike the original project, whose author does **not** use AI, the changes in this fork
> were made with an AI coding assistant (Claude Code): it is a *VibeCoded* fork.
> All credit for the decompilation work goes to the original author; please report issues
> with this fork here, not upstream.
>
> **Updates: this fork is updated every weekend.**
>
> Fork focus: Android (AYN Thor, armeabi-v7a) and Windows 32-bit x87 builds, gameplay fixes
> (pickups/smashables, crush damage, physics stability, crashes). Some functions were ported
> from the retail disassembly and are still being verified; test logs are only active when
> the `autokeys.txt` test harness is used.

### Fork roadmap — what is still left to do

**Physics & collisions**
- Car-vs-car and car-vs-wall pile-ups can still "explode" (a car pinned between an opponent
  and a wall gets huge impulses and is thrown too far, with excessive damage). The isolated
  solver pieces match the original; the remaining suspect is the multi-body contact loop
  (`SetUpQuickHingeData` / `DoCollisions`).
- Car shaking when stopped: cause found (stale `rotate_omega` used by the between-frame
  interpolation, because the simplified `MoveJointedObject` never called `RotateObject`). Fix in
  place but **not yet validated**: the game froze right after it, in collision detection
  (`FUN_004c5220` <- `FUN_004c3b60` <- `SetUpQuickHingeData`). Next step: A/B to see if the
  `RotateObject` call causes the freeze.
- Car launched too high/far when hitting angular scenery: friction pass rewritten from the
  original (2026-12-13), to be play-tested.
- After damage + repair the rear of the car can sit too high and handle badly.
- Jointed body parts (doors, bonnet, flaps) can glitch, especially on Android. A retail-faithful
  `MoveJointedObject` exists behind `C2_MJO_RETAIL` but still causes an intermittent hang.
- 64-bit builds still use simplified collision code (32-bit builds use the original algorithms).

**AI (opponents, cops, pedestrians)**
- Opponents now follow the race path (see log below) but still run wide in some corners. The
  corner logic matches the original; the suspect is now the car's physical response to steering.
- Opponent behaviours ported from assembly (pursue, get near player, rematerialise) still need
  to be verified against the original game.
- Opponents occasionally get launched by wall/explosive contacts.
- Cop behaviour and pedestrian AI need a full play-test pass.

**Game features & presentation**
- Car image in the race menu should blink (throb) like the original; it stays dim.
- Race-start camera dive (top-down grid view into the car) to check against the original.
- Skid marks are ported but not visually verified.
- Spatial (3D) sound service is still empty.
- Newly ported, not yet play-tested: career progression after a race (`DoPostRace`),
  environmental sounds, drones (planes/vehicles on paths), action replay controls and
  frozen camera.
- Remaining stubs: `FlyCar` (cheat), some joystick functions, options confirmation
  dialog, debug menus, network play.
- Debug aids to remove before any release: always-on hang watchdog (`hang.txt`) and the
  at-rest physics log (`rest.txt`).

**Android (AYN Thor)**
- Plan: the next Thor APK will be released once the game is 100% faithful to the original
  (fidelity work is tested on PC in the meantime).
- That release will use the Thor's second screen: a lighter in-game HUD on the main screen,
  with more detailed information (map, damage, race info...) on the second screen.
- Image is stretched on the Thor screen; controls/feel still being tuned.

### Fork log

**2026-12-13**
- Fixed the game freezing at the first collision: the camera-vs-car collision loop never
  ended (it must only loop while the camera is inside the car, as in the original).
- Found the cause of the car shaking at rest (stale rotation speed used to interpolate the
  display between physics steps); fix in place, untested (see roadmap).
- Rewrote the per-contact friction pass (`RotateObjectFirstOrder`) from the original code;
  fixed a joint-data bug in `FUN_004b77b0` that corrupted neighbouring joints.
- Ported the quit confirmation (Ctrl+Q), two race-menu fixes, and a missing reset in car repair.
- Added a hang watchdog and an at-rest physics log for debugging (temporary).

**2026-12-06**
- Fixed a memory leak in the SDL3 GPU renderer (~1.3 MB/s, the game ran out of memory and
  froze after a few minutes).
- Opponent AI: fixed the route being recalculated every frame, the wrong nearest path section
  at the start, and the steering maths in `ProcessFollowPath`. Opponents now drive along the
  track instead of heading into walls.
- Ported the remaining single-player functions listed above (untested).
- Note: in-race repair is **Backspace**; Delete/End/PgDn buy APO upgrades (50000 credits).

**Method**
- Each fix is compared with the original game (gameplay recordings, retail disassembly and
  A/B runs against the original executable) before being kept.

## Status

Screenshot progress

<img src="https://raw.githubusercontent.com/Link4Electronics/Carpocalypse2/refs/heads/main/reccmp-report/screenshot.png" width="640" />

<img width="50%" src="reccmp-report/progress.svg">

## Running

Both platforms below need the original game data; this repository ships none
(see Legal).

### Linux (AppImage)

Copy the data from a legally obtained Carmageddon II install in:

   ```
   ~/.local/share/carpocalypse2/DATA/     game data (required)
   ~/.local/share/carpocalypse2/MUSIC/    CD audio as Track02.ogg ... Track08.ogg (optional)
   ```

### Android (APK)

Push the original game data onto the device:

   ```
   adb push /path/to/C2/DATA \
     /sdcard/Android/data/com.carpocalypse2.game/files/DATA
   ```

   The app requests no storage permission and can only read its own
   app-specific directory, which is the path above. The data must be pushed
   after the app has been launched at least once (that creates the
   directory). Note that some Android 11+ devices refuse `adb` access to
   `Android/data` entirely; an in-app importer for those devices is planned,
   and is the only blocker for a permissionless data setup.
Start the app. Touch input is passed to the game as the pointer, so menus
   and the original controls are usable without a mouse; the app runs in
   sensor-landscape.

Debug-signed builds can only be replaced with `adb install -r` while the
signature still matches — reinstalling over a future release-signed build
requires uninstalling first.

## Build requirements

- SDL3
- [glslang](https://github.com/KhronosGroup/glslang): compiles BRender's GLSL
  shaders to SPIR-V for the default SDL3 GPU renderer (`glslang` or
  `glslangValidator` must be on `PATH` when CMake configures)
- 32-bit x86 compiler:
  - MSVC 11.0 (Visual Studio 97 SP3) compiler for matching build, or
  - a modern MinGW or MSVC toolchain
- DirectX SDK: we need `dinput` and `dxguid`.
  - MinGW provides these libraries out-of-the box
  - MSVC does not ship with a *DirectX SDK*: this [time-period correct version on archive.org](https://archive.org/details/MicrosoftDirectX7SDK) works perfect.
- [libtiff](http://www.libtiff.org/): this library is used to convert tiff images to BRender pixelmaps

### Linux

`sudo pacman -S cmake glslang sdl3`
```sh
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make
```

On macOS install glslang with `brew install glslang`; on Windows put
`glslang.exe`/`glslangValidator.exe` from a
[glslang release](https://github.com/KhronosGroup/glslang/releases) on `PATH`
before configuring CMake.

## Goals

- Exact same behavior as the original
- Matching binary

## Credits

- [bojan1986819](https://github.com/bojan1986819) vita port and more functions matches
- [foone](https://github.com/foone) for BRender source code
- [madebr](https://github.com/madebr) for initial decompilation effort

## Contributing

Yes this was used AI (free, non-paid agent models), so vibecoded PRs are welcome too, with a small rule:
- Like said above game must behave as original, any quality of life, fixes or modification should come optionally, maybe an ON/OFF toggle or like an optional mod, reason is some people would like to still play the vanilla game

Todo:

- Touch overlay for android
- ImGUI menu like [dethrace](https://github.com/Link4Electronics/dethrace)
- 3DFX path for hardware rendering (sdl3gpu and opengl)
- Relax opengl requirement to opengl/es2.0 for low-end android devices
- Dreamcast port
- PSvita port
- PSP/PS2 port (expect struggle perf)
- 3DS port
- Big-endian support (devkitPPC/retro macs/linux)
- FreeBSD
- Haiku port (maybe)

## Legal

Carpocalypse2 is a fan-made reverse-engineering research project,
licensed under the [GNU GPL v3](LICENSE). It contains no original game
code or assets — a legally obtained copy of *Carmageddon II:
Carpocalypse Now* is required to use it.

This project is not associated with, or endorsed by, SCi, Stainless
Software or THQ Nordic. All trademarks and copyrights related to
Carmageddon are the property of their respective owners.
