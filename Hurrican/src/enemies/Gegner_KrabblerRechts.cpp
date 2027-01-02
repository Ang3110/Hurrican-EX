// --------------------------------------------------------------------------------------
// The wall crawler on the right
//
// Then he wanders down the wall until he reaches a wall and turns around.
// Shoot at equal distances to the side
// Hat Speed == Value2 and ProjektilDelay == Value1
// --------------------------------------------------------------------------------------

#include "Gegner_KrabblerRechts.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerKrabblerRechts::GegnerKrabblerRechts(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 75;
    Value1 = Wert1;
    Value2 = Wert2;
    ySpeed = static_cast<float>(Value2);
    BlickRichtung = DirectionEnum::RECHTS;
    ShotDelay = static_cast<float>(Value1);
    AnimSpeed = 0.5f;
    AnimStart = 0;
    AnimEnde = 9;
    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerKrabblerRechts::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;

    SimpleAnimation();

    // On the ceiling or floor
    if (blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND)
        ySpeed = static_cast<float>(Value2);

    if (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND)
        ySpeed = static_cast<float>(-Value2);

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
                Projectiles.PushProjectile(xPos - 24.0f, yPos + 23.0f, KRABBLERLASER3);
                PartikelSystem.PushPartikel(xPos - 12.0f, yPos + 3.0f, LASERFLAME);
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
// WandKrabbler Explodes
// --------------------------------------------------------------------------------------

void GegnerKrabblerRechts::GegnerExplode() {
    // Explosion
    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 15.0f + static_cast<float>(GetRandom(20)),
                                    yPos - 15.0f + static_cast<float>(GetRandom(40)), EXPLOSION_MEDIUM3);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 300;
}
