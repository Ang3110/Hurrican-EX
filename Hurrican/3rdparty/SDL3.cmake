# Optional build for systems without all three SDL3 development packages.
include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

FetchContent_Declare(SDL3
    URL https://libsdl.org/release/SDL3-3.4.22.tar.gz
        https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz
    URL_HASH SHA256=60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427)
FetchContent_Declare(SDL3_image
    URL https://www.libsdl.org/projects/SDL_image/release/SDL3_image-3.4.10.tar.gz
        https://github.com/libsdl-org/SDL_image/releases/download/release-3.4.10/SDL3_image-3.4.10.tar.gz
    URL_HASH SHA256=081f583c499b34e0b573d84b7e13cdb6f74328eb35510e1a38504f22a20f7ebb)
FetchContent_Declare(SDL3_mixer
    URL https://www.libsdl.org/projects/SDL_mixer/release/SDL3_mixer-3.2.6.tar.gz
        https://github.com/libsdl-org/SDL_mixer/releases/download/release-3.2.6/SDL3_mixer-3.2.6.tar.gz
    URL_HASH SHA256=21ae2d101350e0aae075383c01a51aa5a66f18bf87181fd83df1707926b50569)

# Keep options scoped to these dependencies. Link them into the executable so
# the install target also works when the host has no system SDL installation.
function(hurrican_build_sdl3)
    set(BUILD_SHARED_LIBS OFF)
    set(SDL_SHARED OFF)
    set(SDL_STATIC ON)
    set(SDL_TEST_LIBRARY OFF)
    set(SDLIMAGE_VENDORED OFF)
    set(SDLIMAGE_BACKEND_STB ON)
    set(SDLIMAGE_PNG_LIBPNG OFF)
    set(SDLIMAGE_AVIF OFF)
    set(SDLIMAGE_JXL OFF)
    set(SDLIMAGE_TIF OFF)
    set(SDLIMAGE_WEBP OFF)
    set(SDLMIXER_VENDORED OFF)
    set(SDLMIXER_GME OFF)
    set(SDLMIXER_MIDI OFF)
    set(SDLMIXER_OPUS OFF)
    set(SDLMIXER_WAVPACK OFF)
    if(OPENMPT)
        set(SDLMIXER_MOD OFF)
    endif()
    FetchContent_MakeAvailable(SDL3 SDL3_image SDL3_mixer)
endfunction()

hurrican_build_sdl3()
