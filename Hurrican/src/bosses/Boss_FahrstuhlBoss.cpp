// --------------------------------------------------------------------------------------
// The elevator boss
//
// comes in from above and balloons with two moving cannons and a huge large laser running on a rail
// --------------------------------------------------------------------------------------

#include "Boss_FahrstuhlBoss.hpp"
#include "Partikelsystem.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFahrstuhlBoss::GegnerFahrstuhlBoss(int Wert1, int Wert2, bool Light) :
    ShotDelay(5.0f),
    TempY(800.0f),
    x1(140),
    y1(160),
    x2(25),
    y2(80),
    x3(340),
    dx1(0.0f),
    dx2(0.0f),
    CanonAnim(0.0f),
    Activated(false)
{
    Handlung = GEGNER::NOTVISIBLE;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 6000;
    ChangeLight = Light;
    Destroyable = true;
    OwnDraw = true;

    yPos = 0.0f;

    // Additional graphics for loading the cannon and head
    Head.LoadImage("fahrstuhlboss_head.png", 140, 186, 140, 186, 1, 1);
    Canon.LoadImage("fahrstuhlboss_canon.png", 177, 240, 59, 120, 3, 2);
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerFahrstuhlBoss::DoDraw() {
    // Render enemies with head and cannons
    //
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset, yPos - TileEngine.YOffset, 0,
                                           0xFFFFFFFF);

    Head.RenderSprite(xPos + x1 - TileEngine.XOffset,
                      yPos + y1 - TileEngine.YOffset, 0xFFFFFFFF);
    Canon.RenderSprite(xPos + x2 - TileEngine.XOffset,
                       yPos + y2 - TileEngine.YOffset, static_cast<int>(CanonAnim),
                       0xFFFFFFFF);
    Canon.RenderSprite(xPos + x3 - TileEngine.XOffset,
                       yPos + y2 - TileEngine.YOffset, 5 - static_cast<int>(CanonAnim),
                       0xFFFFFFFF);

    GegnerRect[FAHRSTUHLBOSS].left = static_cast<int>(x1 + 60.0f);
    GegnerRect[FAHRSTUHLBOSS].right = static_cast<int>(x1 + 60.0f + 25.0f);
    // GegnerRect[FAHRSTUHLBOSS].left   = int (140 + 76);
    // GegnerRect[FAHRSTUHLBOSS].right  = int (140 + 76 + 34);
    GegnerRect[FAHRSTUHLBOSS].top = static_cast<int>(y1 + 46.0f);
    GegnerRect[FAHRSTUHLBOSS].bottom = static_cast<int>(y1 + 46.0f + 34.0f);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFahrstuhlBoss::DoKI() {
    if (x1 < 0)
        x1 = 0;

    // Draw the health bar
    if (Handlung != GEGNER::NOTVISIBLE && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(6000, Energy);

    // Activate the boss and start the music
    if (Active == true && Activated == false) {
        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
        Activated = true;
        Value1 = static_cast<int>(TileEngine.YOffset + 100.0f);
    }

    // The miniboss flashes for less time than regular enemies
    if (DamageTaken > 0.0f)
        DamageTaken -= Timer.sync(50.0f);  // Fade the red damage flash
    else
        DamageTaken = 0.0f;  // or clear it completely

    // Trigger the explosion when the boss runs out of health
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN) {
        Handlung = GEGNER::EXPLODIEREN;
        ShotDelay = 1.0f;
        g_Fahrstuhl_Speed = -1.0f;
        dx1 = 0.0f;
        dx2 = 0.0f;

        // Level again to center players
        //
        const auto &focus = Player[0].Handlung == PlayerActionEnum::TOT ? *pAim : Player[0];
        TileEngine.ScrollLevel(focus.xpos - 300, focus.ypos - 280, TileStateEnum::SCROLLTOPLAYER, 10.0f, 50.0f);

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);
    }

    static float smokecount = 0.0f;

    // Smoking feet on the side
    //
    smokecount -= Timer.sync(1.0f);
    if (smokecount < 0.0f) {
        smokecount = 1.0f;

        PartikelSystem.PushPartikel(xPos- 15.0f + static_cast<float>(GetRandom(10)), yPos, SMOKEBIG);
        PartikelSystem.PushPartikel(xPos- 15.0f + static_cast<float>(GetRandom(10)), yPos + 210.0f, SMOKEBIG);

        PartikelSystem.PushPartikel(xPos + 375.0f + static_cast<float>(GetRandom(10)), yPos, SMOKEBIG);
        PartikelSystem.PushPartikel(xPos + 375.0f + static_cast<float>(GetRandom(10)), yPos + 210.0f, SMOKEBIG);

        // Smoking point with little energy
        if (Energy <= 1500.0f) {
            PartikelSystem.PushPartikel(xPos + x1 + 35.0f + static_cast<float>(GetRandom(20)),
                                        yPos + y1 + static_cast<float>(GetRandom(15)), SMOKEBIG);

            if (GetRandom(10) == 0) {
                PartikelSystem.PushPartikel(xPos + x1 + 50.0f + static_cast<float>(GetRandom(20)),
                                            yPos + y1 + 35.0f + static_cast<float>(GetRandom(15)), LASERFLAME);
            }
        }
    }

    // Moving cannons
    x1 += Timer.sync(dx1);
    x2 += Timer.sync(dx2);
    x3 -= Timer.sync(dx2);

    CanonAnim += Timer.sync(dx2);
    if (CanonAnim >= 6.0f)
        CanonAnim = 0.0f;
    if (CanonAnim < 0.0f)
        CanonAnim = 6.0f;

    if (x2 > 340.0f) {
        x2 = 25.0f;
        x3 = 340.0f;
    }

    // Giant womb straightening
    if (Handlung == GEGNER::EINFLIEGEN || Handlung == GEGNER::ABSENKEN || Handlung == GEGNER::AUFRICHTEN) {
        if ((dx1 < 0.0f && x1 < 140.0f) || (dx1 > 0.0f && x1 > 140.0f)) {
            x1 = 140.0f;
            dx1 = 0.0f;
        }
    }

    // Update the current action
    switch (Handlung) {
        case GEGNER::NOTVISIBLE:  // The Boss Flying In
        {
            // Wait for the stage theme to fade out
            // DKS - Overhauled SoundManagerClass:
            // if (SoundManager.its_Songs[MUSIC::STAGEMUSIC]->Volume ==
            // SoundManager.its_Songs[MUSIC::STAGEMUSIC]->FadingEnd)
            //{
            //    // Start the miniboss theme if it is not already playing
            //    if (MUSIC::IsPlaying(SoundManager.its_Songs[MUSIC::BOSS]->SongData) == false)
            //        SoundManager.PlaySong(MUSIC::BOSS, false);

            //    Handlung = GEGNER::EINFLIEGEN2;				// Bring the boss into view
            //}
            if (SoundManager.SongIsPaused(MUSIC::STAGEMUSIC)) {
                // Start the miniboss theme if it is not already playing
                if (!SoundManager.SongIsPlaying(MUSIC::BOSS))
                    SoundManager.PlaySong(MUSIC::BOSS, false);

                Handlung = GEGNER::EINFLIEGEN2;  // Bring the boss into view
            }
        } break;

        case GEGNER::EINFLIEGEN2:  // Enemy gets flown into the screen at the beginning (once)
        {
            Energy = 6000;
            DamageTaken = 0.0f;

            TempY -= Timer.sync(5.0f);

            // Enemies in the right position?
            if (TempY < 500.0f) {
                Handlung = GEGNER::ABSENKEN;
                TempY = 500.0f;
                dx2 = 5.0f;
            }

            // Scroll down to see more of the boss
            if (g_Fahrstuhl_Offset < 150.0f)
                g_Fahrstuhl_Offset += Timer.sync(4.0f);
            else
                g_Fahrstuhl_Offset = 150.0f;
        } break;

        case GEGNER::EINFLIEGEN:  // Fly into view
        {
            TempY -= Timer.sync(5.0f);

            // Enemies in the right position?
            if (TempY < 500.0f) {
                TempY = 500.0f;
                int j = GetRandom(6);
                switch (j) {
                    case 0: {
                        Handlung = GEGNER::ABSENKEN;
                        dx2 = 0.0f;
                    } break;
                    case 1:
                    case 2: {
                        Handlung = GEGNER::ABSENKEN;
                        dx2 = 5.0f;
                    } break;
                    case 3: {
                        Handlung = GEGNER::AUSSPUCKEN;
                        Shots = 1 + GetRandom(2);
                    } break;
                    case 4:
                    case 5: {
                        Handlung = GEGNER::CRUSHEN;
                        Shots = 10 + GetRandom(20);
                        ShotDelay = 2.0f;
                    } break;
                }
            }

            // Scroll down to see more of the boss
            if (g_Fahrstuhl_Offset < 150.0f)
                g_Fahrstuhl_Offset += Timer.sync(4.0f);
            else
                g_Fahrstuhl_Offset = 150.0f;
        } break;

        case GEGNER::LAUFEN:  // yPos above the elevator
        {
        } break;

        case GEGNER::ABSENKEN:  // Enemy comes down
        {
            TempY -= Timer.sync(5.0f);

            // Enemies in the right position?
            if (TempY < 380.0f) {
                TempY = 380.0f;
                if (dx2 != 0.0f) {
                    Handlung = GEGNER::SCHIESSEN;
                    ShotDelay = 1.0f;
                    Shots = GetRandom(10) + 10;
                } else {
                    Handlung = GEGNER::AUSSPUCKEN;
                    ShotDelay = 5.0f;
                    Shots = 2 + GetRandom(2);
                }
            }
        } break;

        case GEGNER::AUFRICHTEN:  // The enemy is back up again.
        {
            TempY += Timer.sync(5.0f);

            // Enemies in the right position?
            if (TempY > 600.0f) {
                TempY = 600.0f;
                int j = GetRandom(3);
                switch (j) {
                    case 0: {
                        Handlung = GEGNER::BOMBARDIEREN;
                        dx1 = 40.0f;
                        ShotDelay = 1.0f;
                        Shots = GetRandom(8) + 5;
                    } break;
                    case 1: {
                        Handlung = GEGNER::SPECIAL;
                        dx1 = 0.0f;
                        ShotDelay = 5.0f;
                        Shots = GetRandom(8) + 5;
                    } break;
                    case 2: {
                        Handlung = GEGNER::AUSSPUCKEN;
                        dx1 = 0.0f;
                        ShotDelay = 5.0f;
                        Shots = GetRandom(4) + 2;
                    } break;
                }
            }
        } break;

        case GEGNER::SCHIESSEN:  // With two laser ballers
        {
            ShotDelay -= Timer.sync(1.0f);

            if (ShotDelay < 0.0f) {
                ShotDelay = 6.0f;

                SoundManager.PlayWave(100, 128, 44100, SOUND::LASERSHOT);

                Projectiles.PushProjectile(xPos + x2 + 28.0f,
                                           yPos + y2 + 95.0f, KRABBLERLASER1);
                PartikelSystem.PushPartikel(xPos + x2 + 28.0f - 25.0f,
                                            yPos + y2 + 95.0f - 4.0f, LASERFLAME);

                Projectiles.PushProjectile(xPos + x3 + 28.0f,
                                           yPos + y2 + 95.0f, KRABBLERLASER1);
                PartikelSystem.PushPartikel(xPos + x3 + 28.0f - 25.0f,
                                            yPos + y2 + 95.0f - 4.0f, LASERFLAME);

                y2 = 75.0f;

                // Enough shot?
                Shots--;
                if (Shots <= 0) {
                    dx2 = 0.0f;
                    Handlung = GEGNER::AUFRICHTEN;
                }
            }
        } break;

        case GEGNER::BOMBARDIEREN:  // Rocks are crumbling
        {
            // Arriving at the side? Then jerk and throw stones
            if ((x1 > 280 && dx1 > 0.0f) || (x1 < 0 && dx1 < 0.0f)) {
                ShakeAtCenter(3);
                dx1 *= -1.0f;

                Gegner.PushGegner(xPos + 10.0f + static_cast<float>(GetRandom(360)),
                                  yPos + RENDERHEIGHT, BOULDER, 40 + GetRandom(20), 0, false);

                // Stop it?
                Shots--;
                if (Shots <= 0) {
                    Handlung = GEGNER::EINFLIEGEN;

                    if (x1 < 140.0f)
                        dx1 = 10.0f;
                    else
                        dx1 = -10.0f;
                }
            }
        } break;

        case GEGNER::SPECIAL:  // Targeting Hurrican and Laser Baller
        {
            if (ShotDelay > 0.0f)
                ShotDelay -= Timer.sync(1.0f);

            // Moving
            if (pAim->xpos + 35.0f < xPos + x1 + 60.0f)
                x1 -= Timer.sync(8.0f);
            if (pAim->xpos + 35.0f > xPos + x1 + 80.0f)
                x1 += Timer.sync(8.0f);

            // Fire
            if (pAim->xpos + 35.0f < xPos + x1 + 100.0f && pAim->xpos + 35.0f > xPos + x1 + 40.0f && ShotDelay <= 0.0f) {
                ShotDelay = 8.0f;

                SoundManager.PlayWave(100, 128, 10000 + SDL_rand(2000), SOUND::LASERSHOT);

                Projectiles.PushProjectile(xPos + x1 + 80.0f - 28.0f,
                                           yPos + y1 + 155.0f, UFOLASER);
                PartikelSystem.PushPartikel(xPos + x1 + 80.0f - 90.0f,
                                            yPos + y1 + 110.0f, UFOLASERFLARE);

                y1 = 155.0f;

                // Stop balling
                Shots--;
                if (Shots <= 0) {
                    Handlung = GEGNER::EINFLIEGEN;

                    if (x1 < 140.0f)
                        dx1 = 10.0f;
                    else
                        dx1 = -10.0f;
                }
            }
        } break;

        case GEGNER::AUSSPUCKEN:  // Stelzis call =)
        {
            ShotDelay -= Timer.sync(1.0f);

            if (ShotDelay < 0.0f) {
                ShotDelay = 35.0f;

                Gegner.PushGegner(xPos + 10.0f + static_cast<float>(GetRandom(360)),
                                  yPos + RENDERHEIGHT, STELZSACK, 80, 0, false);

                // Enough let go?
                Shots--;
                if (Shots <= 0) {
                    dx2 = 0.0f;
                    if (TempY != 380.0f)
                        Handlung = GEGNER::EINFLIEGEN;
                    else
                        Handlung = GEGNER::AUFRICHTEN;

                    if (x1 < 140.0f)
                        dx1 = 10.0f;
                    else
                        dx1 = -10.0f;
                }
            }

        } break;

        case GEGNER::CRUSHEN:  // Search shots balloon
        {
            ShotDelay -= Timer.sync(1.0f);

            if (ShotDelay < 0.0f) {
                ShotDelay = 5.0f;

                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::CANON);

                Projectiles.PushProjectile(xPos + x2 + 28.0f,
                                           yPos + y2 + 95.0f + 5.0f, SUCHSCHUSS);
                PartikelSystem.PushPartikel(xPos + x2 + 28.0f - 10.0f,
                                            yPos + y2 + 95.0f, SMOKE);

                Projectiles.PushProjectile(xPos + x3 + 28.0f,
                                           yPos + y2 + 95.0f + 5.0f, SUCHSCHUSS);
                PartikelSystem.PushPartikel(xPos + x3 + 28.0f - 10.0f,
                                            yPos + y2 + 95.0f, SMOKE);

                y2 = 77.0f;

                // Enough let go?
                Shots--;
                if (Shots <= 0) {
                    dx2 = 5.0f;
                    Handlung = GEGNER::ABSENKEN;

                    if (x1 < 140.0f)
                        dx1 = 10.0f;
                    else
                        dx1 = -10.0f;
                }
            }

        } break;

        case GEGNER::FALLEN: {
        } break;

        // Enemies fly into the air
        //
        case GEGNER::EXPLODIEREN: {
            ShotDelay -= Timer.sync(1.0f);

            if (ShotDelay < 0.0f) {
                ShotDelay = 0.5f;
                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

                PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(400)),
                                            yPos + static_cast<float>(GetRandom(280)), EXPLOSION_MEDIUM2);
                PartikelSystem.PushPartikel(xPos - 50.0f + static_cast<float>(GetRandom(400)),
                                            yPos + static_cast<float>(GetRandom(280)), EXPLOSION_BIG);

                if (GetRandom(2) == 0)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(400)),
                                                yPos + static_cast<float>(GetRandom(280)), SPLITTER);
            }

            Energy = 100.0f;

            // Level detail again scrolling up
            if (g_Fahrstuhl_Offset > 20.0f)
                g_Fahrstuhl_Offset -= Timer.sync(4.0f);
            else
                g_Fahrstuhl_Offset = 20.0f;

            TempY -= Timer.sync(10.0f);

            // Enemies from the screen, then shreds
            if (TempY < -400.0f)
                Energy = 0.0f;

        } break;

        default:
            break;
    }  // switch

    // Y Position above the elevator
    yPos = g_Fahrstuhl_yPos - TempY;

    if (yPos < 0.0f)
        yPos = 0.0f;

    // Properly position the hanging on the elevator
    if (y2 < 80.0f)
        y2 += Timer.sync(2.0f);
    else
        y2 = 80.0f;
    if (y1 < 160.0f)
        y1 += Timer.sync(2.0f);
    else
        y1 = 160.0f;

    // Adjust shots and particles each so that they fly straight and do not drift upward because of the
    // elevator speed

    for (int i = 0; i < NUMPLAYERS; i++)
        if (Player[i].AufPlattform == nullptr) {
            Player[i].ypos += Timer.sync(40.0f);
            Player[i].yposold += Timer.sync(40.0f);
            Player[i].JumpStart += Timer.sync(40.0f);
        }

    for (auto& particle: PartikelSystem.particles) {
        if (particle->PartikelArt != FUNKE && particle->PartikelArt != BULLET && particle->PartikelArt != SMOKE) {
            particle->yPos += Timer.sync(40.0f);  // Move downwards
            particle->yPosOld += Timer.sync(40.0f);
        }
    }

    for (const auto& projectile: Projectiles.projectiles) {
        if (projectile->ShotArt != STELZLASER) {
            projectile->yPos += Timer.sync(40.0f);  // Move downwards
            projectile->yPosOld += Timer.sync(40.0f);
        }
    }

    // Repeat level background and put all objects back up
    constexpr int A = 2 * 24 * 20;
    if (yPos > Value1 + A) {
        TileEngine.YOffset -= A;

        for (int p = 0; p < NUMPLAYERS; p++)
            Player[p].ypos -= A;

        for (auto& enemy: Gegner.enemies)
        {
            if (enemy->GegnerArt >= SPITTER && enemy->GegnerArt <= FAHRSTUHL) {
                enemy->yPos -= A;  // Move upwards
                enemy->yPosOld -= A;
            }
        }

        for (const auto& projectile: Projectiles.projectiles) {
            projectile->yPos -= A;  // Move upwards
            projectile->yPosOld -= A;
        }

        for (auto& particle: PartikelSystem.particles) {
            particle->yPos -= A;  // Move upwards
            particle->yPosOld -= A;
        }
    }
}

// --------------------------------------------------------------------------------------
// ElevatorBoss Explodes
// --------------------------------------------------------------------------------------

void GegnerFahrstuhlBoss::GegnerExplode() {
    ShakeAtCenter(10);
    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);
    Player[0].Score += 9000;

    // Let level music re-enter (from break state)
    SoundManager.FadeSong(MUSIC::STAGEMUSIC, 2.0f, 100, true);

    // TileEngine.YOffset = float (Value1);
}
