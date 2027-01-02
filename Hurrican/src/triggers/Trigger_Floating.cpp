// --------------------------------------------------------------------------------------
// The small floating platform
//
// Goes down a bit when the Hurrican jumps on it
// The faster the fall velocity comes up, the further it goes down.
// --------------------------------------------------------------------------------------

#include "Trigger_Floating.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFloating::GegnerFloating(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    BlickRichtung = DirectionEnum::RECHTS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    if (Value1 == 0)
        Value1 = 16;
    ChangeLight = Light;
    Destroyable = false;
    AnimCount = 0.0f;
}

// --------------------------------------------------------------------------------------
// Floating AI
// --------------------------------------------------------------------------------------

void GegnerFloating::DoKI() {
    BlickRichtung = DirectionEnum::RECHTS;

    if (auto *landing = PlattformTest(GegnerRect[GegnerArt]); landing && ySpeed == 0.0f) {
        Value2 = static_cast<int>(yPos);
        ySpeed = landing->yspeed / 3.0f;
        yAcc = -3.0f;
    }

    // Platform back at starting point?
    //
    if (ySpeed < 0.0f && static_cast<int>(yPos) <= Value2) {
        ySpeed = 0.0f;
        yAcc = 0.0f;
        yPos = static_cast<float>(Value2);
    }

    // Counter for particle counting down
    //
    AnimCount -= Timer.sync(1.0f);

    // Create particles and counter-reset them
    //
    if (AnimCount <= 0.0f) {
        AnimCount = 0.15f;
        PartikelSystem.PushPartikel(xPos + 14.0f, yPos + 5.0f, FLOATSMOKE);
    }
}

// --------------------------------------------------------------------------------------
// Floating Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerFloating::GegnerExplode() {}
