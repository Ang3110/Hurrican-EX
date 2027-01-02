// --------------------------------------------------------------------------------------
// The falling boulder
//
// rests in the ceiling and waits until the player passes through underneath, to then fall down
// --------------------------------------------------------------------------------------

#include "Gegner_FallingRock.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFallingRock::GegnerFallingRock(int Wert1, int Wert2, bool Light) {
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

void GegnerFallingRock::DoKI() {
    // Update the current action
    switch (Handlung) {
        case GEGNER::FALLEN:  // The rock falls
        {
            // Maximum speed limitation
            if (ySpeed > 50.0f)
                yAcc = 0.0f;

            // Player touches stone
            TestDamagePlayers(40.0f, true);

            // Stone has landed on the ground
            if (ySpeed > 10.0f && (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)) {
                Energy = 0;
            }
        } break;

        case GEGNER::LAUFEN:  // Stone waits until the player comes by
        {
            for (int p = 0; p < NUMPLAYERS; p++)
                if (Player[p].xpos + Player[p].CollideRect.right > xPos && Player[p].xpos < xPos + 80 &&
                    Player[p].ypos > yPos && PlayerAbstand() < 480) {
                    Active = true;

                    // Create smoke where the stone leaves the ceiling
                    for (int i = 0; i < 3; i++) {
                        PartikelSystem.PushPartikel(xPos - 10.0f, yPos + static_cast<float>(i * 10), SMOKE);
                        PartikelSystem.PushPartikel(xPos + 63.0f, yPos + static_cast<float>(i * 10), SMOKE);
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
// Falling Rock Explodes
// --------------------------------------------------------------------------------------

void GegnerFallingRock::GegnerExplode() {
    // and fragments produce smoke
    for (int i = 0; i < 10; i++) {
        PartikelSystem.PushPartikel(xPos - 12.0f + static_cast<float>(GetRandom(80)),
                                    yPos + 20.0f + static_cast<float>(GetRandom(20)), SMOKE);
        PartikelSystem.PushPartikel(xPos - 12.0f + static_cast<float>(GetRandom(80)),
                                    yPos + static_cast<float>(GetRandom(40)), ROCKSPLITTER);
        PartikelSystem.PushPartikel(xPos - 12.0f + static_cast<float>(GetRandom(80)),
                                    yPos + static_cast<float>(GetRandom(40)), ROCKSPLITTERSMALL);
    }
    SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::STONEEXPLODE);  // Play the sound

    Player[0].Score += 100;
}
