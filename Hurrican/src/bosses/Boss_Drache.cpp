// --------------------------------------------------------------------------------------
// The Giant Steel Dragon
//
// flies left and right of the screen over the Hurrican and throws things off
// --------------------------------------------------------------------------------------

#include "Boss_Drache.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerDrache::GegnerDrache(int Wert1, int Wert2, bool Light) :
    Attack(0),
    Position(DirectionEnum::LINKS),
    SmokeCount(0.0f),
    TailSinus(0.0f),
    HeadWinkel(0.0f),
    AnimWinkel(0.0f),
    KieferWinkel(0.0f),
    HeadX(0.0f),
    HeadY(0.0f),
    HeadXSpeed(0.0f),
    HeadYSpeed(0.0f),
    DrawYOffset(0.0f),
    FlareRot(0.0f),
    HeadLocked(false),
    Growl(true)
{
    Handlung = GEGNER::NOTVISIBLE;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 7000;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = 0;
    ChangeLight = Light;
    Destroyable = true;
    TestBlock = false;
    OwnDraw = true;
    AlreadyDrawn = false;

    // A nonzero Value2 starts both players on the dragon's back.
    if (Value2 != 0) {
        Handlung = GEGNER::EINFLIEGEN;
        Attack = GEGNER::LAUFEN;
        xSpeed = -40.0f;

        for (int p = 0; p < NUMPLAYERS; p++) {
            Player[p].xpos = xPos - p * 30;
            Player[p].ypos = yPos;
            Player[p].AufPlattform = this;
            Player[p].DoFesteAktion = true;
            Player[p].FesteAktion = -1;
        }

        Active = true;
        Destroyable = false;
        StopStageMusicAtStart = true;
        HeadLocked = true;
    }

    Arm.LoadImage("drache_arm.png", 126, 107, 126, 107, 1, 1);
    Leg.LoadImage("drache_bein.png", 212, 85, 212, 85, 1, 1);
    Head[0].LoadImage("drache_head.png", 105, 64, 105, 64, 1, 1);
    Head[1].LoadImage("drache_head2.png", 93, 55, 93, 55, 1, 1);
    Tail.LoadImage("drache_tail.png", 12, 29, 12, 29, 1, 1);
    Spitze.LoadImage("drache_spitze.png", 46, 34, 46, 34, 1, 1);
}

    // --------------------------------------------------------------------------------------
    // Custom rendering
    // --------------------------------------------------------------------------------------

constexpr int NUM_TAILS = 20;

void GegnerDrache::UpdatePose() {
    if (!Destroyable)
        Position = DirectionEnum::LINKS;
    const bool left = !Destroyable || xSpeed < 0.0f || (xSpeed == 0.0f && Position == DirectionEnum::LINKS);
    BlickRichtung = left ? DirectionEnum::LINKS : DirectionEnum::RECHTS;
    mirrorOffset = left ? -1 : 0;
    GegnerRect[DRACHE].left = left ? -50 : 40;
    GegnerRect[DRACHE].right = left ? 161 : 250;

    // Can you hit the head?
    if (Handlung == GEGNER::LAUFEN3) {
        GegnerRect[DRACHE].top = 20 + static_cast<int>(HeadY);
        GegnerRect[DRACHE].bottom = 130 + static_cast<int>(HeadY);

        if (Position == DirectionEnum::LINKS) {
            GegnerRect[DRACHE].left = static_cast<int>(HeadX) - 60;
            GegnerRect[DRACHE].right = static_cast<int>(HeadX) + 20;
        } else {
            GegnerRect[DRACHE].left = 180 + static_cast<int>(HeadX);
            GegnerRect[DRACHE].right = 270 + static_cast<int>(HeadX);
        }
    } else
        // Can the player jump on it?
        if (Handlung == GEGNER::WARTEN || Handlung == GEGNER::AUSFAHREN || Handlung == GEGNER::EINFLIEGEN) {
        GegnerRect[DRACHE].left = 50;
        GegnerRect[DRACHE].right = 150;
        GegnerRect[DRACHE].top = 15;
        GegnerRect[DRACHE].bottom = 135;
    } else {
        GegnerRect[DRACHE].top = 0;
        GegnerRect[DRACHE].bottom = 135;
    }

}

void GegnerDrache::DoDraw() {
    // The distant flyby is a separate sprite. Keep the parked dragon and
    // the entire departing mount out of both the intro and the summary.
    if (Handlung == -1 || Handlung == GEGNER::NOTVISIBLE || Handlung == GEGNER::EINFLIEGEN2)
        return;

    const int mirrored = Direction::asInt(BlickRichtung);

    // Rear leg rendering
    //
    Leg.RenderSpriteRotatedOffset(xPos - TileEngine.XOffset - 140.0f - static_cast<float>(mirrorOffset * 270),
                                  yPos - TileEngine.YOffset + 95.0f + DrawYOffset,
                                  static_cast<float>(cos(AnimWinkel)) * 10.0f, 87, -25, 0xFF888888, (mirrored < 0));

    // Rear arm rendering
    //
    Arm.RenderSpriteRotatedOffset(xPos - TileEngine.XOffset + 140.0f + static_cast<float>(mirrorOffset * 210),
                                  yPos - TileEngine.YOffset + 100.0f + DrawYOffset,
                                  static_cast<float>(sin(AnimWinkel)) * 10.0f, -42, -35, 0xFF888888, (mirrored < 0));

    // Cervical vertebrae?
    if ((Handlung == GEGNER::LAUFEN3 || Handlung == GEGNER::EXPLODIEREN) && Attack != GEGNER::EINFLIEGEN &&
        Attack != GEGNER::SCHIESSEN) {
        float xoff = 0.0f;
        float yoff = 0.0f;

        float winkel;

        if (Position == DirectionEnum::LINKS)
            winkel = HeadWinkel - 180.0f;
        else
            winkel = 180.0f - HeadWinkel;

        // DKS - converted to float:
        // render   = (int) sqrt(HeadX * HeadX + HeadY * HeadY) / 10;
        // float dist = (float)sqrt(HeadX * HeadX + HeadY * HeadY);
        int render = sqrtf(HeadX * HeadX + HeadY * HeadY) / 10;
        float dist = sqrtf(HeadX * HeadX + HeadY * HeadY);

        float xadd = HeadX / dist * 10.0f;
        float yadd = HeadY / dist * 10.0f;
        while (render-- > 0) {
            Tail.RenderSpriteRotated(
                xPos - TileEngine.XOffset + 200.0f + static_cast<float>(mirrorOffset * 220) +
                    xoff * static_cast<float>(Direction::asInt(Position)),
                yPos - TileEngine.YOffset + 60.0f + yoff + DrawYOffset, winkel, 0xFFFFFFFF);
            // One more whirlwind
            if (Position == DirectionEnum::LINKS) {
                xoff -= xadd;
                yoff += yadd;
            } else {
                xoff += xadd;
                yoff += yadd;
            }

            if (xoff > HeadX && yoff > HeadY)
                render = 0;
        }
    }

    // Body rendering
    //
    pGegnerGrafix[GegnerArt]->RenderSpriteRotated(xPos - TileEngine.XOffset,
                                                  yPos - TileEngine.YOffset + DrawYOffset, 0, 0,
                                                  0xFFFFFFFF, (mirrored < 0));

    // Give the knobs on your neck
    pGegnerGrafix[MINIDRAGON]->RenderSprite(xPos - TileEngine.XOffset + 170 + mirrorOffset * 210,
                                            yPos - TileEngine.YOffset + 55 + DrawYOffset, 4,
                                            0xFFFFFFFF);

    // Tail rendering
    //
    int i = 0;
    float tempx = xPos - TileEngine.XOffset + 10.0f - static_cast<float>(mirrorOffset * 165);

    for (i = 0; i < NUM_TAILS; i++) {
        Tail.RenderSpriteScaled(tempx,
                                yPos - TileEngine.YOffset + 20.0f +
                                    static_cast<float>(sin(TailSinus + i / 7.0f) * i) + 42.0f + DrawYOffset,
                                12 - i / 4, 29 - i / 2, 0, 0xFFFFFFFF);
        tempx -= (12 - i / 4) * mirrored;
    }

    // Tail tip
    //
    bool isMirrored = (mirrored < 0);
    Spitze.RenderSprite(tempx - 37 - mirrorOffset * 37.0f,
                        yPos - TileEngine.YOffset + 17.0f +
                            static_cast<float>(sin(TailSinus + static_cast<float>(i) / 7.0f) * i) + 36.0f + DrawYOffset,
                        0, 0xFFFFFFFF, isMirrored);

    // Lower jaws
    //
    Head[1].RenderSpriteRotatedOffset(xPos - TileEngine.XOffset + 190.0f + static_cast<float>(mirrorOffset * 276) + HeadX,
                                      yPos - TileEngine.YOffset + 50.0f + HeadY + DrawYOffset,
                                      static_cast<float>(HeadWinkel + sin(KieferWinkel) * 10.0f) - 10.0f, -40, -10,
                                      0xFFFFFFFF, (mirrored < 0));
    // Head
    //
    Head[0].RenderSpriteRotatedOffset(xPos - TileEngine.XOffset + 180.0f + static_cast<float>(mirrorOffset * 276) + HeadX,
                                      yPos - TileEngine.YOffset + 15.0f + HeadY + DrawYOffset,
                                      static_cast<float>(HeadWinkel - sin(KieferWinkel) * 10.0f) + 10.0f, -35, 15,
                                      0xFFFFFFFF, (mirrored < 0));

    // Fore leg rendering
    //
    Leg.RenderSpriteRotatedOffset(xPos - TileEngine.XOffset - 140.0f - static_cast<float>(mirrorOffset * 270),
                                  yPos - TileEngine.YOffset + 85 + DrawYOffset,
                                  static_cast<float>(sin(AnimWinkel)) * 12.0f, 87, -25, 0xFFFFFFFF, (mirrored < 0));

    // Forearm rendering
    //
    Arm.RenderSpriteRotatedOffset(xPos - TileEngine.XOffset + 140.0f + static_cast<float>(mirrorOffset * 210),
                                  yPos - TileEngine.YOffset + 90.0f + DrawYOffset,
                                  static_cast<float>(cos(AnimWinkel)) * 12.0f, -42, -35, 0xFFFFFFFF, (mirrored < 0));

    // Flare
    if (AlreadyDrawn == false)
        if (Handlung != GEGNER::EINFLIEGEN || (Handlung == GEGNER::EINFLIEGEN && Attack == GEGNER::LAUFEN))
            if ((Handlung != GEGNER::WARTEN && Handlung != GEGNER::EXPLODIEREN) || Attack == GEGNER::LAUFEN) {
                DirectGraphics.SetAdditiveMode();
                Projectiles.LavaFlare.RenderSpriteScaledRotated(
                    xPos - 100.0f - TileEngine.XOffset - mirrorOffset * 230,
                    yPos - 55.0f - TileEngine.YOffset + DrawYOffset, 180, 180, FlareRot, 0xFF66FF66);

                Projectiles.LavaFlare.RenderSpriteScaledRotated(
                    xPos - 40.0f - TileEngine.XOffset - mirrorOffset * 230,
                    yPos - 10.0f - TileEngine.YOffset + DrawYOffset, 90, 90, FlareRot * 2, 0xFF88AAFF);
                DirectGraphics.SetColorKeyMode();
            }

    // Show arrows
    if (Handlung == GEGNER::WARTEN) {
        if (AdvanceDrawEffects)
            ArrowCount -= Timer.sync(0.2f);
        if (ArrowCount < 0.0f)
            ArrowCount = 2.0f;

        if (static_cast<int>(ArrowCount) % 2 == 0)
            HUD.Arrow.RenderMirroredSprite(xPos - TileEngine.XOffset + 50.0f,
                                           yPos - TileEngine.YOffset - 30.0f, 0xFF00FF00, false, true);
    }

    AlreadyDrawn = true;
}

// --------------------------------------------------------------------------------------
// Calculate the angle of the head towards the player
// --------------------------------------------------------------------------------------

void GegnerDrache::ComputeHeadWinkel() {
    if (HeadLocked == true)
        return;

    float ydiv = (pAim->ypos + 40) - yPos;
    if (ydiv == 0.0f)
        ydiv = 0.00001f;

    if (BlickRichtung == DirectionEnum::RECHTS) {
        float xdiv = (pAim->xpos + 35) - (xPos + 210);
        // DKS - converted to float:
        // HeadWinkel = (float)atan(xdiv / ydiv) * 180.0f / PI - 90.0f;
        HeadWinkel = RadToDeg(atanf(xdiv / ydiv)) - 90.0f;
    } else {
        float xdiv = (pAim->xpos + 35) - (xPos - 80);
        // DKS - converted to float:
        // HeadWinkel = -(float)atan(xdiv / ydiv) * 180.0f / PI - 82.0f;
        HeadWinkel = -RadToDeg(atanf(xdiv / ydiv)) - 82.0f;
    }

    HeadWinkel = std::clamp(HeadWinkel, -90.0f, 90.0f);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerDrache::DoKI() {
    if (Handlung == -1)
        return;

    const auto arena = TileEngine.HorizontalPlayfieldAt(static_cast<float>(Value1), true);
    const float exitLeft = arena.left - 500.0f;
    const float exitRight = arena.right + 360.0f;
    // The rider surface and attack hitbox follow simulation even when both cameras look away.
    UpdatePose();
    // Draw the health bar
    if (Value2 == 0 && Handlung != GEGNER::NOTVISIBLE && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(7000, Energy);

    // Center level detail on the dragon as soon as it becomes visible
    if (Value2 == 0 && Active == true && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        TileEngine.ScrollBossArena(static_cast<float>(Value1), yPos);
        xPos = exitLeft;
        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
    }

    // Boss does not blink as long as the remaining enemies
    if (DamageTaken > 0.0f)
        DamageTaken -= Timer.sync(100.0f);  // Fade the red damage flash
    else
        DamageTaken = 0.0f;  // or clear it completely

    // Does the dragon have no more energy? then it explodes
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN && Destroyable == true) {
        Player[0].Score += 10000;
        Handlung = GEGNER::EXPLODIEREN;
        Attack = GEGNER::LAUFEN;
        yAcc = -1.0f;
        AnimCount = 50.0f;
        ShotDelay = 1.0f;
        Energy = 100.0f;
        HeadLocked = true;

        // Destroy all the other mini-dragons
        for (auto& enemy: Gegner.enemies) {
            if (enemy->GegnerArt == MINIDRAGON)
                enemy->Energy = 0.0f;
        }

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);
    }

    if (!(Handlung == GEGNER::EINFLIEGEN && Attack == GEGNER::STEHEN))
        AnimWinkel += Timer.sync(0.2f);

    while (AnimWinkel > TWO_PI)
        AnimWinkel -= TWO_PI;

    // Calculate head angles
    ComputeHeadWinkel();

    // Update the current action
    switch (Handlung) {
        // Wait until the Hurrican jumps up
        case GEGNER::WARTEN: {
            if (KieferWinkel > HALF_PI)
                KieferWinkel -= Timer.sync(5.0f);
            else
                KieferWinkel = HALF_PI;

            if (HeadWinkel > -50)
                HeadWinkel -= Timer.sync(25.0f);
            else
                HeadWinkel = -50;

            // Smoking
            AnimCount -= 1.0f;
            if (AnimCount < 0.0f) {
                AnimCount = 5.0f;
                PartikelSystem.PushPartikel(xPos - 100.0f + static_cast<float>(GetRandom(300)),
                                            yPos + DrawYOffset + static_cast<float>(GetRandom(100)), SMOKEBIG);
            }

            AnimWinkel = 0;
            BlickRichtung = DirectionEnum::LINKS;

            // Check if the player is on it
            PlattformTest(GegnerRect[GegnerArt]);

            // Wait until all players stand on it
            bool alledrauf = true;

            for (int p = 0; p < NUMPLAYERS; p++)
                if (Player[p].Handlung != PlayerActionEnum::TOT &&
                        (Player[p].AufPlattform != this ||
                        Player[p].Handlung == PlayerActionEnum::RADELN ||
                        Player[p].Handlung == PlayerActionEnum::RADELN_FALL))
                    alledrauf = false;

            if (alledrauf == true) {
                SoundManager.PlayWave(100, 128, 6000, SOUND::EXPLOSION1);
                SoundManager.PlayWave(100, 128, 8000, SOUND::ROCKET);
                SoundManager.PlayWave(100, 128, 11025, SOUND::ROCKET);
                Handlung = GEGNER::AUSFAHREN;
                xAcc = -2.0f;
                yAcc = -0.2f;

                for (int p = 0; p < NUMPLAYERS; p++) {
                    Player[p].DoFesteAktion = true;
                    Player[p].FesteAktion = -1;
                    Player[p].CanBeDamaged = false;
                }
            }
        } break;

        case GEGNER::AUSFAHREN: {
            PlattformTest(GegnerRect[GegnerArt]);

            if (HeadWinkel < 30.0f)
                HeadWinkel += Timer.sync(3.0f);

            if (KieferWinkel < PI)
                KieferWinkel += Timer.sync(0.5f);

            if (xPos < exitLeft) {
                xPos = exitLeft;
                xSpeed = 0.0f;
                ySpeed = 0.0f;
                xAcc = 0.0f;
                yAcc = 0.0f;
                Handlung = -1;

                NewStage = Stage + 1;

                for (int p = 0; p < NUMPLAYERS; p++) {
                    Player[p].FesteAktion = -1;
                    Player[p].DoFesteAktion = true;
                }

                StageClear();
                return;
            }
        } break;

        // Players are initially on Dragon
        case GEGNER::EINFLIEGEN: {
            if (Attack != GEGNER::STEHEN) {
                for (int p = 0; p < NUMPLAYERS; p++) {
                    Player[p].xpos = xPos + 40.0f + p * 30.0f;
                    Player[p].ypos = yPos - 65.0f + DrawYOffset;
                    Player[p].Blickrichtung = DirectionEnum::LINKS;
                    Player[p].AufPlattform = this;
                }
            }

            // Smoking
            if (PlayerAbstand(true) < 1000)
                AnimCount -= 1.0f;

            if (Attack == GEGNER::STEHEN)
                PlattformTest(GegnerRect[GegnerArt]);

            if (AnimCount < 0.0f) {
                AnimCount = 15.0f;
                PartikelSystem.PushPartikel(xPos - 120.0f + static_cast<float>(GetRandom(300)),
                                            yPos + static_cast<float>(GetRandom(100)) + DrawYOffset, SMOKEBIG);

                if (Attack != GEGNER::STEHEN && GetRandom(4) == 0) {
                    PartikelSystem.PushPartikel(xPos - 120.0f + static_cast<float>(GetRandom(300)),
                                                yPos + static_cast<float>(GetRandom(100)) + DrawYOffset,
                                                EXPLOSION_MEDIUM2);
                    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
                }
            }

            switch (Attack) {
                // Normally flying
                case GEGNER::LAUFEN: {
                    static float off = 0.0f;

                    off += Timer.sync(0.5f);

                    if (off > TWO_PI)
                        off -= TWO_PI;

                    DrawYOffset = static_cast<float>(sin(off)) * 8.0f;

                    if (Energy > 100.0f)
                        Energy -= Timer.sync(85.0f);
                    else {
                        yAcc = 2.0f;
                        Attack = GEGNER::LAUFEN2;
                    }
                } break;

                // Falling
                case GEGNER::LAUFEN2: {
                    if (DrawYOffset > 0.0f)
                        DrawYOffset -= Timer.sync(1.0f);
                    else
                        DrawYOffset = 0.0f;

                    if (ySpeed > 0.0f &&
                        TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]) & BLOCKWERT_WAND) {
                        ySpeed *= -0.3f;

                        for (int i = 0; i < 30; i++)
                            PartikelSystem.PushPartikel(xPos - 100.0f + static_cast<float>(GetRandom(260)),
                                                        yPos + 120.0f - static_cast<float>(GetRandom(10)),
                                                        SNOWFLUSH);

                        // Not to jump further?
                        if (ySpeed > -0.5f) {
                            ySpeed = 0.0f;
                            yAcc = 0.0f;
                            Attack = GEGNER::LAUFEN3;
                            xAcc = 2.0f;
                            SmokeCount = 0.0f;
                            HeadLocked = true;
                        }
                    }
                } break;

                // Slides
                case GEGNER::LAUFEN3: {
                    if (KieferWinkel < HALF_PI)
                        KieferWinkel += Timer.sync(0.1f);
                    else
                        KieferWinkel = HALF_PI;

                    if (HeadWinkel > -70.0f)
                        HeadWinkel -= Timer.sync(2.0f);
                    else
                        HeadWinkel = -70.0f;

                    SmokeCount -= Timer.sync(1.0f);

                    if (SmokeCount < 0.0f) {
                        SmokeCount = 0.2f;
                        PartikelSystem.PushPartikel(xPos - 100.0f + static_cast<float>(GetRandom(260)),
                                                    yPos + 120.0f, SNOWFLUSH);
                    }

                    // Remaining?
                    if (xSpeed > 0.0f) {
                        xSpeed = 0.0f;
                        xAcc = 0.0f;
                        Attack = GEGNER::STEHEN;

                        for (int p = 0; p < NUMPLAYERS; p++)
                            Player[p].DoFesteAktion = false;

                        SoundManager.PlaySong(MUSIC::STAGEMUSIC, false);
                    }
                } break;

                // Stay there and smoke
                case GEGNER::STEHEN: {
                    if (KieferWinkel > HALF_PI)
                        KieferWinkel -= Timer.sync(0.1f);
                    else
                        KieferWinkel = HALF_PI;

                    if (HeadWinkel > -70.0f)
                        HeadWinkel -= Timer.sync(2.0f);
                    else
                        HeadWinkel = -70.0f;
                } break;
            }

        } break;

        // Explosive
        case GEGNER::EXPLODIEREN: {
            AnimWinkel = 0.0f;
            Energy = 100.0f;

            // Explosions
            ShotDelay -= Timer.sync(1.0f);
            if (ShotDelay < 0.0f) {
                ShotDelay = 0.5f;

                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
                PartikelSystem.PushPartikel(xPos - 100.0f + static_cast<float>(GetRandom(500)),
                                            yPos + 20.0f + static_cast<float>(GetRandom(80)), EXPLOSION_MEDIUM2);

                if (GetRandom(3) == 0)
                    PartikelSystem.PushPartikel(xPos - 100.0f + static_cast<float>(GetRandom(500)),
                                                yPos + 20.0f + static_cast<float>(GetRandom(80)), EXPLOSION_BIG);
            }

            switch (Attack) {
                case GEGNER::LAUFEN: {
                    // Head down and mouth open
                    if (HeadWinkel > -70.0f)
                        HeadWinkel -= Timer.sync(5.0f);

                    if (KieferWinkel < 30.0f)
                        HeadWinkel += Timer.sync(1.0f);

                    // xReduction in speed
                    if (xSpeed < 0.0f)
                        xAcc = 1.0f;
                    if (xSpeed > 0.0f)
                        xAcc = -1.0f;

                    // Far enough upstairs? then drop down
                    if (yPos < StartPosY - 400.0f) {
                        xPos = Value1 + 450.0f;
                        xAcc = 0.0f;
                        yAcc = 0.0f;
                        xSpeed = 0.0f;
                        ySpeed = 40.0f;
                        HeadX = 0.0f;
                        HeadY = 0.0f;
                        HeadLocked = true;
                        HeadWinkel = 75.0f;
                        KieferWinkel = 0.0f;
                        Destroyable = false;
                        Attack = GEGNER::LAUFEN2;
                    }
                } break;

                case GEGNER::LAUFEN2: {
                    BlickRichtung = DirectionEnum::LINKS;

                    // Then wait for the Hurrican to rise.
                    if (yPos > StartPosY + 295.0f && ySpeed > 0.0f) {
                        for (int i = 0; i < 30; i++)
                            PartikelSystem.PushPartikel(xPos - 120.0f + static_cast<float>(GetRandom(300)),
                                                        yPos + 80.0f, SMOKEBIG);

                        ShakeAtCenter(5.0f);
                        SoundManager.PlayWave(100, 128, 10000, SOUND::DOORSTOP);

                        xSpeed = 0.0f;
                        ySpeed = 0.0f;
                        xAcc = 0.0f;
                        yAcc = 0.0f;
                        Handlung = GEGNER::WARTEN;
                        ArrowCount = 2.0f;
                        yPos = StartPosY + 295.0f;
                    }
                } break;
            }  // switch (Attacke)
        } break;

        case GEGNER::NOTVISIBLE:  // Wait for the camera to center on the arena
        {
            StartPosY = yPos - 25.0f;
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
            Energy = 7000;
            DamageTaken = 0.0f;

            // Flying by at least once?
            if (TileEngine.pDragonHack->GetState() == DragonState::FLY)
                seenFlyby = true;

            // Flying past behind?
            if (TileEngine.pDragonHack->GetState() == DragonState::WAIT && seenFlyby) {
                delete TileEngine.pDragonHack;
                TileEngine.pDragonHack = nullptr;

                Handlung = GEGNER::AUSWAHL;
            }
        } break;

        // Select which action is made
        case GEGNER::AUSWAHL: {
            HeadLocked = false;

            // What does our little dragon do next?
            int newmove = GetRandom(3);

            switch (newmove) {
                // Flying over players and doing an action?
                case 0: {
                    Handlung = GEGNER::LAUFEN;

                    if (xPos < Value1)
                        BlickRichtung = DirectionEnum::LINKS;
                    else
                        BlickRichtung = DirectionEnum::RECHTS;

                    xPos = BlickRichtung == DirectionEnum::LINKS ? arena.left - 380.0f : arena.right + 580.0f;
                    yPos = StartPosY - 80.0f;
                    xSpeed = -15.0f * Direction::asInt(BlickRichtung);
                    ySpeed = 5.0f;
                    yAcc = -0.1f;

                    // Determine what he does while flying over
                    int j = GetRandom(2);

                    switch (j) {
                        // Spitting fire
                        case 0: {
                            Attack = GEGNER::SCHIESSEN;
                            KieferWinkel = 0.0;
                            AnimCount = PI - 1.0f;
                        } break;

                        // Lay eggs =
                        case 1: {
                            Attack = GEGNER::BOMBARDIEREN;
                            KieferWinkel = 0.0;
                            AnimCount = 10.0f;
                        } break;
                    }
                } break;

                // Passing and throwing things off =
                case 1: {
                    Handlung = GEGNER::LAUFEN2;

                    if (xPos < Value1)
                        BlickRichtung = DirectionEnum::LINKS;
                    else
                        BlickRichtung = DirectionEnum::RECHTS;

                    xPos = BlickRichtung == DirectionEnum::LINKS ? arena.left - 380.0f : arena.right + 580.0f;
                    yPos = StartPosY + 50.0f;
                    xSpeed = -50.0f * Direction::asInt(BlickRichtung);
                    ySpeed = 0.0f;
                    yAcc = 0.0f;

                    // FIXME
#if 0
                    // Determine what he does while flying over
                    int j = GetRandom(2);
#else
                    // REMOVE
                    int j = 0;
#endif
                    switch (j) {
                        // Become a searcher.
                        case 0: {
                            Attack = GEGNER::BOMBARDIEREN;
                            KieferWinkel = 0.0;
                            AnimCount = PI - 1.0f;
                            ShotDelay = 0.0f;
                        } break;

                        case 1: {
                        } break;
                    }
                } break;

                // Come in at the side
                case 2: {
                    Handlung = GEGNER::LAUFEN3;
                    Attack = GEGNER::EINFLIEGEN;
                    ShotCount = 2 + GetRandom(2);

                    if (xPos < Value1)
                        Position = DirectionEnum::RECHTS;
                    else
                        Position = DirectionEnum::LINKS;

                    yPos = StartPosY + 50.0f + static_cast<float>(GetRandom(50));

                    KieferWinkel = HALF_PI;
                    xSpeed = 0.0f;
                    ySpeed = 0.0f;
                    xAcc = 0.0f;
                    yAcc = 0.0f;
                    AnimCount = 0.0f;
                }
            }
        } break;

        case GEGNER::LAUFEN: {
            // Behaviour different depending on the "negotiation"
            switch (Attack) {
                // Shooting fireballs
                case GEGNER::SCHIESSEN: {
                    KieferWinkel += Timer.sync(0.75f);
                    while (KieferWinkel > TWO_PI)
                        KieferWinkel -= TWO_PI;

                    AnimCount += Timer.sync(0.75f);

                    while (AnimCount > TWO_PI) {
                        AnimCount -= TWO_PI;

                        if (BlickRichtung == DirectionEnum::RECHTS) {
                            WinkelUebergabe = 90 - HeadWinkel;
                            Projectiles.PushProjectile(xPos + 240.0f + HeadWinkel / 2.0f,
                                                       yPos + 50.0f - HeadWinkel / 2.0f, FIREBALL_BIG);
                        } else {
                            WinkelUebergabe = 270.0f + HeadWinkel;
                            Projectiles.PushProjectile(xPos - 110.0f - HeadWinkel / 2.0f,
                                                       yPos + 50.0f - HeadWinkel / 2.0f, FIREBALL_BIG);
                        }

                        SoundManager.PlayWave(100, 128, 8000 + SDL_rand(2000), SOUND::FIREBALL);
                    }

                } break;

                // Shooting fireballs
                case GEGNER::BOMBARDIEREN: {
                    if (xPos + 100.0f - mirrorOffset > arena.left &&
                        xPos + 100.0f - mirrorOffset < arena.right)
                        AnimCount -= Timer.sync(1.0f);

                    if (AnimCount < 0.0f) {
                        AnimCount = 25.0f;
                        Gegner.PushGegner(xPos + 100.0f - mirrorOffset, yPos + 80.0f, MINIDRAGON, 0, 99, false, false);
                    }
                } break;
            }

            // Arriving at the edge? Then choose another action again
            if ((xSpeed > 0.0f && xPos > exitRight) || (xSpeed < 0.0f && xPos < exitLeft))
                Handlung = GEGNER::AUSWAHL;

        } break;

        // Do you slip by?
        case GEGNER::LAUFEN2: {
            // Behaviour different depending on the "negotiation"
            switch (Attack) {
                // Become a searcher.
                case GEGNER::BOMBARDIEREN: {
                    // Missiles dropping enemy
                    if (xPos + 100.0f - mirrorOffset > arena.left + 50.0f &&
                        xPos + 100.0f - mirrorOffset < arena.right - 40.0f)
                        ShotDelay -= Timer.sync(1.0f);

                    if (ShotDelay < 0.0f) {
                        ShotDelay = 3.0f;
                        Gegner.PushGegner(xPos + 100.0f - mirrorOffset, yPos + 80.0f, FETTERAKETE, 0, 99, false, false);
                    }

                    // Leaves of spawn
                    AnimCount -= Timer.sync(1.0f);
                    if (AnimCount < 0.0f) {
                        AnimCount = 0.3f;
                        if (BlickRichtung == DirectionEnum::RECHTS) {
                            WinkelUebergabe = 180.0f;

                            if (xPos > arena.left)
                                PartikelSystem.PushPartikel(arena.left + 10.0f,
                                                            TileEngine.YOffset + static_cast<float>(GetRandom(RENDERHEIGHT)),
                                                            BLATT2);

                            for (int p = 0; p < NUMPLAYERS; p++)
                                Player[p].xpos += Timer.sync(8.0f);
                        } else {
                            WinkelUebergabe = 0.0f;

                            if (xPos < arena.right - 90.0f)
                                PartikelSystem.PushPartikel(arena.right,
                                                            TileEngine.YOffset + static_cast<float>(GetRandom(RENDERHEIGHT)),
                                                            BLATT2);

                            for (int p = 0; p < NUMPLAYERS; p++)
                                Player[p].xpos -= Timer.sync(8.0f);
                        }
                    }
                } break;
            }

            // Arriving at the edge? Then choose another action again
            if ((xSpeed > 0.0f && xPos > exitRight) || (xSpeed < 0.0f && xPos < exitLeft))
                Handlung = GEGNER::AUSWAHL;

        } break;

        // Come in at the side
        case GEGNER::LAUFEN3: {
            // What attack exactly does the dragon make?
            switch (Attack) {
                // Come in?
                case GEGNER::EINFLIEGEN: {
                    if (Position == DirectionEnum::RECHTS) {
                        xPos = arena.left - 300.0f;
                        xPos += static_cast<float>(sin(AnimCount)) * 150.0f;
                    } else {
                        xPos = arena.right + 100.0f;
                        xPos -= static_cast<float>(sin(AnimCount)) * 150.0f;
                    }

                    // Arrive?
                    if (AnimCount >= HALF_PI) {
                        // Already at exactly the right point? Then switch to attack
                        if (AnimCount == HALF_PI) {
                            Attack = GEGNER::SCHIESSEN;
                        } else
                            AnimCount = HALF_PI;
                    } else
                        AnimCount += Timer.sync(0.075f);
                } break;

                // Opening jaws
                case GEGNER::SCHIESSEN: {
                    KieferWinkel -= Timer.sync(0.5f);

                    // Open jaws? then shoot heads
                    if (KieferWinkel < -HALF_PI) {
                        KieferWinkel = -HALF_PI;
                        Attack = GEGNER::VERFOLGEN;

                        HeadLocked = true;

                        // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                        // HeadXSpeed =  (float)cos(HeadWinkel / 180.0f * PI) * (40.0f + 10.0f * (Skill)) * Position;
                        // HeadYSpeed = -(float)sin(HeadWinkel / 180.0f * PI) * (30.0f +  8.0f * (Skill));
                        HeadXSpeed = cos_deg(HeadWinkel) * (40.0f + 10.0f * (Skill)) * Direction::asInt(Position);
                        HeadYSpeed = -sin_deg(HeadWinkel) * (30.0f + 8.0f * (Skill));

                        if (Position == DirectionEnum::LINKS && HeadXSpeed > -0.1f)
                            HeadXSpeed = -0.01f;

                        if (Position == DirectionEnum::RECHTS && HeadXSpeed < 0.1f)
                            HeadXSpeed = 0.01f;
                    }
                } break;

                // Head shoots at players
                case GEGNER::VERFOLGEN: {
                    RECT_struct colliderect;

                    colliderect.top = 30;
                    colliderect.bottom = 50;
                    colliderect.left = 40;
                    colliderect.right = 50;

                    bool PlayerHit = false;

                    HeadX += Timer.sync(HeadXSpeed);
                    HeadY += Timer.sync(HeadYSpeed);

                    for (int p = 0; p < NUMPLAYERS; p++)
                        if (SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], Player[p].xpos, Player[p].ypos,
                                            colliderect) == true) {
                            ShotCount = 0;
                            PlayerHit = true;
                            Player[p].DamagePlayer(500.0f);
                        }

                    // Head on the floor? Then sound, spark, speed flip and just wait.
                    if ((HeadYSpeed > 0.0f && yPos + 50 + HeadY > StartPosY + 380.0f) ||
                        (HeadXSpeed > 0.0f && xPos + HeadX > arena.right - 240.0f) ||
                        (HeadXSpeed < 0.0f && xPos + HeadX < arena.left + 100.0f) ||
                        PlayerHit == true) {
                        Attack = GEGNER::SCHLIESSEN;
                        AnimCount = 4.0f;
                        KieferWinkel = HALF_PI;
                        SoundManager.PlayWave(100, 128, 10000 + SDL_rand(1000), SOUND::KLONG);
                        HeadYSpeed *= -1;
                        HeadXSpeed *= -1;

                        for (int i = 0; i < 30; i++)
                            PartikelSystem.PushPartikel(xPos + HeadX + 220.0f + static_cast<float>(GetRandom(20)) +
                                                            mirrorOffset * 275.0f,
                                                        yPos + HeadY + 70.0f + static_cast<float>(GetRandom(20)), FUNKE);
                    }

                } break;

                case GEGNER::SCHLIESSEN: {
                    if (AnimCount > 0.0f)
                        AnimCount -= Timer.sync(1.0f);

                    else {
                        AnimCount = 0.0f;
                        HeadX += Timer.sync(HeadXSpeed);
                        HeadY += Timer.sync(HeadYSpeed);

                        // Head back to starting position?
                        if (HeadY < 0.0f &&
                            ((HeadXSpeed < 0.0f && HeadX < 0.0f) || (HeadXSpeed > 0.0f && HeadX > 0.0f))) {
                            HeadLocked = false;

                            // Snap it again?
                            ShotCount--;

                            if (ShotCount > 0)
                                Attack = GEGNER::SCHIESSEN;
                            else
                            // Or withdraw again?
                            {
                                AnimCount = HALF_PI;
                                Attack = GEGNER::EINFLIEGEN2;
                            }
                        }
                    }
                } break;

                case GEGNER::EINFLIEGEN2: {
                    if (Position == DirectionEnum::RECHTS) {
                        xPos = arena.left - 300.0f;
                        xPos += static_cast<float>(sin(AnimCount)) * 150.0f;
                    } else {
                        xPos = arena.right + 100.0f;
                        xPos -= static_cast<float>(sin(AnimCount)) * 150.0f;
                    }

                    // Arrive?
                    AnimCount -= Timer.sync(0.075f);
                    if (AnimCount <= -HALF_PI)
                        Handlung = GEGNER::AUSWAHL;
                } break;

            }  // switch(Attack)
        } break;

        default:
            break;
    }  // switch

    // Did the dragon hit the Hurrican?
    // Test whether the player has touched the boss
    if (Destroyable == true)
        TestDamagePlayers(Timer.sync(5.0f));

    // Generate particles at the nozzle
    SmokeCount -= Timer.sync(1.0f);

    if (Handlung != GEGNER::EINFLIEGEN || (Handlung == GEGNER::EINFLIEGEN && Attack == GEGNER::LAUFEN))

        if ((Handlung != GEGNER::WARTEN && Handlung != GEGNER::EXPLODIEREN) || Attack == GEGNER::LAUFEN)
            if (SmokeCount < 0.0f) {
                SmokeCount = 0.2f;

                if (BlickRichtung == DirectionEnum::LINKS) {
                    WinkelUebergabe = 1.0f;
                    PartikelSystem.PushPartikel(xPos + 180.0f, yPos + 9.0f + DrawYOffset, DRACHE_SMOKE);
                } else {
                    WinkelUebergabe = 0.0f;
                    PartikelSystem.PushPartikel(xPos - 40.0f, yPos + 9.0f + DrawYOffset, DRACHE_SMOKE);
                }
            }

    // Turning flares
    FlareRot += Timer.sync(1.0f);

    clampAngle(FlareRot);

    // Tail animation
    if (!(Handlung == GEGNER::EINFLIEGEN && Attack == GEGNER::STEHEN))
        TailSinus += Timer.sync(1.0f);

    while (TailSinus > TWO_PI)
        TailSinus -= TWO_PI;
}

// --------------------------------------------------------------------------------------
// Dragon Explodes
// --------------------------------------------------------------------------------------

void GegnerDrache::GegnerExplode() {}
