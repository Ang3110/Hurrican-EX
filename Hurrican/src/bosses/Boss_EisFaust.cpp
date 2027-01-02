// --------------------------------------------------------------------------------------
// The huge steel fist (in the ice level) - miniboss
//
// flies over the player and tries to crush it flies up from the screen every now and then, thundering down
// at the Hurrican whizzing left-to-right across the screen, dropping icicles
// --------------------------------------------------------------------------------------

#include "Boss_EisFaust.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerEisFaust::GegnerEisFaust(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::NOTVISIBLE;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 7000;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = 0;
    ChangeLight = Light;
    AnimCount = 50.0f;  // Counter for Special Action
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerEisFaust::DoKI() {
    const auto arena = TileEngine.HorizontalPlayfieldAt(static_cast<float>(Value1), true);
    // Draw the health bar
    if (Handlung != GEGNER::NOTVISIBLE && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(7000, Energy);

    // Center level detail on the fist as soon as it becomes visible
    if (Active == true && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        TileEngine.ScrollBossArena(static_cast<float>(Value1), static_cast<float>(Value2));  // Center Level on the Fist
        yPos -= 300;                                   // and put fist out of the screen

        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
    }

    // The miniboss flashes for less time than regular enemies
    if (DamageTaken > 0.0f)
        DamageTaken -= Timer.sync(100.0f);  // Fade the red damage flash
    else
        DamageTaken = 0.0f;  // or clear it completely

    // Already badly hit? then the fist smokes =
    if (Energy < 2000 && GetRandom(2) == 0)
        PartikelSystem.PushPartikel(xPos + 20.0f + static_cast<float>(GetRandom(200)),
                                    yPos + 60.0f + static_cast<float>(GetRandom(200)), SMOKE);

    // Does the fist run out of energy? Then it explodes
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN) {
        Handlung = GEGNER::EXPLODIEREN;
        xSpeed = 0.0f;
        ySpeed = 0.0f;
        xAcc = 0.0f;
        yAcc = 0.0f;
        AnimCount = 50.0f;

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);
    }

    // Update the current action
    switch (Handlung) {
        case GEGNER::NOTVISIBLE:  // Wait for the camera to center on the arena
        {
            if (TileEngine.Zustand == TileStateEnum::LOCKED) {
                // Start the miniboss theme if it is not already playing
                // DKS - Added function SongIsPlaying() to SoundManagerClass:
                if (!SoundManager.SongIsPlaying(MUSIC::BOSS))
                    SoundManager.PlaySong(MUSIC::BOSS, false);

                // Bring the boss into view
                Handlung = GEGNER::EINFLIEGEN;
            }
        } break;

        case GEGNER::EINFLIEGEN2:  // Enemy is flown THE FIRST time into the screen
        {
            Energy = 7000;
            DamageTaken = 0.0f;

            yPos += Timer.sync(8.0f);          // Move the fist down
            if (yPos >= TileEngine.ScrolltoY)  // Far enough down?
            {
                Handlung = GEGNER::LAUFEN;
                xAcc = -8.0f;
            }
        } break;

        case GEGNER::EINFLIEGEN:  // Fly into view
        {
            yPos += Timer.sync(8.0f);          // Move the fist down
            if (yPos >= TileEngine.ScrolltoY)  // Far enough down?
            {
                Handlung = GEGNER::LAUFEN;
                xAcc = -8.0f;
            }
        } break;

        case GEGNER::LAUFEN:  // hovering over the player and possibly whizzing down
        {
            AnimCount -= Timer.getSpeedFactor();

            // To the right of the player or too close to the right?
            if (pAim->xpos + pAim->CollideRect.right < xPos || xPos > arena.right - 160.0f)
                xAcc = -8.0f;  // Then fly to the left

            // To the left of the player or too close to the left?
            if (pAim->xpos > xPos + GegnerRect[GegnerArt].right || xPos < arena.left - 90.0f)
                xAcc = 8.0f;  // Then fly to the right

            // Speed will not be too high
            if (xSpeed < -18.0f)
                xSpeed = -18.0f;
            if (xSpeed > 18.0f)
                xSpeed = 18.0f;

            // Players under the fist? Then crush
            if (pAim->xpos < xPos + GegnerRect[GegnerArt].right - 115 &&
                pAim->xpos + pAim->CollideRect.right > xPos + 155 && GetRandom(2) == 0) {
                Handlung = GEGNER::CRUSHEN;
                ySpeed = 0.0f;
                yAcc = 10.0f;
                xSpeed = 0.0f;
                xAcc = 0.0f;
            }

            // fist special action and fly out of the top?
            if (AnimCount <= 0.0f) {
                AnimCount = 50.0f;  // Planning the next special action
                Handlung = GEGNER::SPRINGEN;
                xAcc = 0.0f;
                xSpeed = 0.0f;
                ySpeed = -5.0f;
                yAcc = -5.0f;
            }

        } break;

        // fist crushes the hurri
        case GEGNER::CRUSHEN: {
            // Crashed to the floor?
            if (blocku & BLOCKWERT_WAND) {
                // Play the sound
                SoundManager.PlayWave(100, 128, 6000, SOUND::EXPLOSION1);
                SoundManager.PlayWave(100, 128, 6000, SOUND::LANDEN);

                // Creating snow on the ground
                for (int i = 0; i < 80; i++)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(200)),
                                                yPos + static_cast<float>(GegnerRect[GegnerArt].bottom - 40 + GetRandom(20)),
                                                WATERFLUSH2);

                // Reset acceleration and speed to fly high
                yAcc = -1.5f;
                ySpeed = 0.0f;

                // Shake the camera
                ShakeAtCenter(2.5);

                Handlung = GEGNER::CRUSHENERHOLEN;
            }
        } break;

        // fist flies back up after crushing
        case GEGNER::CRUSHENERHOLEN: {
            // After flying up again at the top?
            if (ySpeed < 0.0f && yPos <= TileEngine.ScrolltoY) {
                Handlung = GEGNER::LAUFEN;
                ySpeed = 0.0f;
                yAcc = 0.0f;
                yPos = TileEngine.ScrolltoY;
                xAcc = -8.0f;
            }
        } break;

        // The fist exits at the top
        case GEGNER::SPRINGEN: {
            // Upside reverse make new action?
            if (yPos <= TileEngine.ScrolltoY - 280.0f) {
                if (GetRandom(2) == 0) {
                    Handlung = GEGNER::FALLEN;
                    AnimPhase = 1;
                    yAcc = 0;
                    ySpeed = 50.0f;
                    xPos = pAim->xpos - 110;
                } else {
                    Handlung = GEGNER::BOMBARDIEREN;

                    xPos = arena.left - 250.0f;
                    yPos = static_cast<float>(Value2) - 200.0f;
                    yAcc = 0;
                    ySpeed = 10.0f;
                    yAcc = -0.4f;
                    xSpeed = 20.0f;
                    AnimCount = 8.0f;
                }
            }
        } break;

        // fist flies from right to left, throwing icicles
        case GEGNER::BOMBARDIEREN: {
            if (xSpeed > 0.0f)
                BlickRichtung = DirectionEnum::RECHTS;
            else
                BlickRichtung = DirectionEnum::LINKS;

            AnimCount -= Timer.sync(1.0f);

            while (AnimCount <= 0.0f) {
                AnimCount += 4.0f;

                if (xPos + 100.0f > arena.left && xPos + 100.0f < arena.right - 20.0f &&
                    yPos + 220.0f > TileEngine.YOffset && yPos + 220.0f < TileEngine.YOffset + 440.0f)
                    Gegner.PushGegner(xPos + 100.0f, yPos + 220.0f, EISZAPFEN, 1, 0, false);
            }

            if (xSpeed > 0.0f && xPos > arena.right + 30.0f) {
                xSpeed = -20.0f;
                ySpeed = 10.0f;
                yPos = static_cast<float>(Value2) - 100.0f;
            }

            if (xSpeed < 0.0f && xPos < arena.left - 300.0f) {
                xSpeed = 0.0f;
                AnimCount = 50.0f;

                AnimPhase = 0;  // Fist from the side again
                Handlung = GEGNER::EINFLIEGEN;
                xSpeed = 0.0f;
                xAcc = 0.0f;
                ySpeed = 0.0f;
                yAcc = 0.0f;
                yPos = TileEngine.ScrolltoY - 400.0f;
                xPos = arena.center() - 120.0f;
            }

        } break;

        // fist falls on the Hurrican and then flies back upstairs
        case GEGNER::FALLEN: {
            // Crashed to the floor?
            if (blocku & BLOCKWERT_WAND) {
                // Play the sound
                SoundManager.PlayWave(100, 128, 6000, SOUND::EXPLOSION1);
                SoundManager.PlayWave(100, 128, 6000, SOUND::LANDEN);

                // Creating snow on the ground
                for (int i = 0; i < 80; i++)
                    PartikelSystem.PushPartikel(xPos + 30.0f + static_cast<float>(GetRandom(180)),
                                                yPos + static_cast<float>(GegnerRect[GegnerArt].bottom - 40 + GetRandom(20)),
                                                                          WATERFLUSH2);

                // Reset acceleration and speed to fly high
                yAcc = -0.5f;
                ySpeed = 0.0f;

                // Shake the camera
                ShakeAtCenter(5);

                Handlung = GEGNER::STEHEN;
            }
        } break;

        // fist flies back upstairs after crushing
        case GEGNER::STEHEN: {
            // After flying up again at the top?
            if (yPos <= TileEngine.ScrolltoY - 280.0f) {
                AnimPhase = 0;  // Fist from the side again
                Handlung = GEGNER::EINFLIEGEN;
                ySpeed = 0.0f;
                yAcc = 0.0f;
                yPos = TileEngine.ScrolltoY - 250.0f;
            }
        } break;

        // fist flies into the air
        case GEGNER::EXPLODIEREN: {
            AnimCount -= Timer.getSpeedFactor();

            Energy = 100.0f;

            if (GetRandom(5) == 0) {
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(200)),
                                            yPos + 20.0f + static_cast<float>(GetRandom(200)), EXPLOSION_MEDIUM2);
                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
            }

            if (GetRandom(8) == 0)
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(200)),
                                            yPos + 20.0f + static_cast<float>(GetRandom(200)), EXPLOSION_BIG);

            if (GetRandom(20) == 0)
                PartikelSystem.PushPartikel(xPos + 60.0f + static_cast<float>(GetRandom(100)),
                                            yPos + 60.0f + static_cast<float>(GetRandom(100)), SPLITTER);

            // Finished exploding? Then it's completely disassembled.
            if (AnimCount <= 0.0f)
                Energy = 0.0f;
        } break;

        default:
            break;
    }  // switch

    // Did the fist hit the Hurrican?
    if (Handlung != GEGNER::EXPLODIEREN)
        TestDamagePlayers(Timer.sync(5.0f));
}

// --------------------------------------------------------------------------------------
// The ice fist explodes
// --------------------------------------------------------------------------------------

void GegnerEisFaust::GegnerExplode() {
    // Shards
    for (int i = 0; i < 20; i++)
        PartikelSystem.PushPartikel(xPos + 60.0f + static_cast<float>(GetRandom(60)),
                                    yPos + 80.0f + static_cast<float>(GetRandom(40)), SPLITTER);

    // DKS - In the course of optimizing PartikelsystemClass, I discovered that
    //      SPIDERSPLITTER2 was not handled in CreatePartikel(), and that
    //      the SPIDERSPLITTER2 particles here were never being seen in the
    //      original code. When this was corrected and they were visible, they
    //      remained stationary in position since their acceleration variables
    //      were never being initialized. Since here and Boss_EisFaust.cpp are
    //      the only places SPIDERSPLITTER2 particles were ever being created,
    //      and since 50% of SPIDERSPLITTER particles become SPIDERSPLITTER2
    //      artwork, I've replaced SPIDERSPLITTER2 here with SPIDERSPLITTER:
    for (int i = 0; i < 60; i++) {
        // PartikelSystem.PushPartikel(xPos + 20 + rand()%100,
        //                              yPos + 40 + rand()%100, SPIDERSPLITTER2);
        PartikelSystem.PushPartikel(xPos + 20.0f + static_cast<float>(GetRandom(100)),
                                    yPos + 40.0f + static_cast<float>(GetRandom(100)), SPIDERSPLITTER);

        PartikelSystem.PushPartikel(xPos + 60.0f + static_cast<float>(GetRandom(60)),
                                    yPos + 80.0f + static_cast<float>(GetRandom(40)), WATERFLUSH2);
    }

    Player[0].Score += 5000;

    ScrolltoPlayeAfterBoss();
}
