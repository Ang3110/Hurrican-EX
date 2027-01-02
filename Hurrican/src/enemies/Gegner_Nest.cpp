// --------------------------------------------------------------------------------------
// The Wasp Nest
//
// Produces wasps at irregular intervals
// --------------------------------------------------------------------------------------

#include "Gegner_Nest.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerNest::GegnerNest(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Energy = 120;
    AnimSpeed = 1.0f;
    ChangeLight = Light;
    Destroyable = true;
    AnimCount = 50.0f;
    Value1 = Wert1;
    Value2 = Wert2;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerNest::DoKI() {
    // Wasp spawning?
    //

    if (PlayerAbstand() < 800 && Value2 != 99)  // No wasps spawn in the tutorial
    {
        AnimCount -= Timer.sync(1.0f);

        if (AnimCount <= 0.0f) {
            Gegner.PushGegner(xPos + 20.0f, yPos - 10.0f, STAHLMUECKE, 0, 0, false);
            AnimCount = static_cast<float>(GetRandom(30) + 30);
        }
    }

    // Test whether the player touches the nest
    //
    TestDamagePlayers(Timer.sync(0.5f));
}

// --------------------------------------------------------------------------------------
// The Nest Explodes
// --------------------------------------------------------------------------------------

void GegnerNest::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION4);

    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 25.0f + static_cast<float>(GetRandom(20)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(50)), EXPLOSION_MEDIUM2);

    PartikelSystem.PushPartikel(xPos - 5.0f, yPos - 5.0f, NESTLUFT);

    Player[0].Score += 500;
}
