// --------------------------------------------------------------------------------------
// The Giant Steel Fist - Intermediate Boss
//
// flies above the player and tries to crush it flies up from the screen every now and then and thunders
// down on the Hurrican
// --------------------------------------------------------------------------------------

#include "Boss_Stahlfaust.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerStahlfaust::GegnerStahlfaust(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::NOTVISIBLE;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 4000;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = 0;
    ChangeLight = Light;
    AnimCount = 70.0f;  // Counter for Special Action
    Destroyable = true;
    TestBlock = false;
    SmokeDelay = 0.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerStahlfaust::DoKI() {
    const auto arena = TileEngine.HorizontalPlayfieldAt(static_cast<float>(Value1), true);
    // Draw the health bar
    if (Handlung != GEGNER::INIT && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(4000, Energy);

    // Center level detail on the fist as soon as it becomes visible
    if (Active == true && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        TileEngine.ScrollBossArena(static_cast<float>(Value1), static_cast<float>(Value2));  // Center Level on the Fist
        yPos -= 300;                                   // and put fist out of the screen
        Handlung = GEGNER::INIT;

        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
    }

    // The miniboss flashes for less time than regular enemies
    if (DamageTaken > 0.0f)
        DamageTaken -= Timer.sync(100.0f);  // Fade the red damage flash
    else
        DamageTaken = 0.0f;  // or clear it completely

    // Already badly hit? then the fist smokes =
    if (Energy < 2000 && GetRandom(2) == 0)
        PartikelSystem.PushPartikel(xPos + GetRandom(200) + 20, yPos + GetRandom(200) + 60, SMOKE);

    // Does the fist run out of energy? Then it explodes
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN) {
        Handlung = GEGNER::EXPLODIEREN;
        xSpeed = 0.0f;
        ySpeed = 0.0f;
        xAcc = 0.0f;
        yAcc = 0.0f;
        AnimCount = 50.0f;
        SmokeDelay = 1.0f;

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);
    }

    // Update the current action
    switch (Handlung) {
        case GEGNER::INIT:  // Wait for the camera to center on the arena
        {
            if (TileEngine.Zustand == TileStateEnum::LOCKED) {
                // Start the miniboss theme if it is not already playing
                // DKS - Added function SongIsPlaying() to SoundManagerClass:
                if (!SoundManager.SongIsPlaying(MUSIC::BOSS))
                    SoundManager.PlaySong(MUSIC::BOSS, false);

                // Bring the boss into view
                Handlung = GEGNER::EINFLIEGEN2;
            }
        } break;

        case GEGNER::EINFLIEGEN2:  // Enemy is flown THE FIRST time into the screen
        {
            Energy = 4000;
            DamageTaken = 0.0f;

            yPos += Timer.sync(8.0f);           // Move the fist down
            if (yPos >= TileEngine.ScrolltoY)  // Far enough down?
            {
                Handlung = GEGNER::LAUFEN;
                xAcc = -8.0f;
            }
        } break;

        case GEGNER::EINFLIEGEN:  // Fly into view
        {
            yPos += Timer.sync(8.0f);           // Move the fist down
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
            xSpeed = std::clamp(xSpeed, -18.0f, 18.0f);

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
                AnimCount = 70.0f;  // Planning the next special action
                Handlung = GEGNER::SPRINGEN;
                xAcc = 0.0f;
                xSpeed = 0.0f;
                ySpeed = -5.0f;
                yAcc = -5.0f;
            }

        } break;

        // fist crushes the hurri
        case GEGNER::CRUSHEN: {
            blocku = TileEngine.BlockUnten(xPos, yPos, xPos, yPos, GegnerRect[GegnerArt]);

            // Crashed to the floor?
            if (blocku & BLOCKWERT_WAND) {
                // Play the sound
                SoundManager.PlayWave(100, 128, 6000, SOUND::EXPLOSION1);
                SoundManager.PlayWave(100, 128, 6000, SOUND::LANDEN);

                // Creating smoke on the ground
                for (int i = 0; i < 25; i++)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(200)),
                                                yPos + static_cast<float>(GegnerRect[GegnerArt].bottom - 20), SMOKE);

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
            // Turning back on top?
            if (yPos <= TileEngine.ScrolltoY - 280.0f) {
                Handlung = GEGNER::FALLEN;
                AnimPhase = 1;
                yAcc = 0;
                ySpeed = 50.0f;
                xPos = pAim->xpos - 110;
            }
        } break;

        // fist falls on the Hurrican and then flies back upstairs
        case GEGNER::FALLEN: {
            blocku = TileEngine.BlockUnten(xPos, yPos, xPos, yPos, GegnerRect[GegnerArt]);

            // Crashed to the floor?
            if (blocku & BLOCKWERT_WAND) {
                // Play the sound
                SoundManager.PlayWave(100, 128, 6000, SOUND::EXPLOSION1);
                SoundManager.PlayWave(100, 128, 6000, SOUND::LANDEN);

                // Creating smoke on the ground
                for (int i = 0; i < 25; i++)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(180) + 30),
                                                yPos + static_cast<float>(GegnerRect[GegnerArt].bottom - 20),
                                                SMOKE);

                // Reset acceleration and speed to fly high
                yAcc = -0.5f;
                ySpeed = 0.0f;

                // Shake the camera
                ShakeAtCenter(5);

                Handlung = GEGNER::STEHEN;

                // Players also wounded as a wheel
                for (int i = 0; i < NUMPLAYERS; i++)
                    if (SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], Player[i].xpos, Player[i].ypos,
                                        Player[i].CollideRect))
                        Player[i].DamagePlayer(100.0f, true);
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
            AnimCount -= Timer.sync(1.0f);
            SmokeDelay -= Timer.sync(1.0f);

            Energy = 100.0f;

            if (SmokeDelay < 0.0f) {
                SmokeDelay = 1.0f;

                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(200)),
                                            yPos + 20.0f + static_cast<float>(GetRandom(200)), EXPLOSION_MEDIUM2);
                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

                if (GetRandom(8) == 0)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(200)),
                                                yPos + 20.0f + static_cast<float>(GetRandom(200)), EXPLOSION_BIG);

                if (GetRandom(20) == 0)
                    PartikelSystem.PushPartikel(xPos + 60.0f + static_cast<float>(GetRandom(100)),
                                                yPos + 60.0f + static_cast<float>(GetRandom(100)), SPLITTER);
            }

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
// Steel Fist Explodes
// --------------------------------------------------------------------------------------

void GegnerStahlfaust::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);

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

    for (int i = 0; i < 60; i++)
        // PartikelSystem.PushPartikel(xPos + 20 + rand()%100,
        //                              yPos + 40 + rand()%100, SPIDERSPLITTER2);
        PartikelSystem.PushPartikel(xPos + 20.0f + static_cast<float>(GetRandom(100)),
                                    yPos + 40.0f + static_cast<float>(GetRandom(100)), SPIDERSPLITTER);

    for (int p = 0; p < NUMPLAYERS; p++)
        Player[p].PlayFeedback(FFE_BIGRUMBLE);

    ShakeAtCenter(4);

    Player[0].Score += 5000;

    ScrolltoPlayeAfterBoss();
}
