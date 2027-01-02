// --------------------------------------------------------------------------------------
// The falling bomb in the elevator
//
// The Hurrican falls on the bulb from above
// --------------------------------------------------------------------------------------

#include "Gegner_FallBombe.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFallBombe::GegnerFallBombe(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::NOTVISIBLE;
    Energy = 10;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    AnimEnde = 6;
    AnimStart = 0;
    AnimSpeed = 1.0f;
    ySpeed = 10.0f;
    yAcc = 3.0f;
    SmokeDelay = 0.0f;
    TestBlock = false;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFallBombe::DoKI() {
    SimpleAnimation();

    switch (Handlung) {
        // Stone is "activated" (set over the Hurrican so that it can fall from there)
        case GEGNER::NOTVISIBLE: {
            Handlung = GEGNER::FALLEN;
            yPos -= RENDERHEIGHT + 59.0f;
            if (yPos < 0.0f)
                yPos = 0.0f;
        } break;

        // The rock falls
        case GEGNER::FALLEN: {
            if (ySpeed > g_Fahrstuhl_Speed + 50.0f)
                ySpeed = g_Fahrstuhl_Speed + 50.0f;

            SmokeDelay -= Timer.sync(1.0f);

            if (SmokeDelay <= 0.0f) {
                SmokeDelay = 0.15f;
                PartikelSystem.PushPartikel(xPos - static_cast<float>(GetRandom(8)),
                                            yPos - 16.0f, SMOKE);
            }
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the stone
    TestDamagePlayers(25.0f, true);

    if (yPos >= g_Fahrstuhl_yPos - 59)
        Energy = 0.0f;
}

// --------------------------------------------------------------------------------------
// FallBomb Explodes
// --------------------------------------------------------------------------------------

void GegnerFallBombe::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
    PartikelSystem.PushPartikel(xPos - 40.0f, yPos, EXPLOSION_BIG);

    for (int i = 0; i < 40; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(20)),
                                    yPos + 40.0f + static_cast<float>(GetRandom(30)), FUNKE);

    for (int i = 0; i < 16; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(30)),
                                    yPos + 40.0f + static_cast<float>(GetRandom(30)), SMOKE3);
}
