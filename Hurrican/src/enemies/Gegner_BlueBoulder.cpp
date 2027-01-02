// --------------------------------------------------------------------------------------
// The Blue Boulder
//
// The Hurrican falls on the bulb from above
// --------------------------------------------------------------------------------------

#include "Gegner_BlueBoulder.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// Attention: Light gives here false = elevator, true = golem throw
// --------------------------------------------------------------------------------------

GegnerBlueBoulder::GegnerBlueBoulder(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::NOTVISIBLE;
    Energy = 10;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = false;
    Destroyable = false;
    AnimEnde = 14;
    AnimStart = 0;
    AnimSpeed = 1.0f;

    // In the elevator? Then fall down on the player
    if (Light == false)
        ySpeed = g_Fahrstuhl_Speed + static_cast<float>(Value1);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerBlueBoulder::DoKI() {
    SimpleAnimation();

    if (blocku & BLOCKWERT_WAND)
        Energy = 0.0f;

    switch (Handlung) {
        // Stone is "activated" (set over the Hurrican so that it can fall from there)
        case GEGNER::NOTVISIBLE: {
            Handlung = GEGNER::FALLEN;

            // Falling down in the elevator level
            if (g_Fahrstuhl_yPos > -1.0f)
                yPos -= RENDERHEIGHT;

            // on the other hand, fly directly to the player at Golemwurf
            else {
                xSpeed = static_cast<float>(Value1);
                ySpeed = static_cast<float>(Value2);
                yAcc = 2.0f;
                AnimSpeed = 0.4f;
            }
        } break;

        // The rock falls
        case GEGNER::FALLEN: {
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the stone
    TestDamagePlayers(20.0f, true);

    // Testing if the stone hit the elevator
    if (g_Fahrstuhl_yPos > -1.0f && yPos >= g_Fahrstuhl_yPos - GegnerRect[GegnerArt].bottom)
        Energy = 0.0f;

    // Or if he came to a wall.
    if (blockl & BLOCKWERT_WAND || blockr & BLOCKWERT_WAND || blocku & BLOCKWERT_WAND || blocko & BLOCKWERT_WAND)
        Energy = 0.0f;
}

// --------------------------------------------------------------------------------------
// Boulder Explodes
// --------------------------------------------------------------------------------------

void GegnerBlueBoulder::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::STONEEXPLODE);

    for (int i = 0; i < 16; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(60)),
                                    yPos + 5.0f + static_cast<float>(GetRandom(30)), BOULDER_SMALL);

    for (int i = 0; i < 12; i++)
        PartikelSystem.PushPartikel(xPos - 25.0f + static_cast<float>(GetRandom(60)),
                                    yPos - 25.0f + static_cast<float>(GetRandom(50)), SMOKEBIG);
}
