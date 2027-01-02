// --------------------------------------------------------------------------------------
// The ceiling crawlers
//
// Then he wanders down the wall until it reaches a wall and turns around.
// Shoot at equal intervals on the floor
// Hat Speed == Value2 and ProjektilDelay == Value1
// --------------------------------------------------------------------------------------

#include "Gegner_KrabblerOben.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerKrabblerOben::GegnerKrabblerOben(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 75;
    Value1 = Wert1;
    Value2 = Wert2;
    xSpeed = static_cast<float>(Value2);
    BlickRichtung = DirectionEnum::LINKS;
    ShotDelay = static_cast<float>(Value1);
    AnimSpeed = 0.5f;
    AnimStart = 0;
    AnimEnde = 9;
    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic

void GegnerKrabblerOben::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;
    SimpleAnimation();

    // Turn over on the side wall
    if (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND) {
        xSpeed = static_cast<float>(Value2);
        BlickRichtung = DirectionEnum::RECHTS;
    }

    if (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND) {
        xSpeed = static_cast<float>(-Value2);
        BlickRichtung = DirectionEnum::LINKS;
    }

    // Delay projectile delay
    ShotDelay -= Timer.sync(1.0f);

    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Crawler crawls along the ceiling
        {
            // Fire now?
            if (ShotDelay <= 0.0f) {
                ShotDelay = static_cast<float>(Value1);
                Handlung = GEGNER::SCHIESSEN;
                Projectiles.PushProjectile(xPos + 24.0f, yPos + 48.0f, KRABBLERLASER1);
                PartikelSystem.PushPartikel(xPos - 1.0f, yPos + 44.0f, LASERFLAME);
                SoundManager.PlayWave3D(static_cast<int>(xPos + 25.0f),
                                        static_cast<int>(yPos + 37.0f), 44100, SOUND::LASERSHOT);
                AnimPhase = 10;
                AnimEnde = 14;
                AnimStart = 0;
                AnimSpeed = 0.75f;
            }
        } break;

        case GEGNER::SCHIESSEN: {
            // Finished with shooting?
            if (AnimPhase == AnimStart) {
                AnimEnde = 9;
                AnimPhase = 0;
                AnimSpeed = 0.5f;
                Handlung = GEGNER::LAUFEN;
            }
        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// Ceiling Krabbler Explodes
// --------------------------------------------------------------------------------------

void GegnerKrabblerOben::GegnerExplode() {
    // Explosion
    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 15.0f + static_cast<float>(GetRandom(20)),
                                    yPos - 15.0f + static_cast<float>(GetRandom(40)), EXPLOSION_MEDIUM3);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 300;
}
