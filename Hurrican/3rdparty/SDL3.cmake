# Keep the original ON/OFF interface, including existing BOOL cache entries.
set(HURRICAN_FETCH_SDL3 AUTO CACHE STRING "SDL3 dependencies: AUTO, ON (pinned sources), OFF (installed only)")
set_property(CACHE HURRICAN_FETCH_SDL3 PROPERTY TYPE STRING)
set_property(CACHE HURRICAN_FETCH_SDL3 PROPERTY STRINGS AUTO ON OFF)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

function(_hurrican_declare_sdl name version sha256)
    string(REPLACE "SDL3" "SDL" upstream "${name}")
    if(name STREQUAL "SDL3")
        set(mirror "https://libsdl.org/release")
    else()
        set(mirror "https://www.libsdl.org/projects/${upstream}/release")
    endif()
    set(archive "${name}-${version}.tar.gz")
    FetchContent_Declare(${name}
        URL "${mirror}/${archive}"
            "https://github.com/libsdl-org/${upstream}/releases/download/release-${version}/${archive}"
        URL_HASH "SHA256=${sha256}"
        TLS_VERIFY ON)
    message(STATUS "Hurrican-EX: ${name} ${version} (source)")
endfunction()

function(_hurrican_configure_sdl)
    string(TOUPPER "${HURRICAN_FETCH_SDL3}" mode)
    if(mode MATCHES "^(TRUE|YES|Y|1)$")
        set(mode ON)
    elseif(mode MATCHES "^(FALSE|NO|N|0)$")
        set(mode OFF)
    elseif(NOT mode MATCHES "^(AUTO|ON|OFF)$")
        message(FATAL_ERROR "HURRICAN_FETCH_SDL3 must be AUTO, ON or OFF (got '${HURRICAN_FETCH_SDL3}').")
    endif()

    # Respect the requested target, including cross builds and universal macOS builds.
    set(arch "${CMAKE_SYSTEM_PROCESSOR}")
    if(APPLE AND CMAKE_OSX_ARCHITECTURES)
        list(JOIN CMAKE_OSX_ARCHITECTURES "+" arch)
    elseif(CMAKE_GENERATOR_PLATFORM)
        set(arch "${CMAKE_GENERATOR_PLATFORM}")
    elseif(CMAKE_CXX_COMPILER_TARGET)
        set(arch "${CMAKE_CXX_COMPILER_TARGET}")
    endif()
    message(STATUS "Hurrican-EX: ${CMAKE_SYSTEM_NAME} ${arch}, HURRICAN_FETCH_SDL3=${mode}")

    set(sdl_targets SDL3_image::SDL3_image SDL3_mixer::SDL3_mixer SDL3::SDL3)
    if(NOT mode STREQUAL "ON")
        # Only a complete, usable set escapes this directory. Partial imports
        # would otherwise collide with the aliases created by FetchContent.
        add_subdirectory(3rdparty/sdl3-system)
        if(TARGET hurrican_sdl3)
            return()
        endif()
        if(mode STREQUAL "OFF")
            message(FATAL_ERROR "Installed SDL3 packages unusable: ${sdl_problem}. "
                "Install the matching development packages for ${arch}, set CMAKE_PREFIX_PATH "
                "or configure with -DHURRICAN_FETCH_SDL3=ON.")
        endif()
        message(STATUS "Hurrican-EX: ${sdl_problem}. Building all three SDL libraries from source.")
    endif()

    include(FetchContent)
    # Do not let a global FetchContent preference mix in installed packages.
    set(FETCHCONTENT_TRY_FIND_PACKAGE_MODE NEVER)
    _hurrican_declare_sdl(SDL3 3.4.22
        60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427)
    _hurrican_declare_sdl(SDL3_image 3.4.10
        081f583c499b34e0b573d84b7e13cdb6f74328eb35510e1a38504f22a20f7ebb)
    _hurrican_declare_sdl(SDL3_mixer 3.2.6
        21ae2d101350e0aae075383c01a51aa5a66f18bf87181fd83df1707926b50569)

    # Keep static linkage and codec choices local to the SDL subprojects.
    # ccache skips most of SDL's C files when they use precompiled headers.
    if(CMAKE_C_COMPILER_LAUNCHER MATCHES "ccache" AND NOT DEFINED CMAKE_DISABLE_PRECOMPILE_HEADERS)
        set(CMAKE_DISABLE_PRECOMPILE_HEADERS ON)
    endif()
    set(BUILD_SHARED_LIBS OFF)
    set(SDL_SHARED OFF)
    set(SDL_STATIC ON)
    set(SDL_TEST_LIBRARY OFF)
    set(SDLIMAGE_VENDORED OFF)
    set(SDLIMAGE_PNG ON)
    set(SDLIMAGE_BACKEND_STB ON)
    set(SDLIMAGE_PNG_LIBPNG OFF)
    set(SDLIMAGE_AVIF OFF)
    set(SDLIMAGE_JXL OFF)
    set(SDLIMAGE_TIF OFF)
    set(SDLIMAGE_WEBP OFF)
    set(SDLMIXER_VENDORED OFF)
    set(SDLMIXER_WAVE ON)
    set(SDLMIXER_GME OFF)
    set(SDLMIXER_MIDI OFF)
    set(SDLMIXER_OPUS OFF)
    set(SDLMIXER_WAVPACK OFF)
    if(OPENMPT)
        set(SDLMIXER_MOD OFF)
    else()
        set(SDLMIXER_MOD ON)
        set(SDLMIXER_MOD_XMP ON)
    endif()

    FetchContent_MakeAvailable(SDL3 SDL3_image SDL3_mixer)
    foreach(target IN LISTS sdl_targets)
        if(NOT TARGET ${target})
            message(FATAL_ERROR "Missing ${target}. Check the SDL source directories and "
                "FETCHCONTENT_FULLY_DISCONNECTED, or install all three SDL development packages.")
        endif()
    endforeach()
    if(NOT OPENMPT)
        get_directory_property(has_xmp DIRECTORY "${sdl3_mixer_SOURCE_DIR}" DEFINITION SDLMIXER_MOD_XMP_ENABLED)
        if(NOT has_xmp)
            message(FATAL_ERROR "OPENMPT=OFF needs libxmp to play the soundtrack. "
                "Install the libxmp development package or set -DOPENMPT=ON and install libopenmpt.")
        endif()
    endif()
    add_library(hurrican_sdl3 INTERFACE)
    target_link_libraries(hurrican_sdl3 INTERFACE ${sdl_targets})
endfunction()

_hurrican_configure_sdl()
