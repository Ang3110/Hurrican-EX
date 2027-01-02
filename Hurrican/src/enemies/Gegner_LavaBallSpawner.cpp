// --------------------------------------------------------------------------------------
// The Lava Ball Spawner
//
// Creates lava balls that hop from the lava
// --------------------------------------------------------------------------------------

#include "Gegner_LavaBallSpawner.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerLavaBallSpawner::GegnerLavaBallSpawner(int Wert1, int Wert2, bool Light) {
    Active = true;
    Handlung = GEGNER::LAUFEN;
    Energy = 50;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    Delay = static_cast<float>(Wert2);
    DontMove = true;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerLavaBallSpawner::DoKI() {
    // Wait until a new one is shot
    //
    int pa = PlayerAbstand();
    if (pa < 2000) {
        Delay -= Timer.sync(1.0f);
    }

    if (Delay <= 0.0f) {
        Delay = static_cast<float>(Value2 + GetRandom(20));
        Gegner.PushGegner(xPos, yPos, LAVABALL, Value1, Value2, ChangeLight);
    }
}

// --------------------------------------------------------------------------------------
// LavaBall Explodes
// --------------------------------------------------------------------------------------

void GegnerLavaBallSpawner::GegnerExplode() {}
