// File : GetKeyName.cpp

//---------------------------------------------------------------------------------------
//
// Look up keyboard key names
// von Jörg Matthias Winterstein
//
// (c) 2002 Poke53280
//
// visit www.poke53280.de
//
//---------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------
// Include files
//---------------------------------------------------------------------------------------

#include "GetKeyName.hpp"  // Local header
#include "DX8Input.hpp"

//---------------------------------------------------------------------------------------
// Function: GetKeyName
// Description : Delivers a string with the name of the parameter passed
//				  DirectInput Keyboard Scan Codes Back
//---------------------------------------------------------------------------------------

const char *GetKeyName(int DIK_Code) {
// DKS - Now, we use SDL's names - The game originally assumed a German keyboard
    return SDL_GetKeyName(static_cast<SDL_Keycode>(DIK_Code));
}
