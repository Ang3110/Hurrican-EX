// --------------------------------------------------------------------------------------
// The tailing bag
//
// Gossiping around and ballooning maggots every now and then
// --------------------------------------------------------------------------------------

#include "Gegner_Schwabbel.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSchwabbel::GegnerSchwabbel(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    HitSound = 1;
    Energy = 300;
    ChangeLight = Light;
    Destroyable = true;
    Value1 = Wert1;
    Value2 = Wert2;
    shotdelay = 5.0f;
    AnimSpeed = 0.3f;
    AnimEnde = 20;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSchwabbel::DoKI() {
    // Less energy -> swabble faster
    //
    AnimSpeed = Energy / 1000.0f + 0.1f;

    // Animate
    if (Handlung == GEGNER::STEHEN)  // Should I be animated at all?
    {
        AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;  // Reset the counter
            AnimPhase++;    // Advance to the next animation frame

            // Grubs off
            //
            if (AnimPhase == 14) {
                shotdelay -= 1.0f;

                if (shotdelay <= 0.0f) {
                    Handlung = GEGNER::SCHIESSEN;
                    shotdelay = 40.0f;
                    AnimCount = 1.0f;
                    SoundManager.PlayWave(100, 128, 13000, SOUND::KOTZEN);
                }
            }

            if (AnimPhase >= AnimEnde)  // Has the animation finished?
                AnimPhase = AnimStart;  // Restart the animation
        }
    }  // Animate

    // Update the current action
    switch (Handlung) {
        case GEGNER::SCHIESSEN: {
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount < 0.0f) {
                AnimCount += 1.0f;

                Gegner.PushGegner(xPos + 16.0f + static_cast<float>(GetRandom(6)),
                                  yPos - 10.0f + static_cast<float>(GetRandom(4)), MADE, 1, 0, false);
            }

            shotdelay -= Timer.sync(1.0f);

            if (shotdelay < 0.0f) {
                shotdelay = static_cast<float>(GetRandom(4) + 6);
                Handlung = GEGNER::STEHEN;
            }
        } break;
    }

    // Touching the player?
    //
    TestDamagePlayers(Timer.sync(2.0f));
}

// --------------------------------------------------------------------------------------
// Whispering Explodes
// --------------------------------------------------------------------------------------

void GegnerSchwabbel::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 11025, SOUND::MADE);
    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION1);

    for (int i = 0; i < 80; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(40)),
                                    yPos - 10.0f + static_cast<float>(GetRandom(60)), MADEBLUT);

    for (int i = 0; i < 30; i++)
        Gegner.PushGegner(xPos + static_cast<float>(GetRandom(40)),
                          yPos - 10.0f + static_cast<float>(GetRandom(60)), MADE, 1, 0, false);

    Player[0].Score += 400;
}
