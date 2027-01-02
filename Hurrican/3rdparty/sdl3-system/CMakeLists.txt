# Imported targets must stay local if the installed set is incomplete.
set(CMAKE_FIND_PACKAGE_TARGETS_GLOBAL OFF)
set(SDL3_min 3.4)
set(SDL3_image_min 3.2)
set(SDL3_mixer_min 3.2)
set(missing "")
foreach(pkg IN ITEMS SDL3 SDL3_image SDL3_mixer)
    find_package(${pkg} ${${pkg}_min} CONFIG QUIET)
    if(NOT ${pkg}_FOUND OR NOT TARGET ${pkg}::${pkg})
        list(APPEND missing "${pkg} >= ${${pkg}_min}")
    endif()
endforeach()

# Upstream package configs can advertise a higher core requirement or a
# reduced set of decoders. The game loads PNG textures and WAV effects.
if(SDL3_FOUND)
    foreach(required IN ITEMS SDLIMAGE_SDL3_REQUIRED_VERSION SDLMIXER_SDL3_REQUIRED_VERSION)
        if(DEFINED ${required} AND SDL3_VERSION VERSION_LESS "${${required}}")
            list(APPEND missing "SDL3 >= ${${required}}")
        endif()
    endforeach()
endif()
if(SDL3_image_FOUND AND DEFINED SDLIMAGE_PNG AND NOT SDLIMAGE_PNG)
    list(APPEND missing "SDL3_image with PNG support")
endif()
if(SDL3_mixer_FOUND AND DEFINED SDLMIXER_WAVE AND NOT SDLMIXER_WAVE)
    list(APPEND missing "SDL3_mixer with WAV support")
endif()
if(NOT OPENMPT AND SDL3_mixer_FOUND AND DEFINED SDLMIXER_MOD AND NOT SDLMIXER_MOD)
    list(APPEND missing "SDL3_mixer with libxmp for OPENMPT=OFF")
endif()
if(missing)
    list(REMOVE_DUPLICATES missing)
    list(JOIN missing ", " missing)
    set(sdl_problem "Missing or incompatible packages: ${missing}" PARENT_SCOPE)
    return()
endif()

# A matching version alone doesn't guarantee the libraries fit the target ABI.
# Link without running the executable so this also works with cross toolchains.
include(CheckCXXSourceCompiles)
set(CMAKE_REQUIRED_LIBRARIES "")
foreach(target IN LISTS sdl_targets)
    # Older try_compile versions require the underlying imported target.
    get_target_property(real_target ${target} ALIASED_TARGET)
    if(real_target)
        list(APPEND CMAKE_REQUIRED_LIBRARIES ${real_target})
    else()
        list(APPEND CMAKE_REQUIRED_LIBRARIES ${target})
    endif()
endforeach()
set(CMAKE_TRY_COMPILE_TARGET_TYPE EXECUTABLE)
unset(HURRICAN_SDL3_LINKS CACHE)
check_cxx_source_compiles([=[
    #include <SDL3/SDL.h>
    #include <SDL3_image/SDL_image.h>
    #include <SDL3_mixer/SDL_mixer.h>
    int main() { return SDL_GetVersion() + IMG_Version() + MIX_Version(); }
]=] HURRICAN_SDL3_LINKS)
if(NOT HURRICAN_SDL3_LINKS)
    set(sdl_problem "Cannot compile and link the installed SDL3, SDL3_image and SDL3_mixer together for ${arch}" PARENT_SCOPE)
    return()
endif()

message(STATUS "Hurrican-EX: installed SDL3 ${SDL3_VERSION}, SDL3_image ${SDL3_image_VERSION}, SDL3_mixer ${SDL3_mixer_VERSION}")
add_library(hurrican_sdl3 INTERFACE)
target_link_libraries(hurrican_sdl3 INTERFACE ${sdl_targets})
