Hurrican-EX

Hurrican-EX is a fork of the freeware platform shooter Hurrican by Poke53280. This version uses SDL3 for windows, input and controllers, SDL3_image for textures and SDL3_mixer for sound. It supports widescreen play, local co-op, CRT simulation and the additional user levels from Turrican Forever (http://turricanforever.de).

Original code by Eiswuxe (Poke53280) [Winterworks (https://www.winterworks.de/project/hurrican/)]  
Further work by Pickle136 (https://sourceforge.net/projects/hurrican/), Stefan Schmidt (thrimbor (https://github.com/thrimbor/Hurrican)) and Leandro Nini (drfiemost (https://github.com/drfiemost/Hurrican))  
CRT simulation partially based on CRT effect - Shadertoy, Unity (https://luka712.github.io/2018/07/21/CRT-effect-Shadertoy-Unity/) article from luka712's blog

See LICENSING.md (LICENSING.md) for the source release statement, the historical installer terms and third-party notices.

Controllers

Mapped gamepads use Start for pause. Right trigger and left trigger can be assigned separately. On a mapped controller without Start, hold both shoulder buttons for 0.6 seconds and release to pause. If the pad has no shoulder pair, use its bottom and right face buttons. On an unmapped joystick, use buttons 5 and 6 together, or 1 and 2 on devices with fewer than six buttons. The controls screen shows the active combination. Esc remains available on the keyboard.



Building the game

Run the commands from the repository root. Use a fresh build directory for the first SDL3 build. The game runs with the existing data and lang folders. The separate editor is unchanged.

Requirements and target platforms

Modern Linux distributions, Windows 10/11 (x86-64), and macOS (Intel and Apple Silicon) are target platforms. Linux ARM64 is also a potential target; architecture and distribution compatibility depend on the available libraries and drivers. Not every configuration has been tested.

Use a C++17 compiler, CMake (3.16 or newer, subject to SDL dependency requirements), Ninja, Git, pkg-config, GLM, libepoxy and libopenmpt.

CMake checks whether the installed SDL3, SDL3_image and SDL3_mixer packages compile and link together for the target architecture. If a package is missing or incompatible, CMake downloads all three source archives, verifies the SHA-256 hashes and builds static SDL libraries. The first download requires internet access. See Hurrican/3rdparty/SDL3.cmake for pinned versions and hashes.

Linux compatibility and automated verification

Hurrican-EX targets modern Linux distributions with the required compiler and development libraries. Package names and availability vary by release; compatibility with every Linux distribution is not guaranteed.

The Linux distribution CI workflow builds and runs CTest in Ubuntu 24.04, Fedora, Arch Linux and openSUSE Tumbleweed containers on x86-64. Fedora, Arch and openSUSE use rolling/latest container tags. A distribution is CI-verified only when its job passes for the relevant commit. These checks do not guarantee compatibility with every release, GPU, desktop environment or architecture.

See https://github.com/Ang3110/Hurrican-EX/actions for current build status.

Linux

Install dependencies for your distribution. Package names and availability vary by release.

Debian, Ubuntu, Linux Mint, Pop!_OS and derivatives

sudo apt update
sudo apt install -y git build-essential cmake ninja-build pkg-config libglm-dev \
  libepoxy-dev libopenmpt-dev libasound2-dev libpulse-dev libpipewire-0.3-dev \
  libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev \
  libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev wayland-protocols \
  libdecor-0-dev libdrm-dev libgbm-dev libgl-dev libegl-dev libgles-dev libudev-dev

Fedora and derivatives

sudo dnf install -y git gcc gcc-c++ make cmake ninja-build pkgconf-pkg-config \
  glm-devel libepoxy-devel libopenmpt-devel alsa-lib-devel pulseaudio-libs-devel \
  pipewire-devel libX11-devel libXext-devel libXrandr-devel libXcursor-devel \
  libXfixes-devel libXi-devel libXScrnSaver-devel libXtst-devel libxkbcommon-devel \
  wayland-devel wayland-protocols-devel libdecor-devel libdrm-devel \
  mesa-libgbm-devel libglvnd-devel systemd-devel

Arch Linux, Manjaro, EndeavourOS and CachyOS

sudo pacman -S --needed git base-devel cmake ninja pkgconf glm libepoxy \
  libopenmpt alsa-lib libpulse pipewire libx11 libxext libxrandr libxcursor \
  libxfixes libxi libxss libxtst libxkbcommon wayland wayland-protocols \
  libdecor libdrm mesa libglvnd systemd

openSUSE

sudo zypper install git gcc-c++ make cmake ninja pkg-config glm-devel \
  libepoxy-devel libopenmpt-devel alsa-devel libpulse-devel pipewire-devel \
  libX11-devel libXext-devel libXrandr-devel libXcursor-devel libXfixes-devel \
  libXi-devel libXss-devel libXtst-devel libxkbcommon-devel wayland-devel \
  wayland-protocols-devel libdecor-devel libdrm-devel libgbm-devel \
  Mesa-libGL-devel Mesa-libEGL-devel libudev-devel

Other distributions and SteamOS

On other distributions (including Alpine, Gentoo, NixOS and enterprise Linux), install equivalent development packages for the requirements above and the desired X11/Wayland, OpenGL/EGL and audio backends. Older releases may need a newer toolchain or additional repositories. On immutable systems such as SteamOS and Bazzite, use a development container with a supported distribution rather than modifying the host. A container build is not automatically portable to the host; use a compatible runtime or separately packaged AppImage.

macOS

Install Xcode Command Line Tools and Homebrew (https://brew.sh/), using a native Homebrew installation for your CPU architecture.

xcode-select --install
brew install git cmake ninja glm libepoxy libopenmpt pkgconf

Use the common build commands below. If CMake cannot find Homebrew libraries, add -DCMAKE_PREFIX_PATH="$(brew --prefix)" to the configure command. The result is a native executable, not a universal binary or a signed .app bundle.

Windows

Install MSYS2 (https://www.msys2.org/) and open its UCRT64 terminal. Update packages, restarting the terminal and repeating the update if prompted.

pacman -Syu
pacman -S --needed git mingw-w64-ucrt-x86_64-toolchain \
  mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-pkgconf mingw-w64-ucrt-x86_64-glm \
  mingw-w64-ucrt-x86_64-libepoxy mingw-w64-ucrt-x86_64-libopenmpt

Run the common commands in the UCRT64 shell, not the regular MSYS shell. Keep all libraries and compiler packages in the same toolchain environment.

Common build procedure

git clone --recursive https://github.com/Ang3110/Hurrican-EX.git
cd Hurrican-EX
cmake -S Hurrican -B Hurrican/build-sdl3 -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DHURRICAN_FETCH_SDL3=AUTO -DHURRICAN_BUILD_TESTS=ON
cmake --build Hurrican/build-sdl3 --parallel 4
ctest --test-dir Hurrican/build-sdl3 --output-on-failure

For an existing checkout, skip cloning and run git submodule update --init --recursive. Adjust the parallel job count to suit available memory. Use a fresh build directory when switching toolchains or SDL versions.

Existing builds keep their saved SDL setting. To enable automatic selection, rerun the configure command above with -DHURRICAN_FETCH_SDL3=AUTO. To reuse SDL object files across builds with Ninja, install ccache and add -DCMAKE_C_COMPILER_LAUNCHER=ccache.

Linux and macOS:

./Hurrican/build-sdl3/hurrican --pathdata "$PWD/Hurrican"

Windows (UCRT64 shell):

./Hurrican/build-sdl3/Hurrican-EX.exe --pathdata "$PWD/Hurrican"

Packaging and installation

On Linux and macOS, a native installation can be configured by adding -DCMAKE_INSTALL_PREFIX="$HOME/.local" before building, then running cmake --install Hurrican/build-sdl3. The executable is installed under bin and game assets under share/hurrican. For a relocatable folder, copy the executable, data, lang, Hurrican.ico and applicable documentation and licensing notices together, and launch with --pathdata pointing to that folder.

On Windows:

cmake --install Hurrican/build-sdl3 --prefix "$PWD/Windows-Release"

Include required non-system runtime DLLs beside Hurrican-EX.exe, including transitive dependencies. Inspect dependencies with ldd in MSYS2 or an equivalent PE inspection tool. Test outside the build environment. For shared SDL builds, include the matching SDL3, SDL3_image and SDL3_mixer DLLs. Static SDL linkage does not eliminate other runtime dependencies on any platform. AppImage, macOS app bundles and universal binaries require separate packaging.

Updating and rebuilding

git pull --ff-only
git submodule update --init --recursive
cmake --build Hurrican/build-sdl3 --parallel 4
ctest --test-dir Hurrican/build-sdl3 --output-on-failure

Installed SDL3 packages

For a build without SDL downloads, install the development packages for SDL3 (3.4+), SDL3_image (3.2+ with PNG support) and SDL3_mixer (3.2+ with WAV support). If they are outside the usual search paths, add -DCMAKE_PREFIX_PATH=/path/to/prefix to the configure command.

cmake -S Hurrican -B Hurrican/build-local -G Ninja -DCMAKE_BUILD_TYPE=Release -DHURRICAN_FETCH_SDL3=OFF
cmake --build Hurrican/build-local --parallel 4

Build options

CMake option: Effect

HURRICAN_FETCH_SDL3=AUTO - Use compatible installed SDL packages if available. Otherwise build all three from source. This is the default for new builds.
HURRICAN_FETCH_SDL3=ON - Always build the pinned SDL sources. Use this for static SDL linkage or to match CI.
HURRICAN_FETCH_SDL3=OFF - Require installed SDL packages and stop if the checks fail. Skip all SDL downloads.
HURRICAN_BUILD_TESTS=ON: Test loading, Metal Head, virtual gamepads, texture decoding, effect pitch and tracker playback. The audio test uses a dummy device.
OPENMPT=ON: Decode the soundtrack using libopenmpt, enabled by default. Set it to OFF only with an SDL3_mixer build that supports Impulse Tracker modules through libxmp.
RENDERER=GL2: Default OpenGL renderer. Other choices are GL1, GL3, GLES1, GLES2 and GLES3.
FBO=ON: Enable framebuffer scaling with supported renderers.
FAST_RANDOM=OFF: Use the standard random generator.
FAST_TRIG=ON: Enable fast trigonometry approximations.
USE_PRECOMPILED_HEADERS=OFF: Disable precompiled headers.
DISABLE_EXCEPTIONS=ON: Disable exception handling.
DISABLE_MEMPOOLING=ON: Disable the pooled memory manager for debugging.
CMAKE_BUILD_TYPE=Asan or Ubsan: Enable address or undefined behavior checks.

Running

Run hurrican --help to list command-line options. Use --windowmode for a window and --pathdata to point to a directory containing data and lang. On Linux, settings and saves continue to use the existing XDG directories.


HISTORICAL SOURCE RELEASE AND SDL PORT NOTES
============================================
The following original material is preserved for attribution and licensing history. Its old Makefile build instructions and compiler definitions are historical, not instructions for the current SDL3 version.

Hurrican-EX distribution note
The original source release statement and SDL port notes follow below.
See LICENSING.md for the source author's clarification and links.

Hi guys,

I decided to release the sourcecode for Hurrican and its level editor to the public today, along with all the assets that the game contains.
You can take everything contained within this archive and do with it whatever you find appropriate (as long as you don't charge any money for it):
- modify it
- learn from it
- laugh about it
- use it to port the game to other platforms
- fix bugs :D
- release your own game

I have not touched these files for years, so don't expect that everything works out of the box! I trust in your skills to make it all run :)
Of course, I cannot be made responsible for any damage that this code might cause, physical or mental!

If you plan to use assets from the game in a COMMERCIAL release, please contact me at
info@eiswuxe.de

It would be nice if you could give some credit to Poke53280 if you choose to use anything contained within this archive in your own releases. But it's not necessary. Since I would like to know how far this stuff travels, I would love to hear about your releases, just to see what you make of this old stuff. So feel free to tell me about your projects :)

cheers and have fun,
Eiswuxe


SDL/OpenGL-ES Port Information

Thanks to the release by Eiswuxe we now have the privilege of enhancing Hurrican. I have extended the source code to be compatible with SDL systems that are OpenGL-ES compatible.
All changes by myself within exisiting files are under the same copyright as the original source. All original files are under the MIT license.

Build Instructions
In general these instructions should work for most linux versions:
cd src && make

Definitions:
  Platform Type
    PLATFORM_DIRECTX : Use the original directx code
    PLATFORM_SDL     : Use the new SDL/OpenGL code
    __WIN32__    : Use on windows builds
  OpenGL Options:
    EGL      : see SDLPort/eglport.h
    USE_GL1          : Use the OpenGL 1.X code (fixed pipline)
    USE_GLES1        : Use the OpenGL 1.X code with ES compatible (requires USE_GL1)
    USE_GL2          : Use the OpenGL 2.0 code (programable pipline)
    USE_GLES2        : Use the OpenGL 2.0 code with ES compatible (requires USE_GL2)
    USE_PVRTC    : Use ImgTec's PVRTC texture compression (only for PVR gpu's)
  Sound:
    USE_MODPLUG      : Use the stable modplug code for music. (otherwise mikmod is used, which is known to have problems)
    
  Other:
    ENABLE_CONSOLE_COMMANDS : turns a console where commands can be entered
    _DEBUG          : enables some debug output


 Typical desktop build would use: -DPLATFORM_SDL -DUSE_GL2 -DUSE_MODPLUG -DENABLE_CONSOLE_COMMANDS
 An mobile device may use : -DPLATFORM_SDL -DUSE_GL2 -DUSE_GLES2 -DUSE_EGL_SDL -DUSE_MODPLUG -DENABLE_CONSOLE_COMMANDS
 Check the makefile for other examples.

 Pickle (pickle136@gmail.com)

Note: For cross-platform file/directory handling, the SDL port makes use of the cross-platform 'tinydir' library. Much thanks to Cong Xu, the author. https://github.com/cxong/tinydir Copyright (c) 2013, Cong Xu  - Simplified BSD License.
