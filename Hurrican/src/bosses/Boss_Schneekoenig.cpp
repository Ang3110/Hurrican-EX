// --------------------------------------------------------------------------------------
// The Snow King
//
// Is a large sack that often annoys the player
// --------------------------------------------------------------------------------------

#include "Boss_Schneekoenig.hpp"
#include "stdafx.hpp"

int DamageAnims[4] = {1, 2, 1, 0};

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSchneeKoenig::GegnerSchneeKoenig(int Wert1, int Wert2, bool Light) :
    ShotCount(0),
    SpezialAktion(Value2),
    Action(-1),
    SmokeDelay(0.0f),
    yOffset(0.0f),
    KnarreWinkel(0.0f),
    KnarreY(60.0f),
    ShotDelay(0.0f),
    WackelAnim(0.0f),
    WackelCount(0.0f),
    GunSlide(0.0f),
    DrawNow(false)
{
    Handlung = GEGNER::INIT;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 50000;
    LastEnergy = 50000;

    ChangeLight = Light;
    Destroyable = false;
    Value1 = Wert1;
    Value2 = Wert2;
    TestBlock = false;
    OwnDraw = true;

    Knarre.LoadImage("schneekoenig_knarre.png", 21, 94, 21, 94, 1, 1);
    Laser.LoadImage("redlaser.png", 32, 32, 32, 32, 1, 1);
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerSchneeKoenig::DoDraw() {
    if (!DrawNow)
        return;

    BlickRichtung = DirectionEnum::LINKS;

    static float xoff = 0;

    D3DCOLOR Color = 0xFFFFFFFF;

    // int	Wert = 255-(static_cast<int>(DamageTaken));  // PICKLE not used

    if (Handlung == GEGNER::AUSFAHREN || WackelCount > 0.0f) {
        if (AdvanceDrawEffects)
            xoff += Timer.sync(15.0f);

        if (AdvanceDrawEffects && WackelCount > 0.0f)
            WackelCount -= Timer.sync(1.0f);
    }

    // Shots
    float GunMod;

    if (KnarreWinkel > 0.0f)
        GunMod = 1.0f;
    else
        GunMod = -1.0f;

    Knarre.RenderSpriteRotatedOffset(xPos - TileEngine.XOffset + 95.0f + sin(xoff) * 1.5f,
                                     yPos - TileEngine.YOffset + yOffset - 36.0f + KnarreY, KnarreWinkel,
                                     GunSlide * GunMod, 10, Color, false);

    // Body
    if (WackelAnim > 0.0f) {
        AnimPhase = 10 - DamageAnims[static_cast<int>(WackelAnim) % 4];
        if (AdvanceDrawEffects)
            WackelAnim -= Timer.sync(2.0f);

        if (WackelAnim < 0.0f)
            AnimPhase = 10;
    }

    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset + sin(xoff) * 5.0f,
                                           yPos - TileEngine.YOffset + yOffset, AnimPhase, Color);

    //	RenderLaser();
}

// --------------------------------------------------------------------------------------
// Laser rendering
// --------------------------------------------------------------------------------------

void GegnerSchneeKoenig::RenderLaser() {

    // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
    // w = (KnarreWinkel + 180.0f) * PI / 180.0f;
    // Laser.RenderSpriteRotatedOffset(static_cast<float>(xPos - TileEngine.XOffset) + 90.0f + (float)sin(w) * 70.0f,
    //                                static_cast<float>(yPos - TileEngine.YOffset) + 5.0f + (float)cos(w) * 70.0f,
    //                                KnarreWinkel, 0, 0, 0xFFFFFFFF);
    float w = KnarreWinkel + 180.0f;
    Laser.RenderSpriteRotatedOffset(xPos - TileEngine.XOffset + 90.0f + sin_deg(w) * 70.0f,
                                    yPos - TileEngine.YOffset + 5.0f + cos_deg(w) * 70.0f, KnarreWinkel, 0, 0,
                                    0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// Calculate angles to the player
// --------------------------------------------------------------------------------------

float GegnerSchneeKoenig::WinkelToPlayer() {

    // Compute the distances
    float dx = (xPos + 100.0f) - (pAim->xpos + 35.0f);

    return dx / 10.0f;
}

// --------------------------------------------------------------------------------------
// Setting up a new attack
// --------------------------------------------------------------------------------------

void GegnerSchneeKoenig::NextAction(int NewAction) {
    static int LastAttack = 0;
    static int NextAttack = 0;

    Handlung = GEGNER::EINFLIEGEN;

    // New attack set?
    if (NewAction != -1)
        NextAttack = NewAction;

    // Or by chance?
    else {
        // if (Value1 > 0)
        NextAttack = LastAttack + 1;

        if (NextAttack > 3 || (NextAttack == 2 && Value1 == 1))
            NextAttack = 0;
    }

    switch (NextAttack) {
        // Snowcoats balloons
        case 0: {
            Action = GEGNER::INIT2;
        } break;

        // Pulling in the gun and jumping
        case 1: {
            Action = GEGNER::INIT3;
        } break;

        // Move in guns, hop from left to right and back again, dropping blue bombs
        case 2: {
            Action = GEGNER::INIT2;
        } break;

        // Snowcoats balloons
        case 3: {
            Action = GEGNER::INIT4;
        } break;
    }

    LastAttack = NextAttack;

    KnarreWinkel = 0.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSchneeKoenig::DoKI() {
    // Draw the health bar
    if (Handlung != GEGNER::INIT && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(50000, Energy);

    // Activate the boss and start the music
    //
    if (Active && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        SoundManager.StopSong(MUSIC::STAGEMUSIC, true);  // Fade out and pause
        SoundManager.PlaySong(MUSIC::BOSS, false);
        ySave = yPos;

        // comes down from above in the middle of the screen
        xPos = TileEngine.HorizontalPlayfieldAt(TileEngine.XOffset, true).center() - 70.0f;
        yPos = TileEngine.YOffset - 300.0f;
        ySpeed = 50.0f;
        DrawNow = true;
        TileEngine.ScrollBossArena(TileEngine.XOffset, TileEngine.YOffset, TileStateEnum::LOCKED);
    }

    // Retrace the cannon
    if (GunSlide > 0.0f)
        GunSlide -= Timer.sync(1.0f);
    else
        GunSlide = 0.0f;

    // Update the current action
    switch (Handlung) {
        // Wait for the camera to center on the arena
        case GEGNER::INIT: {
            // slammed on the floor?
            if (yPos > ySave) {
                yPos = ySave;
                ShakeAtCenter(3.0f);
                Handlung = GEGNER::INIT2;
                ySpeed = 0.0f;
                AnimCount = 20.0f;

                for (int i = 0; i < 30; i++)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(180) - 30),
                                                yPos + static_cast<float>(GetRandom(40) + 70), SNOWFLUSH);

                for (int i = 0; i < 10; i++)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(130) - 10),
                                                yPos + static_cast<float>(GetRandom(40) + 60), SMOKEBIG);

                TileEngine.ScrollBossArena(TileEngine.XOffset, yPos - 320.0f);

                SoundManager.PlayWave(50, 128, 11025, SOUND::DOORSTOP);
            }
        } break;

        // Wait a minute after falling and scrolling up the camera
        case GEGNER::INIT2: {
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount < 0.0f) {
                Handlung = GEGNER::EINFLIEGEN;
                Action = GEGNER::EINFLIEGEN;
                AnimEnde = 12;
                AnimSpeed = 1.0f;

                SoundManager.PlayWave(100, 128, 11025, SOUND::STEAM);
            }
        } break;

        // Extending leg
        case GEGNER::EINFLIEGEN: {
            switch (Action) {
                case GEGNER::EINFLIEGEN: {
                    SimpleAnimation();

                    yOffset = -AnimPhase * 8.0f;

                    if (yOffset < -40.0f)
                        yOffset = -40.0f;

                    if (AnimPhase >= AnimEnde - 1) {
                        yOffset = 0.0f;
                        yPos -= 40.0f;
                        AnimPhase = 10;
                        GegnerRect[GegnerArt].bottom = 150;

                        NextAction(0);
                    }

                } break;

                case GEGNER::INIT2: {
                    KnarreY -= Timer.sync(5.0f);

                    if (KnarreY < 0.0f) {
                        KnarreY = 0.0f;
                        Action = -1;
                        Handlung = GEGNER::VERFOLGEN;
                        ShotDelay = 1.0f;
                        ShotCount = 10 + GetRandom(6);
                    }
                } break;

                case GEGNER::INIT3: {
                    KnarreY -= Timer.sync(5.0f);

                    if (KnarreY < 0.0f) {
                        KnarreY = 0.0f;
                        Action = GEGNER::STEHEN;
                        Handlung = GEGNER::SPRINGEN;
                        AnimPhase = 10;
                        AnimCount = 1.0f;
                        ShotCount = 6;

                        SoundManager.PlayWave(100, 128, 11025, SOUND::STEAM);

                        for (int p = 0; p < NUMPLAYERS; p++)
                            if (Player[p].AufPlattform == this)
                                Player[p].AufPlattform = nullptr;
                    }
                } break;

                case GEGNER::INIT4: {
                    KnarreY -= Timer.sync(5.0f);

                    if (KnarreY < 0.0f) {
                        KnarreY = 0.0f;
                        Action = GEGNER::BOMBARDIEREN;
                        Handlung = GEGNER::SPRINGEN;
                        AnimPhase = 10;
                        AnimCount = 1.0f;
                        ShotCount = 6;
                        ShotDelay = 1.5f;

                        SoundManager.PlayWave(100, 128, 11025, SOUND::STEAM);

                        for (int p = 0; p < NUMPLAYERS; p++)
                            if (Player[p].AufPlattform == this)
                                Player[p].AufPlattform = nullptr;
                    }
                } break;

            }  // switch (Action)

        } break;

        case GEGNER::SPRINGEN: {
            // Retrace the cannon
            if (KnarreY < 60.0f)
                KnarreY += Timer.sync(5.0f);
            else {
                KnarreY = 60.0f;

                switch (Action) {
                    // Jumping off
                    case GEGNER::STEHEN:
                    case GEGNER::BOMBARDIEREN: {
                        AnimCount -= Timer.sync(4.0f);
                        if (AnimCount <= 0.0f) {
                            AnimCount = 1.0f;
                            AnimPhase--;

                            if (AnimPhase < 5) {
                                // Jumping to players?
                                if (Action == GEGNER::STEHEN) {
                                    Action = GEGNER::SPRINGEN;
                                    ySpeed = -80.0f;
                                    yAcc = 18.0f;
                                    xSpeed = PlayerAbstandHoriz() / 8.0f;

                                    if (xPos > pAim->xpos)
                                        xSpeed *= -1.0f;
                                }

                                // Jumping to the edge?
                                else {
                                    const auto arena = TileEngine.HorizontalPlayfieldAt(TileEngine.XOffset, true);
                                    float target;

                                    if (xPos + 100 > arena.center())
                                        target = arena.left + 100.0f;
                                    else
                                        target = arena.right - 100.0f;

                                    // Jump back to the middle
                                    if (ShotCount == 1)
                                        target = arena.center();

                                    Action = GEGNER::AUSSPUCKEN;
                                    ySpeed = -110.0f;
                                    yAcc = 16.0f;
                                    xSpeed = (target - (xPos + 100.0f)) / 12.0f;

                                    // if (xPos > target)
                                    //	xSpeed *= -1.0f;
                                }
                            }
                        }
                    } break;

                    // Resources
                    case GEGNER::SCHLIESSEN:
                    case GEGNER::AUSSPUCKENZWEI: {
                        AnimCount -= Timer.sync(4.0f);
                        if (AnimCount <= 0.0f) {
                            AnimCount = 1.0f;
                            AnimPhase++;

                            if (AnimPhase > 10) {
                                AnimPhase = 10;

                                if (Action == GEGNER::SCHLIESSEN)
                                    Action = GEGNER::STEHEN;
                                else
                                    Action = GEGNER::BOMBARDIEREN;

                                ShotCount--;

                                if (ShotCount <= 0) {
                                    Handlung = GEGNER::EINFLIEGEN;
                                    NextAction();
                                }
                            }
                        }
                    } break;

                    case GEGNER::SPRINGEN:
                    case GEGNER::AUSSPUCKEN: {
                        if (Action == GEGNER::AUSSPUCKEN && ShotCount > 1) {
                            ShotDelay -= Timer.sync(1.0f);

                            if (ShotDelay <= 0.0f) {
                                ShotDelay = 2.0f;

                                Projectiles.PushProjectile(xPos + 100.0f, yPos + 140.0f, BLUEBOMB);
                            }
                        }

                        if (ySpeed > 0.0f) {
                            // slammed on the floor?
                            if (yPos > (ySave - 40.0f)) {
                                for (int i = 0; i < 30; i++)
                                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(140) + 10),
                                                                yPos + static_cast<float>(GetRandom(40) + 110),
                                                                SNOWFLUSH);

                                yPos = ySave - 40.0f;
                                ShakeAtCenter(3.0f);

                                xSpeed = 0.0f;
                                ySpeed = 0.0f;
                                xAcc = 0.0f;
                                yAcc = 0.0f;

                                if (Action == GEGNER::SPRINGEN)
                                    Action = GEGNER::SCHLIESSEN;
                                else
                                    Action = GEGNER::AUSSPUCKENZWEI;

                                // Players crushed?
                                TestDamagePlayers(500.0f);

                                SoundManager.PlayWave(50, 128, 11025, SOUND::DOORSTOP);
                            }
                        }
                    } break;
                }
            }
        } break;

        case GEGNER::AUSFAHREN: {
            // Cannon back
            if (KnarreWinkel < 0.0f)
                KnarreWinkel += Timer.sync(5.0f);

            if (KnarreWinkel > 0.0f)
                KnarreWinkel -= Timer.sync(5.0f);

            if (KnarreY < 60.0f)
                KnarreY += Timer.sync(5.0f);
            else {
                KnarreY = 60.0f;
                AnimCount -= Timer.sync(1.0f);

                // Flying away
                if (AnimCount < 0.0f && yAcc == 0.0f) {
                    ySpeed = -5.0f;
                    yAcc = -0.6f;
                }

                if (yPos < TileEngine.YOffset - 300.0f)
                    Energy = 0.0f;

                // Exploding at halfway?
                if (Value1 >= 2 && yPos < TileEngine.YOffset + 150.0f) {
                    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);
                    ShakeAtCenter(5.0f);

                    for (int i = 0; i < 50; i++)
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(150) - 20),
                                                    yPos + static_cast<float>(GetRandom(70)), SMOKEBIG);

                    for (int i = 0; i < 20; i++)
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(200) - 40),
                                                    yPos + static_cast<float>(GetRandom(100)), EXPLOSION_MEDIUM2);

                    for (int i = 0; i < 20; i++)
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(150)),
                                                    yPos + static_cast<float>(GetRandom(70)), SCHROTT1);

                    for (int i = 0; i < 5; i++)
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(180) - 40),
                                                    yPos + static_cast<float>(GetRandom(100)), EXPLOSION_BIG);

                    for (int i = 0; i < 5; i++)
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(200)),
                                                    yPos + static_cast<float>(GetRandom(20) + 70), SPLITTER);

                    Energy = 0.0f;
                }

                // Discharge of vapour =
                SmokeDelay -= Timer.sync(1.0f);

                if (SmokeDelay < 0.0f) {
                    SmokeDelay = 0.5f;
                    PartikelSystem.PushPartikel(xPos + 60.0f + static_cast<float>(GetRandom(20)),
                                                yPos + 120.0f + yOffset, SMOKEBIG);
                    PartikelSystem.PushPartikel(xPos + 95.0f + static_cast<float>(GetRandom(20)),
                                                yPos + 140.0f + yOffset, FUNKE);

                    Projectiles.PushProjectile(xPos + 75.0f + static_cast<float>(GetRandom(4)),
                                               yPos + 80.0f + yOffset, FEUERFALLE3);

                    // Exploding?
                    if (Value1 >= 2 && GetRandom(2) == 0) {
                        SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(150)),
                                                    yPos + static_cast<float>(GetRandom(100)), EXPLOSION_MEDIUM2);
                    }
                }

                int a = static_cast<int>((yPos - TileEngine.YOffset - 200.0f) / 10.0f);
                a = std::clamp(a, 0, 10);

                AnimPhase = a;
            }
        } break;

        // Balling on players
        case GEGNER::VERFOLGEN: {
            // Calculate angles to the player

            float const aim = WinkelToPlayer();

            if (KnarreWinkel < aim) {
                KnarreWinkel += Timer.sync(8.0f);

                if (KnarreWinkel > aim)
                    KnarreWinkel = aim;
            }

            if (KnarreWinkel > aim) {
                KnarreWinkel -= Timer.sync(8.0f);

                if (KnarreWinkel < aim)
                    KnarreWinkel = aim;
            }

            if (PlayerAbstandHoriz() < 100 && Value1 > 0)
                ShotCount--;
            else if (abs(static_cast<int>(aim - KnarreWinkel)) < 10.0f)
                ShotDelay -= Timer.sync(1.0f);

            if (ShotDelay <= 0.0f) {
                ShotDelay = 8.0f;

                float w;

                if (KnarreWinkel <= 0.0f)
                    w = 180 - KnarreWinkel;
                else
                    w = KnarreWinkel - 180;

                // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                // for (int p = 0; p < 2; p++)
                //    PartikelSystem.PushPartikel(xPos + (float)sin((KnarreWinkel + 180.0f) * PI / 180.0f) * 70.0f + 80,
                //                                  yPos + (float)cos((KnarreWinkel + 180.0f) * PI / 180.0f) * 60.0f +
                //                                  KnarreY + yOffset, SMOKEBIG);

                // Gegner.PushGegner(xPos + (float)sin((KnarreWinkel + 180.0f) * PI / 180.0f) * 70.0f + 100,
                //                    yPos + (float)cos((KnarreWinkel + 180.0f) * PI / 180.0f) * 60.0f + KnarreY + 5.0f
                //                    + yOffset, SCHNEEKOPPE, -static_cast<int>(w) - 3 + rand()%7 , 40, false);
                for (int p = 0; p < 2; p++)
                    PartikelSystem.PushPartikel(xPos + sin_deg(KnarreWinkel + 180.0f) * 70.0f + 80.0f,
                                                yPos + cos_deg(KnarreWinkel + 180.0f) * 60.0f + KnarreY + yOffset,
                                                SMOKEBIG);

                Gegner.PushGegner(xPos + sin_deg(KnarreWinkel + 180.0f) * 70.0f + 100.0f,
                                  yPos + cos_deg(KnarreWinkel + 180.0f) * 60.0f + KnarreY + 5.0f + yOffset, SCHNEEKOPPE,
                                  -static_cast<int>(w) - 3 + GetRandom(7), 40, false);

                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(1000), SOUND::GRANATE);

                GunSlide = 5.0f;

                // Boss doesn't come for the first time? Then Shusscount
                if (Value1 > 0)
                    ShotCount--;
            }

            if (ShotCount <= 0)
                NextAction();
        } break;

        default:
            break;
    }  // switch

    // Did the boss get damaged?
    if (DamageTaken > 0.0f) {
        // Was it one of his own bombs? Then it pulls something off.
        if (LastEnergy - Energy > 5000) {
        } else
            DamageTaken = 0.0f;

        LastEnergy = Energy;
    }

    GegnerRect[GegnerArt].top = 60 + static_cast<int>(yOffset);

    if (Handlung != GEGNER::SPRINGEN && Handlung != GEGNER::AUSFAHREN) {
        Wegschieben(GegnerRect[GegnerArt], 0);
        PlattformTest(GegnerRect[GegnerArt]);
    }

    // Check if the Snow King has been hit by a Schneekoppe =
    if (Handlung != GEGNER::AUSFAHREN)
        for (auto& enemy: Gegner.enemies) {
            if (enemy->GegnerArt == SCHNEEKOPPE)
                if (SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], enemy->xPos, enemy->yPos,
                                    GegnerRect[enemy->GegnerArt])) {
                    enemy->Energy = 0.0f;
                    Energy -= 5000.0f;

                    if (Handlung != GEGNER::SPRINGEN)
                        WackelAnim = 8.0f;
                }
        }

    // Broken? Then fly out
    if (Energy < 100.0f && Handlung != GEGNER::AUSFAHREN) {
        // Players fly down
        for (int p = 0; p < NUMPLAYERS; p++)
            if (Player[p].AufPlattform == this)
                Player[p].AufPlattform = nullptr;

        Energy = 100;
        Destroyable = false;
        Handlung = GEGNER::AUSFAHREN;
        AnimCount = 10.0f;

        xSpeed = 0.0f;
        ySpeed = 0.0;
        xAcc = 0.0f;
        yAcc = 0.0f;

        SoundManager.PlayWave(100, 128, 11025, SOUND::TAKEOFF);

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);
    }
}

// --------------------------------------------------------------------------------------
// Snow Koenig does not explode, but remains broken
// --------------------------------------------------------------------------------------

void GegnerSchneeKoenig::GegnerExplode() {
    // Fade out and stop the boss music
    SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);

    for (int p = 0; p < NUMPLAYERS; p++)
        if (Player[p].AufPlattform == this)
            Player[p].AufPlattform = nullptr;

    Player[0].Score += 2000 * Value1;
    HUD.deactivateBossHUD();

    ScrolltoPlayeAfterBoss();
}
