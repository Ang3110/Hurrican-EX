// File : Globals.hpp

// --------------------------------------------------------------------------------------
//
// Header file with globally valid macros, definitions, etc.
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _GLOBALS_HPP_
#define _GLOBALS_HPP_

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include "Mathematics.hpp"
#include "SDL_port.hpp"
#include "Texts.hpp"

#include <type_traits>

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

//-----------

inline constexpr char HURRICAN_EX_NAME[] = "Hurrican EX";

enum class GameStateEnum {
  CRACKTRO,
  VORSPANN,
  INTRO,
  MAINMENU,
  GAMELOOP,
  OUTTRO
};

// --------------------------------------------------------------------------------------
// Definitions for the gameplay
// --------------------------------------------------------------------------------------

constexpr float MAX_ENERGY = 100.0f;        // Maximum player energy value
constexpr float MAX_ARMOUR = 200.0f;        // Maximum wheel value
constexpr int DIAMONDS_FOR_EXTRALIFE = 50;  // Diamonds that can be used for 200 units of time

#if defined(__AROS__)
#  define TEMP_FILE_PREFIX "T:"
#else
#  define TEMP_FILE_PREFIX
#endif

// --------------------------------------------------------------------------------------
// Functions
// --------------------------------------------------------------------------------------
template<typename T>
inline void clampAngle(T& angle) {
    static_assert(std::is_arithmetic<T>::value, "Arithmetic value required in clampAngle.");

    constexpr T MIN_ANGLE = static_cast<T>(0);
    constexpr T MAX_ANGLE = static_cast<T>(360);

    while (angle < MIN_ANGLE)
      angle += MAX_ANGLE;
    while (angle >= MAX_ANGLE)
      angle -= MAX_ANGLE;
}

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern bool GameRunning;  // The game is playing :-
#ifndef NDEBUG
extern bool DebugMode;  // Debug Mode on/off
#endif
extern bool HasCheated;

#endif
