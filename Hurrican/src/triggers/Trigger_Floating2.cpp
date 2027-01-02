// --------------------------------------------------------------------------------------
// The Medium Floating Platform
//
// Goes down a bit when the Hurrican jumps on it
// The faster the fall velocity comes up, the further it goes down.
// --------------------------------------------------------------------------------------

#include "Trigger_Floating2.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFloating2::GegnerFloating2(int Wert1, int Wert2, bool Light) {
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
// Floating 2
// --------------------------------------------------------------------------------------

void GegnerFloating2::DoKI() {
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
        PartikelSystem.PushPartikel(xPos + 5.0f, yPos + 9.0f, FLOATSMOKE);
        PartikelSystem.PushPartikel(xPos + 92.0f, yPos + 9.0f, FLOATSMOKE);

        PartikelSystem.PushPartikel(xPos + 45.0f, yPos + 12.0f, FLOATSMOKE);
        PartikelSystem.PushPartikel(xPos + 49.0f, yPos + 12.0f, FLOATSMOKE);
    }
}

// --------------------------------------------------------------------------------------
// Floating2 Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerFloating2::GegnerExplode() {}
