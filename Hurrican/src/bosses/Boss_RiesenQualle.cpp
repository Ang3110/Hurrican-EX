// --------------------------------------------------------------------------------------
// The Great Jellyfish
//
// Swabbing underwater towards the player
// --------------------------------------------------------------------------------------

#include "Boss_RiesenQualle.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerRiesenQualle::GegnerRiesenQualle(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    AnimStart = 0;
    AnimEnde = 6;
    AnimSpeed = 2.0f;
    BlickRichtung = DirectionEnum::LINKS;
    xSpeed = 0.0f;
    ySpeed = -8.0f;
    yAcc = 0.4f;
    Energy = 3000;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerRiesenQualle::DoKI() {
    // Animate
    AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;             // Reset the counter
        AnimPhase++;               // Advance to the next animation frame
        if (AnimPhase > AnimEnde)  // Has the animation finished?
            AnimPhase = AnimStart;
    }

    // Update the current action
    switch (Handlung) {
        case GEGNER::SPRINGEN:  // Rejected upwards for swimming
        {
            // Speed limitation
            if (ySpeed > 0.0f)
                yAcc = 0.25f;

            if (ySpeed > 8.0f)
                yAcc = 0.0f;

            if (AnimPhase >= AnimEnde)  // Has the animation finished?
            {
                // Then it drops.
                AnimPhase = 0;
                AnimEnde = 0;
                AnimStart = 0;
                Handlung = GEGNER::LAUFEN;
            }
        } break;

        case GEGNER::FALLEN: {
            if (PlayerAbstand() < 200)  // Pursue players?
            {
                AnimPhase = 0;
                Handlung = GEGNER::LAUFEN;
                yAcc = 0.0f;
            }
        } break;

        case GEGNER::LAUFEN:  // The jellyfish is falling
        {
            // Remove upwards
            if (yPos - 20.0f > pAim->ypos || blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND) {
                // Creating bubbles
                PartikelSystem.PushPartikel(xPos + 20.0f, yPos + 30.0f, BUBBLE);

                // Moving to the right/left
                if (xPos < pAim->xpos)
                    xSpeed = 1.0f;
                else
                    xSpeed = -1.0f;

                AnimPhase = 1;
                AnimEnde = 6;
                AnimCount = 0.0f;
                ySpeed = -8.0f;
                yAcc = 0.4f;
                Handlung = GEGNER::SPRINGEN;
            }
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the jellyfish
    TestDamagePlayers(Timer.sync(5.0f));
}

// --------------------------------------------------------------------------------------
// Giant jellyfish exploded
// --------------------------------------------------------------------------------------

void GegnerRiesenQualle::GegnerExplode() {
    // Creating shreds
    for (int i = 0; i < 8; i++)
        PartikelSystem.PushPartikel(xPos + 64.0f + static_cast<float>(GetRandom(64)),
                                    yPos + 64.0f + static_cast<float>(GetRandom(64)), PIRANHATEILE2);

    // and n more air bubbles.
    for (int i = 0; i < 100; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(256)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(210)), BUBBLE);

    // Blood clouds for this
    for (int i = 0; i < 70; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(256)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(210)), PIRANHABLUT);

    // SoundManager.PlayWave(100, 128, -SDL_rand(2000)+11025, SOUND::EXPLOSION1);	// Play the sound

    Player[0].Score += 4000;
}
