// --------------------------------------------------------------------------------------
// The Wuxe spider rush at SpiderLevel
//
// Spiders crawling from the ceiling
// --------------------------------------------------------------------------------------

#include "Boss_WuxeSpinnen.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerWuxeSpinnen::GegnerWuxeSpinnen(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::VERFOLGEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 2000;
    ChangeLight = Light;
    Destroyable = false;
    Value1 = Wert1;
    Value2 = Wert2;
    ActionCounter = 1.0f;
    DontMove = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerWuxeSpinnen::DoKI() {
    // Draw the health bar
    if (Handlung != GEGNER::INIT && Handlung != GEGNER::VERFOLGEN && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(2000, Energy);

    // Activate the boss and start the music
    //
    if (Active == true && Handlung != GEGNER::VERFOLGEN && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        TileEngine.ScrollLevel(static_cast<float>(Value1), static_cast<float>(Value2),
                               TileStateEnum::SCROLLTOLOCK);  // Center the camera on the boss

        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
        Gegner.PushGegner(xPos, yPos - 40.0f, EXTRAS, 10, 0, false);
    }

    // Trigger the explosion when the boss runs out of health
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN) {
        Handlung = GEGNER::EXPLODIEREN;

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);
    }

    // Update the current action
    switch (Handlung) {
        case GEGNER::INIT:  // Wait for the camera to center on the arena
        {
            if (TileEngine.Zustand == TileStateEnum::LOCKED) {
                // Start the miniboss theme if it is not already playing
                //
                // DKS - Added function SongIsPlaying() to SoundManagerClass:
                if (!SoundManager.SongIsPlaying(MUSIC::BOSS)) {
                    SoundManager.PlaySong(MUSIC::BOSS, false);

                    // Bring the boss into view
                    //
                    Handlung = GEGNER::STEHEN;
                }
            }
        } break;

        case GEGNER::STEHEN: {
            // ActionCounter Counting Down at Zero Enemy Spawn
            ActionCounter -= Timer.sync(0.8f);

            if (ActionCounter <= 0.0f) {
                ActionCounter = 1.5f + Energy / 500.0f;

                // and spawns
                //
                if (Energy > 500.0f) {
                    Gegner.PushGegner(static_cast<float>(Value1 + GetRandom(520)),
                                      static_cast<float>(Value2 - 100), MITTELSPINNE, 0, 1, false);
                }

                Energy -= 20.0f;

                // Every now and then, a pair of eyes.
                //
                if (static_cast<int>(Energy) % 1000 == 0) {
                    for (int i = 0; i < 2; i++) {
                        Gegner.PushGegner(static_cast<float>(Value1 - 20),
                                          static_cast<float>(Value2 + i * 60 + 150), AUGE, GetRandom(10), 0,
                                          false);
                        Gegner.PushGegner(static_cast<float>(Value1 + 620),
                                          static_cast<float>(Value2 + i * 60 + 180), AUGE, GetRandom(10), 0,
                                          false);
                    }
                }

                // or AutoFire ;
                //
                if (static_cast<int>(Energy + 500.0f) % 600 == 0) {
                    Gegner.PushGegner(xPos, yPos - 40.0f, EXTRAS, 10, 0, false);
                }
            }
        } break;

        // wait until the player has touched the enemy, and then activate
        //
        case GEGNER::VERFOLGEN: {
            if (PlayerAbstand() < 400)
                Handlung = GEGNER::INIT;

        } break;

        case GEGNER::EXPLODIEREN: {
            Energy = 0.0f;
        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// Wuxe Spiders Explode (Don't)
// --------------------------------------------------------------------------------------

void GegnerWuxeSpinnen::GegnerExplode() {
    // Extra life
    Gegner.PushGegner(xPos, yPos - 250.0f, ONEUP, 10, 0, false);

    ScrolltoPlayeAfterBoss();
}
