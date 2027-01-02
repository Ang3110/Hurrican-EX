// --------------------------------------------------------------------------------------
// The Platform
//
// Drives at x and y speeds corresponding to the values in the air and turns around at a turning point
// --------------------------------------------------------------------------------------

#include "Trigger_Plattform.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerPlattform::GegnerPlattform(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    xSpeed = static_cast<float>(Wert1);
    ySpeed = static_cast<float>(Wert2);

    ChangeLight = Light;
    Destroyable = false;
    Active = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerPlattform::DoKI() {
    if (TileEngine.GetUsedPowerBlock() == 2)
        AnimPhase = 1;
    else
        AnimPhase = 0;

    // Turn around at turning points

    if (blockl & BLOCKWERT_WENDEPUNKT)
        xSpeed = static_cast<float>(Value1);

    if (blockr & BLOCKWERT_WENDEPUNKT)
        xSpeed = -static_cast<float>(Value1);

    if (blocko & BLOCKWERT_WENDEPUNKT)
        ySpeed = static_cast<float>(Value2);

    if (blocku & BLOCKWERT_WENDEPUNKT)
        ySpeed = -static_cast<float>(Value2);

    // The player is on the platform
    //
    PlattformTest(GegnerRect[GegnerArt]);
}

// --------------------------------------------------------------------------------------
// Platform Explodes
// --------------------------------------------------------------------------------------

void GegnerPlattform::GegnerExplode() {}
