// --------------------------------------------------------------------------------------
// T.R. Schmidt's enemy orgy in the Cave Level
//
// Enemy crowds hop in from the side
// --------------------------------------------------------------------------------------

#include "Boss_SchmidtOrgie.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSchmidtOrgie::GegnerSchmidtOrgie(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::VERFOLGEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 4500;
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

void GegnerSchmidtOrgie::DoKI() {
    // Lens effect filament
    if (Handlung != GEGNER::EXPLODIEREN) {
        if (ShadowAlpha > 0.0f)
            ShadowAlpha -= Timer.sync(5.0f);
        else
            ShadowAlpha = 0.0f;
    } else {
        if (ShadowAlpha < 255.0f)
            ShadowAlpha += Timer.sync(5.0f);
        else
            ShadowAlpha = 255.0f;
    }

    // Draw the health bar
    if (Handlung != GEGNER::INIT && Handlung != GEGNER::VERFOLGEN && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(4500, Energy);

    // Activate the boss and start the music
    //
    if (Active == true && Handlung != GEGNER::VERFOLGEN && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        TileEngine.ScrollBossArena(static_cast<float>(Value1), static_cast<float>(Value2),
                                   TileStateEnum::SCROLLTOLOCK);

        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
        Gegner.PushGegner(xPos, yPos - 40, EXTRAS, 10, 0, false);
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
            ActionCounter -= Timer.sync(1.5f);

            // Keep the original entry offsets relative to the visible edges.
            const auto arena = TileEngine.HorizontalPlayfieldAt(static_cast<float>(Value1), true);
            const float x = GetRandom(2) == 0 ? arena.left - 40.0f : arena.right - 20.0f;

            if (ActionCounter <= 0.0f) {
                ActionCounter = 1.2f + Energy / 600.0f;

                // Choose enemies by chance and spawn
                //
                int spawn = GetRandom(2);

                if (spawn == 0)
                    Gegner.PushGegner(x, static_cast<float>(Value2 + 50 + GetRandom(200)), FLEDERMAUS, 0, 1, false);

                if (spawn == 1)
                    Gegner.PushGegner(x, static_cast<float>(Value2 + 200 + GetRandom(50)), SCHLEIMBOLLER, 24, 0,
                                      false);

                Energy -= 10;

                // Every now and then, a pair of eyes.
                //
                if (static_cast<int>(Energy) % 1000 == 0) {
                    Gegner.PushGegner(arena.left - 20.0f, static_cast<float>(Value2 + 130), AUGE, GetRandom(10), 0, false);
                    Gegner.PushGegner(arena.right - 20.0f, static_cast<float>(Value2 + 200), AUGE, GetRandom(10), 0, false);
                }

                // or a spiked ball, a firewalker or a large slimeboller;
                //
                if (static_cast<int>(Energy) % 500 == 0) {
                    int const j = GetRandom(3);

                    switch (j) {
                        case 0:
                            Gegner.PushGegner(x,
                                              static_cast<float>(Value2) + 100.0f, STACHELBEERE, 0, 0, false);
                            break;

                        case 1:
                            Gegner.PushGegner(x,
                                              static_cast<float>(Value2) + 100.0f, SCHLEIMBOLLER, 46, 0, false);
                            break;

                        case 2:
                            Gegner.PushGegner(x,
                                              static_cast<float>(Value2) + 250.0f, FIESERWALKER2, 0, 0, false);
                            break;
                    }
                }
            }
        } break;

        // wait until the player has touched the enemy, and then activate
        //
        case GEGNER::VERFOLGEN: {
            if (PlayerAbstand() < 600 && pAim->xpos + 80 > xPos)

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
// SchmidtOrgie Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerSchmidtOrgie::GegnerExplode() {
    // Extra life
    Gegner.PushGegner(xPos, yPos - 250, ONEUP, 10, 0, false);

    ScrolltoPlayeAfterBoss();
}
