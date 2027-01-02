// --------------------------------------------------------------------------------------
// The jellyfish
//
// Sloshes under water and swims towards the player ;
// --------------------------------------------------------------------------------------

#include "Gegner_Qualle.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerQualle::GegnerQualle(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::SPRINGEN;
    HitSound = 1;
    Energy = 35;
    Value1 = Wert1;
    Value2 = Wert2;

    AnimSpeed = static_cast<float>(8 + GetRandom(3)) / 10.0f;
    AnimPhase = 1;
    AnimStart = 0;
    AnimEnde = 16;
    ChangeLight = Light;
    Destroyable = true;
    ySpeed = -7.0f;
    yAcc = 0.6f;
    ShotDelay = 1.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerQualle::DoKI() {
    if (AnimPhase != AnimStart)
        SimpleAnimation();

    // Update the current action
    switch (Handlung) {
        case GEGNER::SPRINGEN:  // Rejected upwards for swimming
        {
            // Speed limitation
            if (ySpeed > 0.0f)
                yAcc = 0.25f;

            if (ySpeed > 7.0f)
                yAcc = 0.0f;

            if (AnimPhase == AnimStart)  // Has the animation finished?
            {
                // Then it drops.
                AnimPhase = 16;
                AnimStart = 16;
                AnimEnde = 17;
                AnimSpeed = 4.0f;
                Handlung = GEGNER::LAUFEN;
            }
        } break;

        case GEGNER::LAUFEN:  // The jellyfish is falling
        {
            if (pAim->InLiquid == true && yPos - 20 > pAim->ypos) {
                // Creating bubbles
                PartikelSystem.PushPartikel(xPos + 20, yPos + 30, BUBBLE);

                // Moving to the right/left
                if (xPos < pAim->xpos)
                    xSpeed = 1.2f;
                else
                    xSpeed = -1.2f;

                AnimPhase = 0;
                AnimEnde = 16;
                AnimSpeed = static_cast<float>(8 + GetRandom(3)) / 10.0f;
                AnimCount = 0.0f;
                ySpeed = -7.0f;
                yAcc = 0.6f;
                Handlung = GEGNER::SPRINGEN;
            } else if ((pAim->InLiquid == false && GetRandom(100) == 0) || blocku & BLOCKWERT_WAND ||
                       blocku & BLOCKWERT_GEGNERWAND) {
                xSpeed = 1.2f;
                if (GetRandom(2) == 0)
                    xSpeed *= -1;

                AnimPhase = 0;
                AnimEnde = 16;
                AnimSpeed = static_cast<float>(8 + GetRandom(3)) / 10.0f;
                AnimCount = 0.0f;
                ySpeed = -7.0f;
                yAcc = 0.6f;
                Handlung = GEGNER::SPRINGEN;
            }
        } break;

        default:
            break;
    }  // switch

    if (!(blocko & BLOCKWERT_LIQUID) && ySpeed < 0.0f) {
        ySpeed = 0.0f;
    }

    if (pAim->InLiquid == true) {
        if (ShotDelay > 0.0f)
            ShotDelay -= Timer.sync(1.0f);
        else {
            ShotDelay = 20.0f + GetRandom(10);
            Projectiles.PushProjectile(xPos + 10.0f, yPos + 10.0f, SUCHSCHUSS);
        }
    }

    // Test whether the player has touched the jellyfish
    TestDamagePlayers(Timer.sync(2.0f));
}

// --------------------------------------------------------------------------------------
// Jellyfish Explodes
// --------------------------------------------------------------------------------------

void GegnerQualle::GegnerExplode() {
    for (int i = 0; i < 5; i++) {
        // Create a few air bubbles
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(45)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(30)), BUBBLE);
    }

    // Blood cloud for this
    PartikelSystem.PushPartikel(xPos + 2.0f,
                                yPos - 5.0f, PIRANHABLUT);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 200;
}
