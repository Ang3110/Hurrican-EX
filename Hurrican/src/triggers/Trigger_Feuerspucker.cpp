// --------------------------------------------------------------------------------------
// The flamethrower on the wall
//
// Creates the fire trap
// Value1 indicates the direction, Value2 the length until the ceasefire
// --------------------------------------------------------------------------------------

#include "Trigger_Feuerspucker.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFeuerspucker::GegnerFeuerspucker(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 10000;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = Value1;
    ChangeLight = Light;
    Destroyable = false;
    ShotDelay = 1.0f;
    TestBlock = false;
    Active = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFeuerspucker::DoKI() {
    // Update the current action
    switch (Handlung) {
        // Pausing
        case GEGNER::STEHEN: {
            AnimCount += Timer.sync(1.0f);

            // Go balling again?
            if (AnimCount >= 20.0f) {
                AnimCount = 0.0f;
                Handlung = GEGNER::SCHIESSEN;

                // Play sound, louder or quieter depending on the player distance
                SoundManager.PlayWave3D(static_cast<int>(xPos) + 20,
                                        static_cast<int>(yPos) + 20, 11025, SOUND::FEUERFALLE);
            }
        } break;

        // Spitting fire
        case GEGNER::SCHIESSEN: {
            AnimCount += Timer.sync(1.0f);

            // pause?
            if (AnimCount >= Value2) {
                AnimCount = 0.0f;
                Handlung = GEGNER::STEHEN;
            }

            if (PlayerAbstand() < 800) {
                // Create flame (depending on direction)
                ShotDelay -= Timer.sync(1.0f);

                if (ShotDelay <= 0.0f) {
                    ShotDelay = 0.3f;
                    switch (Value1) {
                        case 0:
                            Projectiles.PushProjectile(xPos, yPos, FEUERFALLE);
                            break;
                        case 1:
                            Projectiles.PushProjectile(xPos, yPos, FEUERFALLE2);
                            break;
                        case 2:
                            Projectiles.PushProjectile(xPos, yPos, FEUERFALLE3);
                            break;
                        case 3:
                            Projectiles.PushProjectile(xPos, yPos, FEUERFALLE4);
                            break;
                        default:
                            break;
                    }  // switch
                }
            }
        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// Fire pumper exploded
// --------------------------------------------------------------------------------------

void GegnerFeuerspucker::GegnerExplode() {
    SoundManager.PlayWave(25, 128, 11025, SOUND::EXPLOSION1);

    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 50.0f + static_cast<float>(GetRandom(48)),
                                    yPos - 50.0f + static_cast<float>(GetRandom(56)), EXPLOSION_BIG);

    for (int i = 0; i < 8; i++)
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(48)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(56)), EXPLOSION_MEDIUM);
}
