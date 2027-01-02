// --------------------------------------------------------------------------------------
// The stalagtite
//
// Wait like the falling stone until the player passes underneath, and then falls down
// --------------------------------------------------------------------------------------

#include "Gegner_Stalagtit.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerStalagtit::GegnerStalagtit(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 10;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerStalagtit::DoKI() {
    // Update the current action
    switch (Handlung) {
        case GEGNER::FALLEN:  // The rock falls
        {
            // Maximum speed limitation
            if (ySpeed > 50.0f)
                yAcc = 0.0f;

            TestDamagePlayers(50.0f, true);

            // Stone has landed on the ground
            if (blocku & BLOCKWERT_WAND) {
                Energy = 0;
            }
        } break;

        case GEGNER::LAUFEN:  // Stone waits until the player comes by
        {
            if (pAim->xpos + pAim->CollideRect.right > xPos && pAim->xpos < xPos + 80 &&
                pAim->ypos > yPos &&
                PlayerAbstand() < RENDERWIDTH) {
                // Particles create where the stone leaves the ceiling
                for (int i = 0; i < 3; i++) {
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(i * 10),
                                                yPos + 30.0f, ROCKSPLITTERSMALLBLUE);
                }

                // Play the sound
                SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::STONEFALL);

                Handlung = GEGNER::FALLEN;
                ySpeed = 0.0f;
                yAcc = 12.0f;
            }
        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// Stalagtite explodes
// --------------------------------------------------------------------------------------

void GegnerStalagtit::GegnerExplode() {
    // and fragments produce smoke
    for (int i = 0; i < 20; i++) {
        PartikelSystem.PushPartikel(xPos - 8.0f + static_cast<float>(GetRandom(40)),
                                    yPos - 8.0f + static_cast<float>(GetRandom(80)), SMOKE);
        PartikelSystem.PushPartikel(xPos - 8.0f + static_cast<float>(GetRandom(40)),
                                    yPos - 8.0f + static_cast<float>(GetRandom(80)), ROCKSPLITTERSMALLBLUE);
    }
    SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::STONEEXPLODE);  // Play the sound

    Player[0].Score += 100;
}
