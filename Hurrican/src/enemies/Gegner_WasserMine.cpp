// --------------------------------------------------------------------------------------
// The WaterMine
//
// flounders in the water and waits for a collision ;
// --------------------------------------------------------------------------------------

#include "Gegner_WasserMine.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerWasserMine::GegnerWasserMine(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 20;
    AnimSpeed = 3.0f;
    ChangeLight = Light;
    Destroyable = false;
    AnimSpeed = 4.0f;
    AnimEnde = 10;
    Value1 = static_cast<int>(Wert1);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerWasserMine::DoKI() {
    SimpleAnimation();

    // Touching the player?
    TestDamagePlayers(50.0f, true);
}

// --------------------------------------------------------------------------------------
// Watermine Explodes
// --------------------------------------------------------------------------------------

void GegnerWasserMine::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000, SOUND::EXPLOSION3);
    SoundManager.PlayWave(100, 128, 14000, SOUND::EXPLOSION4);

    ShakeAtCenter(5.0f);

    for (int i = 0; i < 50; i++)
        PartikelSystem.PushPartikel(xPos - 5.0f + static_cast<float>(GetRandom(40)),
                                    yPos - 5.0f + static_cast<float>(GetRandom(60)), WATERFLUSH_HIGH);

    for (int i = 0; i < 25; i++)
        PartikelSystem.PushPartikel(xPos - 5.0f + static_cast<float>(GetRandom(40)),
                                    yPos - 50.0f + static_cast<float>(GetRandom(110)), SPIDERSPLITTER);

    PartikelSystem.PushPartikel(xPos - 40.0f, yPos - 55.0f, EXPLOSION_GIANT);
}
