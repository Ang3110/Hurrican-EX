// --------------------------------------------------------------------------------------
// The Super Mario Plant
//
// Spitting fireballs when the player is nearby
// --------------------------------------------------------------------------------------

#include "Gegner_Pflanze.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerPflanze::GegnerPflanze(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    HitSound = 1;
    Energy = 80;
    AnimPhase = GetRandom(8);
    AnimEnde = 9;
    AnimSpeed = 2.2f - Skill * 0.4f;
    AnimCount = 0.0f;
    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerPflanze::DoKI() {
    // Animate
    //
    AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;  // Reset the counter
        AnimPhase++;    // Advance to the next animation frame

        if (AnimPhase == 14)  // Delivering projectile
        {
            if (BlickRichtung == DirectionEnum::RECHTS)
                Projectiles.PushProjectile(xPos + 84.0f, yPos + 16.0f, PFLANZESHOT, pAim);
            else
                Projectiles.PushProjectile(xPos + 12.0f, yPos + 16.0f, PFLANZESHOT, pAim);
        }

        if (AnimPhase >= AnimEnde)  // Has the animation finished?
        {
            // Fire now?
            //
            if (RunningTutorial == false && (PlayerAbstand() < 300 || GetRandom(2) == 0)) {
                Handlung = GEGNER::SCHIESSEN;
                AnimEnde = 17;
                AnimSpeed = 2.2f - Skill * 0.4f;
                AnimPhase = 9;
            }

            // Or normal tapping
            //
            else {
                Handlung = GEGNER::LAUFEN;
                AnimEnde = 8;
                AnimSpeed = 1.8f;
                AnimPhase = 0;
            }
        }
    }

    // Towards the player
    //
    if (pAim->xpos + 35 < xPos + 55)
        BlickRichtung = DirectionEnum::LINKS;
    else
        BlickRichtung = DirectionEnum::RECHTS;
#if 0
    switch (Handlung) {
        // Wiggles only
        //
        case GEGNER::LAUFEN:
            break;
    }
#endif
    // Test whether the player has touched the plant
    //
    TestDamagePlayers(Timer.sync(1.5f));
}

// --------------------------------------------------------------------------------------
// The plant exploded
// --------------------------------------------------------------------------------------

void GegnerPflanze::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(50)),
                                    yPos + static_cast<float>(GetRandom(40)), EXPLOSION_GREEN);

    for (int i = 0; i < 30; i++)
        // Leaves are produced
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(100)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(50)), BLATT);

    Player[0].Score += 300;
}
