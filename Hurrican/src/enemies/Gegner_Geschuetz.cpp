// --------------------------------------------------------------------------------------
// The turret on the ceiling
//
// Hangs closed on the ceiling, and opens in the loop when the player is nearby
// --------------------------------------------------------------------------------------

#include "Gegner_Geschuetz.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerGeschuetz::GegnerGeschuetz(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 50;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimSpeed = 0.75f;
    ChangeLight = Light;
    Destroyable = true;
    TestBlock = false;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerGeschuetz::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;

    SimpleAnimation();

    // Update the current action
    switch (Handlung) {
        // Cannon hangs on the ceiling and waits until the player comes into his range
        case GEGNER::STEHEN: {
            // Players in sight? then open
            if (pAim->ypos + 70 >= yPos && PlayerAbstandHoriz() < 400 && PlayerAbstandVert() < 400) {
                Handlung = GEGNER::SCHIESSEN;
                AnimPhase = 1;
                AnimStart = 11;
                AnimEnde = 11;
                AnimCount = 0.0f;
            }
        } break;

        case GEGNER::SCHIESSEN: {
            // Give up the projectile?
            if (AnimPhase == AnimStart) {
                Projectiles.PushProjectile(xPos + 27.0f, yPos + 36.0f, KRABBLERLASER1);
                SoundManager.PlayWave3D(static_cast<int>(xPos + 30.0f), static_cast<int>(yPos + 30.0f), 44000,
                                        SOUND::LASERSHOT);
                Handlung = GEGNER::SCHLIESSEN;
                AnimEnde = 25;
                AnimStart = 0;
            }
        } break;

        case GEGNER::SCHLIESSEN: {
            // Quite closed?
            if (AnimPhase == AnimStart) {
                Handlung = GEGNER::STEHEN;
                AnimEnde = 0;
                AnimStart = 0;
                AnimPhase = 0;
            }
        } break;

        default:
            break;
    }  // switch

    TestDamagePlayers(Timer.sync(5.0f));
}

// --------------------------------------------------------------------------------------
// Geshuetz exploded
// --------------------------------------------------------------------------------------

void GegnerGeschuetz::GegnerExplode() {
    // Explosion
    PartikelSystem.PushPartikel(xPos - 10.0f, yPos - 10.0f, EXPLOSION_MEDIUM2);

    PartikelSystem.PushPartikel(xPos - 10.0f, yPos - 10.0f, SMOKEBIG);

    for (int i = 0; i < 10; i++)
        PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(40)),
                                    yPos + static_cast<float>(GetRandom(40)), LONGFUNKE);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 200;
}
