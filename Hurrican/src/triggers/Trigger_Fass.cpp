// --------------------------------------------------------------------------------------
// The barrel
//
// Stand around waiting to be ballooned, whereupon it explodes and distributes fiery splinters that can
// hurt enemies
// --------------------------------------------------------------------------------------

#include "Trigger_Fass.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFass::GegnerFass(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 10;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = 0;
    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFass::DoKI() {
    // Determine if the Hurrican is on the barrel
    PlattformTest(GegnerRect[GegnerArt]);

    // Moving barrel
    for (int p = 0; p < NUMPLAYERS; p++)
        if (SpriteCollision(Player[p].xpos, Player[p].ypos, Player[p].CollideRect, xPos, yPos, GegnerRect[GegnerArt]) ==
            true) {
            xPos += Timer.sync(Player[p].xspeed / 2.0f);
            Player[p].xpos -= Timer.sync(Player[p].xspeed / 2.0f);
        }

    // Update the current action
    switch (Handlung) {
        // Waiting for the Hurrican =
        case GEGNER::STEHEN: {
            if (!(blocku & BLOCKWERT_WAND) && !(blocku & BLOCKWERT_PLATTFORM)) {
                ySpeed = 1.0f;
                yAcc = 8.0f;

                Handlung = GEGNER::FALLEN;
            }
        } break;

        // Fass falls down
        case GEGNER::FALLEN: {
            // Crushing to the ground? Then let it explode
            if (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)

                Energy = 0.0f;

        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// Barrel exploded
// --------------------------------------------------------------------------------------

void GegnerFass::GegnerExplode() {
    SoundManager.PlayWave(25, 128, 11025, SOUND::EXPLOSION1);

    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 50.0f + static_cast<float>(GetRandom(48)),
                                    yPos - 50.0f + static_cast<float>(GetRandom(56)), EXPLOSION_BIG);

    for (int i = 0; i < 8; i++)
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(48)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(56)), EXPLOSION_MEDIUM);

    for (int i = 0; i < 20; i++)
        PartikelSystem.PushPartikel(xPos - 2.0f + static_cast<float>(GetRandom(48)),
                                    yPos - 2.0f + static_cast<float>(GetRandom(12)), FUNKE);

    // Eject flame splitters
    for (int i = 0; i < 16; i++)
        Projectiles.PushProjectile(xPos - 24.0f + static_cast<float>(GetRandom(48)),
                                   yPos + static_cast<float>(GetRandom(20)), FLAMME);
}
