# Hurrican-EX

Hurrican-EX is a fork of the freeware platform shooter Hurrican by Poke53280. This version uses SDL3 for windows, input and controllers, SDL3_image for textures and SDL3_mixer for sound. It supports widescreen play, local co-op, CRT simulation and the additional user levels from [Turrican Forever](http://turricanforever.de).

Original code by Eiswuxe (Poke53280) [[Winterworks](https://www.winterworks.de/project/hurrican/)]  
Further work by [Pickle136](https://sourceforge.net/projects/hurrican/), Stefan Schmidt ([thrimbor](https://github.com/thrimbor/Hurrican)) and Leandro Nini ([drfiemost](https://github.com/drfiemost/Hurrican))  
CRT simulation partially based on [CRT effect - Shadertoy, Unity](https://luka712.github.io/2018/07/21/CRT-effect-Shadertoy-Unity/) article from luka712's blog

See [LICENSING.md](LICENSING.md) for the source release statement, the historical installer terms and third-party notices.

### Controllers

Mapped gamepads use Start for pause. Right trigger and left trigger can be assigned separately. On a mapped controller without Start, hold both shoulder buttons for 0.6 seconds and release to pause. If the pad has no shoulder pair, use its bottom and right face buttons. On an unmapped joystick, use buttons 5 and 6 together, or 1 and 2 on devices with fewer than six buttons. The controls screen shows the active combination. Esc remains available on the keyboard.

![screenshot](https://github.com/HurricanGame/Hurrican/wiki/images/level1.png)

## Building the game

Run the commands from the repository root. Use a fresh build directory for the first SDL3 build. The game runs with the existing `data` and `lang` folders. The separate editor is unchanged.

### Ubuntu 24.04 and newer

This build downloads the three pinned SDL source archives on first configure, verifies their SHA-256 hashes and links them statically. The versions are SDL 3.4.22, SDL_image 3.4.10 and SDL_mixer 3.2.6.

```sh
sudo apt-get update
sudo apt-get install -y build-essential cmake ninja-build pkg-config libglm-dev \
  libepoxy-dev libopenmpt-dev libasound2-dev libpulse-dev libpipewire-0.3-dev \
  libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev \
  libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev libdecor-0-dev \
  libdrm-dev libgbm-dev libgl-dev libegl-dev libgles-dev libudev-dev
cmake -S Hurrican -B Hurrican/build-sdl3 -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DHURRICAN_FETCH_SDL3=ON -DHURRICAN_BUILD_TESTS=ON
cmake --build Hurrican/build-sdl3 --parallel 4
ctest --test-dir Hurrican/build-sdl3 --output-on-failure
./Hurrican/build-sdl3/hurrican
```

### macOS

Install the build tools with `brew install cmake ninja glm libepoxy libopenmpt pkgconf`, then use the same CMake configure, build and test commands as on Linux. On macOS the SDL3 dependency build uses the native Apple toolchain. Launch the executable from the repository root with `./Hurrican/build-sdl3/hurrican --pathdata "$PWD/Hurrican"`.

### Installed SDL3 packages

The default configuration uses installed CMake packages for SDL3 (3.4 or later), SDL3_image and SDL3_mixer (3.2 or later). You also need a C++17 compiler, CMake 3.16+, GLM, libepoxy, pkg-config and libopenmpt. Supply `-DCMAKE_PREFIX_PATH=/path/to/sdk` if the SDL packages are installed outside the standard search paths.

```sh
cmake -S Hurrican -B Hurrican/build-local -DCMAKE_BUILD_TYPE=Release
cmake --build Hurrican/build-local --config Release --parallel 4
```

For Windows, use a 64-bit MinGW toolchain with matching 64-bit development packages and Ninja. Run the commands in its shell. The Windows executable is `Hurrican-EX.exe`. When packaging a shared build, include `SDL3.dll`, `SDL3_image.dll`, `SDL3_mixer.dll` and the runtime DLLs for the compiler, libepoxy, libopenmpt and its codecs. Place `data`, `lang` and `Hurrican.ico` beside the executable. Keep SDL3 binaries and libraries together in a fresh directory.

### Build options

| CMake option | Effect |
| --- | --- |
| `HURRICAN_FETCH_SDL3=ON` | Build pinned SDL dependencies from source. The default uses installed packages. |
| `HURRICAN_BUILD_TESTS=ON` | Test loading, Metal Head, virtual gamepads, texture decoding, effect pitch and tracker playback. The audio test uses a dummy device. |
| `OPENMPT=ON` | Decode the soundtrack using libopenmpt, enabled by default. Set it to `OFF` only with an SDL3_mixer build that supports Impulse Tracker modules through libxmp. |
| `RENDERER=GL2` | Default OpenGL renderer. Other choices are `GL1`, `GL3`, `GLES1`, `GLES2` and `GLES3`. |
| `FBO=ON` | Enable framebuffer scaling with supported renderers. |
| `FAST_RANDOM=OFF` | Use the standard random generator. |
| `FAST_TRIG=ON` | Enable fast trigonometry approximations. |
| `USE_PRECOMPILED_HEADERS=OFF` | Disable precompiled headers. |
| `DISABLE_EXCEPTIONS=ON` | Disable exception handling. |
| `DISABLE_MEMPOOLING=ON` | Disable the pooled memory manager for debugging. |
| `CMAKE_BUILD_TYPE=Asan` or `Ubsan` | Enable address or undefined behavior checks. |

### Running

Run `hurrican --help` to list command-line options. Use `--windowmode` for a window and `--pathdata` to point to a directory containing `data` and `lang`. On Linux, settings and saves continue to use the existing XDG directories.
