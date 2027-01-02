// --------------------------------------------------------------------------------------
// The LaFassSpawner
//
// Spawns at certain intervals (value2) the LaFass =
// --------------------------------------------------------------------------------------

#include "Trigger_LaFassSpawner.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerLaFassSpawner::GegnerLaFassSpawner(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::RECHTS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;

    // Default value
    if (Value2 == 0)
        Value2 = 40;

    ChangeLight = Light;
    Destroyable = false;
    OwnDraw = true;
    AnimCount = static_cast<float>(Wert2);
    DontMove = true;
    Active = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerLaFassSpawner::DoKI() {
    // Barrel spawning?
    if (PlayerAbstand() < 800)
        AnimCount -= Timer.sync(1.0f);

    if (AnimCount <= 0.0f) {
        AnimCount = static_cast<float>(Value2);

        // Pushing in the right direction
        if (Value1 == 0) {
            Gegner.PushGegner(xPos, yPos, LAFASS, -5, 0, false);
        } else {
            Gegner.PushGegner(xPos, yPos, LAFASS, 5, 0, false);
        }
    }
}

// --------------------------------------------------------------------------------------
// LaFassSpawner Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerLaFassSpawner::GegnerExplode() {}
