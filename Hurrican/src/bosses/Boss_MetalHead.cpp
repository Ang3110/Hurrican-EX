// --------------------------------------------------------------------------------------
// Metal Head
//
// The skull rises from the scrap heap in the cave.
// The turbine can draw the player toward the skull.
//
// The neck uses separate segments, as in the console games.
// --------------------------------------------------------------------------------------

#include "Boss_MetalHead.hpp"
#include "Tileengine.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerMetalHead::GegnerMetalHead(int Wert1, int Wert2, bool Light) :
    ShotCount(0),
    KieferSpeed(10.0f),
    KieferPos(0.0f),
    TurbineOff(0.0f),
    Eye_Alpha(0.0f),
    Eye_Winkel(0.0f),
    SmokeCount(0.0f),
    GunWinkel(0.0f),
    Moving(false),
    Turbine_dran(true)
{
    Handlung = GEGNER::NOTVISIBLE;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 4000;
    ChangeLight = Light;
    Destroyable = false;
    Value1 = Wert1;
    Value2 = Wert2;
    TestBlock = false;
    OwnDraw = true;

    ShotDelay = 0.0f;

    g_Fahrstuhl_Speed = 0.0f;

    // Load additional sprites
    //
    Kiefer.LoadImage("metalhead_kiefer.png", 102, 153, 102, 153, 1, 1);
    Kiefer2.LoadImage("metalhead_kiefer2.png", 131, 88, 131, 88, 1, 1);
    Turbine.LoadImage("metalhead_turbine.png", 98, 49, 98, 49, 1, 1);
    Turbine2.LoadImage("metalhead_turbine2.png", 98, 49, 98, 49, 1, 1);
    HalsGfx.LoadImage("metalhead_halsteil.png", 56, 16, 56, 16, 1, 1);
    Flare.LoadImage("giantspiderflare.png", 128, 128, 128, 128, 1, 1);
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

// Keep the 25 breakup points in world space. Space the visible ribs along
// the curve so the central shaft stays connected when the head stretches.
void GegnerMetalHead::DrawNeck(int last) {
    constexpr float pitch = 10.0f;
    float next = 0.0f;
    for (int i = 0; i < last; ++i) {
        const auto &a = Hals[i];
        const auto &b = Hals[i + 1];
        const float dx = b.x - a.x, dy = b.y - a.y;
        const float length = std::hypot(dx, dy);
        for (; next < length; next += pitch) {
            const float t = next / length;
            HalsGfx.RenderSpriteRotated(a.x + t * dx - TileEngine.XOffset, a.y + t * dy - TileEngine.YOffset,
                                        a.w + t * (b.w - a.w), 0xFFFFFFFF);
        }
        next -= length;
    }
}

void GegnerMetalHead::DoDraw() {
    if (AlreadyDrawn == true)
        return;

    // Skip the intact sprite during the explosion
    if (Handlung == GEGNER::EXPLODIEREN) {
        // Spin the detached head
        //
        if (AnimEnde > MAXWIRBEL - 5)
            pGegnerGrafix[GegnerArt]->RenderSpriteRotated(xPos - TileEngine.XOffset,
                                                          yPos - TileEngine.YOffset, Eye_Alpha / PI * 180.0f,
                                                          0xFFFFFFFF);
        else if (AdvanceDrawEffects && !TileEngine.IsCoopSplit()) {
            xSpeed = 0.0f;
            ySpeed = 0.0f;
            xPos = TileEngine.XOffset;
            yPos = TileEngine.YOffset;
        }

        DrawNeck(AnimEnde);
        return;
    }

    D3DCOLOR Color;

    int Wert = 255 - (static_cast<int>(DamageTaken));

    if (Turbine_dran == false) {
        Color = D3DCOLOR_RGBA(255, Wert, Wert, 255);
    } else
        Color = D3DCOLOR_RGBA(255, 255, 255, 255);

    Kiefer.RenderSprite(xPos - TileEngine.XOffset + 87.0f, yPos - TileEngine.YOffset + 107.0f + KieferPos,
                        Color);

    // Rise out of the pedestal and enter the skull horizontally at its
    // rear socket. Both control points follow the current pose.
    const glm::vec2 base(Value1 + 6.0f, Value2 + 432.0f);
    const glm::vec2 socket(xPos + 42.0f, yPos + 92.0f);
    // While the skull is still below the floor, leave a curved length of
    // neck above the collar. Let that bend follow the socket as it rises.
    const glm::vec2 lower(base.x, base.y - std::max(112.0f, (base.y - socket.y) * 0.42f));
    const glm::vec2 upper(glm::mix(base.x, socket.x, 0.55f), std::min(socket.y, base.y - 62.0f));
    for (int i = 0; i < MAXWIRBEL; ++i) {
        const float t = static_cast<float>(i) / (MAXWIRBEL - 1);
        const auto middle = glm::mix(lower, upper, t);
        const auto a = glm::mix(glm::mix(base, lower, t), middle, t);
        const auto b = glm::mix(middle, glm::mix(upper, socket, t), t);
        const auto pos = glm::mix(a, b, t) - glm::vec2(28.0f, 8.0f);  // sprite pivot
        Hals[i] = {pos.x, pos.y, 90.0f + RadToDeg(std::atan2(b.y - a.y, b.x - a.x))};
    }
    DrawNeck(MAXWIRBEL - 1);

    // Draw the orange glow while the turbine runs
    //
    if (Handlung == GEGNER::SPECIAL2) {
        // Fade the glow in and out
        //
        int a = AnimPhase;

        if (a > 1500) {
            a = a - 1500;
            if (a > 255)
                a = 255;

            a = 255 - a;
        }

        else if (a > 255)
            a = 255;

        DirectGraphics.SetAdditiveMode();
        Turbine2.RenderSprite(xPos - TileEngine.XOffset + 20.0f, yPos - TileEngine.YOffset + 130.0f,
                              D3DCOLOR_RGBA(255, 144, 80, a));
        DirectGraphics.SetColorKeyMode();
    }

    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset, yPos - TileEngine.YOffset, Color);

    if (Turbine_dran == true) {
        Color = D3DCOLOR_RGBA(255, Wert, Wert, 255);
        Turbine.RenderSpriteRotatedOffset(xPos - TileEngine.XOffset + 85.0f + TurbineOff,
                                          yPos - TileEngine.YOffset + 202.0f, 360 - GunWinkel, -30, 0, Color);
    }

    if (Turbine_dran == true)
        Color = D3DCOLOR_RGBA(255, 255, 255, 255);

    Kiefer2.RenderSprite(xPos - TileEngine.XOffset + 78.0f, yPos - TileEngine.YOffset + 180.0f + KieferPos,
                         Color);

    // Draw the glow around the eye
    if (AlreadyDrawn == false) {
        int a = static_cast<int>(Eye_Alpha);
        DirectGraphics.SetAdditiveMode();
        Flare.RenderSpriteRotated(xPos + 100.0f - TileEngine.XOffset, yPos + 50.0f - TileEngine.YOffset,
                                  Eye_Winkel, D3DCOLOR_RGBA(255, 255, 255, a));
        AlreadyDrawn = true;
    }

    DirectGraphics.SetColorKeyMode();
}

// --------------------------------------------------------------------------------------
// Choose the next attack position
// --------------------------------------------------------------------------------------

void GegnerMetalHead::MoveToAttack(float x, float y, Attack next) {
    // A slam can interrupt any part of the previous volley.
    attack = next;
    jaw.reset();
    KieferPos = TurbineOff = 0.0f;
    ShotCount = 0;
    ShotDelay = 0.0f;
    Destroyable = !Turbine_dran;
    Moving = true;
    NewX = x;
    NewY = y;

    xSpeed = ySpeed = 0.0f;

    if (xPos < x)
        xSpeed = 10.0f;
    if (xPos > x)
        xSpeed = -10.0f;
    if (yPos < y)
        ySpeed = 10.0f;
    if (yPos > y)
        ySpeed = -10.0f;

    Handlung = GEGNER::SCHIESSEN;
}

// --------------------------------------------------------------------------------------
// Compute the gun angle
// --------------------------------------------------------------------------------------

void GegnerMetalHead::WinkelToPlayer() {

    float ydiv = (pAim->ypos + 40) - (yPos + 200);
    if (ydiv == 0.0f)
        ydiv = 0.00001f;

    float xdiv = (pAim->xpos + 35) - (xPos + 100);
    // DKS - converted to float, used new macros:
    // neww = (float)atan(ydiv / xdiv) * 180.0f / PI;
    float neww;

    if (jaw.phase() != MetalHeadJaw::Phase::Firing)
        neww = 0.0f;
    else {
        neww = RadToDeg(atanf(ydiv / xdiv));
        neww = std::clamp(neww, -20.0f, 50.0f);
    }

    if (GunWinkel < neww)
        GunWinkel += Timer.sync(8.0f);

    if (GunWinkel > neww)
        GunWinkel -= Timer.sync(8.0f);
}

// --------------------------------------------------------------------------------------
// Moven
// --------------------------------------------------------------------------------------

void GegnerMetalHead::DoMove() {
    if (xSpeed < 0.0f && NewX > xPos) {
        xSpeed += Timer.sync(1.0f);

        if (xSpeed > 0.0f)
            xSpeed = 0.0f;
    }

    if (xSpeed > 0.0f && NewX < xPos) {
        xSpeed -= Timer.sync(1.0f);

        if (xSpeed < 0.0f)
            xSpeed = 0.0f;
    }

    if (ySpeed < 0.0f && NewY > yPos) {
        ySpeed += Timer.sync(1.0f);

        if (ySpeed > 0.0f)
            ySpeed = 0.0f;
    }

    if (ySpeed > 0.0f && NewY < yPos) {
        ySpeed -= Timer.sync(1.0f);

        if (ySpeed < 0.0f)
            ySpeed = 0.0f;
    }

    if (xSpeed == 0.0f && ySpeed == 0.0f) {
        Moving = false;
    }
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerMetalHead::DoKI() {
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

    if (Turbine_dran == false) {
        GegnerRect[METALHEAD].left = 140;
        GegnerRect[METALHEAD].right = 180;
        GegnerRect[METALHEAD].top = 90;
        GegnerRect[METALHEAD].bottom = 130;
    }

    // Slam down when a player moves under the head
    // Only an active attack may be interrupted. A second co-op player
    // under the jaw must not restart the same slam.
    if (Handlung == GEGNER::SCHIESSEN && yPos < static_cast<float>(Value2 + 230)) {
        for (int p = 0; p < NUMPLAYERS; ++p) {
            if (Player[p].xpos + 35 < xPos + 200) {
                ySpeed = 50.0f;
                Handlung = GEGNER::CRUSHEN;
                SoundManager.PlayWave(100, 128, 11025, SOUND::STONEFALL);
                yAcc = 10.0f;
                Moving = false;
                break;
            }
        }
    }

    if (Handlung != GEGNER::NOTVISIBLE && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(4000, Energy);

    // Activate the boss and start the music
    //
    if (Active == true && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        TileEngine.ScrollLevel(static_cast<float>(Value1), static_cast<float>(Value2),
                               TileStateEnum::SCROLLTOLOCK);  // Center the camera on the boss

        SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
    }

    // The miniboss flashes for less time than regular enemies
    if (DamageTaken > 0.0f) {
        // The attached turbine absorbs the hit
        //
        if (Turbine_dran == true) {
            // Launch the broken turbine
            //
            if (Energy < 2000.0f) {
                Turbine_dran = false;

                for (int i = 0; i < 20; i++)
                    PartikelSystem.PushPartikel(xPos + 20.0f + static_cast<float>(GetRandom(80)),
                                                yPos + 130.0f + static_cast<float>(GetRandom(20)), EXPLOSION_MEDIUM2);

                PartikelSystem.PushPartikel(xPos + 85.0f + TurbineOff,
                                            yPos + 202.0f, KAPUTTETURBINE);

                SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);
                ShakeAtCenter(3.0f);
            }
        }

        DamageTaken -= Timer.sync(10.0f);  // Fade the red damage flash
    } else
        DamageTaken = 0.0f;  // or clear it completely

    // Emit smoke and occasional sparks from the neck at low health
    if (Energy < 2500 && Handlung != GEGNER::EXPLODIEREN) {
        SmokeCount -= Timer.sync(1.0f);

        while (SmokeCount < 0.0f) {
            SmokeCount += 0.8f;

            PartikelSystem.PushPartikel(xPos + 50.0f + static_cast<float>(GetRandom(15)),
                                        yPos + 160.0f + static_cast<float>(GetRandom(4)), SMOKE3);

            if (GetRandom(3) == 0)
                PartikelSystem.PushPartikel(xPos + 40.0f + static_cast<float>(GetRandom(10)),
                                            yPos + 140.0f + static_cast<float>(GetRandom(4)), SMOKEBIG);

            // Emit a random spray of sparks
            if (GetRandom(10) == 0) {
                for (int i = 0; i < 16; i++) {
                    PartikelSystem.PushPartikel(xPos + 55.0f + static_cast<float>(GetRandom(15)),
                                                yPos + 160.0f + static_cast<float>(GetRandom(15)), FUNKE);
                    PartikelSystem.PushPartikel(xPos + 55.0f + static_cast<float>(GetRandom(15)),
                                                yPos + 160.0f + static_cast<float>(GetRandom(15)), LASERFUNKE2);
                }

                PartikelSystem.PushPartikel(xPos + 30.0f + static_cast<float>(GetRandom(20)),
                                            yPos + 140.0f, LASERFLAME);
                PartikelSystem.PushPartikel(xPos + 5.0f, yPos + 110.0f, EXPLOSIONFLARE);
                PartikelSystem.PushPartikel(xPos + 5.0f, yPos + 110.0f, EXPLOSIONFLARE);
                SoundManager.PlayWave(100, 128, 11025, SOUND::FUNKE);
            }
        }
    }

    // Set the target for turbine particles
    PartikelSystem.SetTarget(xPos + 20.0f + 110.0f, yPos + 130.0f + 55.0f);

    // Trigger the explosion when the boss runs out of health
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN) {
        Destroyable = false;
        Energy = 100.0f;
        Moving = false;
        Handlung = GEGNER::EXPLODIEREN;
        AnimEnde = MAXWIRBEL - 1;
        xSpeed = 20.0f;
        ySpeed = -30.0f;
        xAcc = 0.0f;
        yAcc = 5.0f;
        AnimCount = 8.0f;
        Eye_Alpha = TWO_PI;

        for (int p = 0; p < NUMPLAYERS; p++)
            if (Player[p].AufPlattform == this)
                Player[p].AufPlattform = nullptr;

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);

        // Launch the head in an explosion
        for (int i = 0; i < 60; i++)
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(10)),
                                        yPos + 90.0f + static_cast<float>(GetRandom(10)), FUNKE);

        PartikelSystem.PushPartikel(xPos - 40.0f, yPos + 40.0f, EXPLOSION_GIANT);

        SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);
    }

    // Rotate the eye glow
    Eye_Winkel = static_cast<float>(static_cast<int>(yPos) % 10 % 360);

    // Animate the jaw during special attacks
    //
    if (Handlung == GEGNER::SPECIAL || Handlung == GEGNER::SPECIAL2 || Handlung == GEGNER::SPECIAL3) {
        KieferSpeed -= Timer.sync(2.0f);
        KieferPos += Timer.sync(KieferSpeed);

        // Reverse at the top?
        //
        if (KieferPos < 0 && KieferSpeed < 0.0f) {
            KieferSpeed = 10.0f;
            SoundManager.PlayWave(25, 128, 10000 + SDL_rand(2000), SOUND::KLONG);

            for (int i = 0; i < 10; i++)
                PartikelSystem.PushPartikel(xPos + 130.0f + static_cast<float>(i * 4), yPos + 160.0f, LONGFUNKE);
        }
    }

    // Update the current action
    //
    if (Moving)
        DoMove();
    else
        switch (Handlung) {
            case GEGNER::CRUSHEN:
            case GEGNER::CRUSHEN2: {
                TurbineOff = 0.0f;
                if (GunWinkel > 0.0f)
                    GunWinkel -= Timer.sync(50.0f);

                if (GunWinkel < 0.0f)
                    GunWinkel += Timer.sync(50.0f);

                KieferPos = std::max(0.0f, KieferPos - Timer.sync(50.0f));

                if (yPos > Value2 + 200) {
                    xSpeed = 0.0f;
                    ySpeed = 0.0f;
                    xAcc = 0.0f;
                    yAcc = -1.0f;

                    ShakeAtCenter(5.0f);
                    SoundManager.PlayWave(100, 128, 11025, SOUND::STONEEXPLODE);

                    // Spawn a slime ball?
                    if (Handlung == GEGNER::CRUSHEN2) {
                        int size = 32;

                        switch (Skill) {
                            case SKILL_EASY:     size = 32; break;
                            case SKILL_MEDIUM:   size = 40; break;
                            case SKILL_HARD:     size = 48; break;
                            case SKILL_HURRICAN: size = 56; break;
                        }

                        Gegner.PushGegner(static_cast<float>(Value1 + 50.0f + static_cast<float>(GetRandom(550))),
                                          static_cast<float>(Value2 - 40), SCHLEIMBOLLER, size, 0, false);
                    }

                    Handlung = GEGNER::CRUSHENERHOLEN;

                    for (int i = 0; i < 20; i++)
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(180)),
                                                    yPos + 200.0f, SMOKEBIG);

                    // Crush any player still under the head
                    for (int p = 0; p < NUMPLAYERS; p++)
                        if (Player[p].xpos + 35.0f < xPos + 200.0f)
                            Player[p].DamagePlayer(500.0f);
                }
            } break;

            case GEGNER::CRUSHENERHOLEN: {
                if (ySpeed < 0.0f && yPos < Value2 + 50) {
                    ySpeed = 0.0f;
                    yAcc = 0.0f;
                    MoveToAttack(Value1 + 130.0f, static_cast<float>(Value2), Attack::Spread);
                }
            } break;

            case GEGNER::NOTVISIBLE:  // Wait for the camera to center on the arena
            {
                Handlung = GEGNER::INIT;
            } break;

            case GEGNER::INIT:  // Wait for the camera to center on the arena
            {
                if (TileEngine.Zustand == TileStateEnum::LOCKED) {
                    // Start the miniboss theme if it is not already playing
                    //
                    // DKS - Added function SongIsPlaying() to SoundManagerClass:
                    if (!SoundManager.SongIsPlaying(MUSIC::BOSS))
                        SoundManager.PlaySong(MUSIC::BOSS, false);
                    Handlung = GEGNER::EINFLIEGEN;
                }
            } break;

            case GEGNER::EINFLIEGEN:  // Raise the skull from the scrap heap
            {
                Energy = 4000;
                DamageTaken = 0.0f;

                Eye_Alpha += Timer.sync(10.0f);

                if (Eye_Alpha > 255.0f) {
                    Eye_Alpha = 255.0f;

                    MoveToAttack(Value1 + 70.0f, Value2 + 130.0f, Attack::Aimed);
                }
            } break;

            case GEGNER::SCHIESSEN: {
                if (attack == Attack::Bomb) {
                    if (GunWinkel > 0.0f)
                        GunWinkel -= Timer.sync(50.0f);

                    if (GunWinkel < 0.0f)
                        GunWinkel += Timer.sync(50.0f);
                } else
                    WinkelToPlayer();

                if (attack == Attack::Spread) {
                    yPos += Timer.sync(1.5f);
                    xPos -= Timer.sync(1.0f);
                }

                switch (jaw.phase()) {
                    case MetalHeadJaw::Phase::Opening: {
                        const bool opened = jaw.open(Timer.sync(0.2f));
                        KieferPos = jaw.amount() * 50.0f;
                        TurbineOff = jaw.amount() * 30.0f;
                        if (opened) {
                            Destroyable = true;
                            if (Turbine_dran) {
                                GegnerRect[GegnerArt].left = static_cast<int>(85.0f + TurbineOff);
                                GegnerRect[GegnerArt].top = 210;
                                GegnerRect[GegnerArt].right = GegnerRect[GegnerArt].left + Turbine.itsXFrameSize;
                                GegnerRect[GegnerArt].bottom = GegnerRect[GegnerArt].top + Turbine.itsYFrameSize + 20;

                                if (attack == Attack::Aimed)
                                    ShotCount = GetRandom(4) + 4;
                                else
                                    ShotCount = 15;

                                ShotDelay = 5.0f;
                            } else {
                                ShotCount = 100;
                                ShotDelay = 1.0f;
                            }
                        }

                    } break;

                    case MetalHeadJaw::Phase::Firing: {
                        // DKS - sin(pi/2) is 1.0, so I am optimizing this math:
                        // if (TurbineOff < (float)sin(PI / 2.0f) * 30.0f)
                        //    TurbineOff += Timer.sync(5.0f);
                        // else
                        //    TurbineOff = (float)sin(PI / 2.0f) * 30.0f;
                        if (TurbineOff < 30.0f)
                            TurbineOff += Timer.sync(5.0f);
                        else
                            TurbineOff = 30.0f;

                        ShotDelay -= Timer.sync(1.0f);

                        if (ShotDelay <= 0.0f) {
                            if (ShotCount <= 0) {
                                jaw.finishVolley();
                                Destroyable = !Turbine_dran;
                            } else {
                                if (Turbine_dran) {
                                    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(2000), SOUND::FIREBALL);

                                    ShotDelay = 9.0f;

                                    if (attack == Attack::Aimed) {
                                        WinkelUebergabe = GunWinkel + 90;

                                        // DKS - Support new trig sin/cos lookup table and use deg/rad versions of
                                        // sin/cos:  float w = (450.0f - GunWinkel) / 180.0f * PI;
                                        // Projectiles.PushProjectile(xPos + 110 + (float)sin(w) * 70.0f,
                                        //                             yPos + 195 + (float)cos(w) * 70.0f,
                                        //                             FIREBALL_BIG);
                                        float w = 450.0f - GunWinkel;
                                        Projectiles.PushProjectile(xPos + 110.0f + sin_deg(w) * 70.0f,
                                                                   yPos + 195.0f + cos_deg(w) * 70.0f, FIREBALL_BIG);
                                    }

                                    if (attack == Attack::Spread) {
                                        SoundManager.PlayWave(100, 128, 14000 + SDL_rand(2000), SOUND::FIREBALL);

                                        for (int i = -40; i <= 40; i += 40) {
                                            WinkelUebergabe = GunWinkel + 90 + i;
                                            // DKS - Support new trig sin/cos lookup table and use deg/rad versions of
                                            // sin/cos:  float w = (450.0f - GunWinkel) / 180.0f * PI;
                                            // Projectiles.PushProjectile(xPos + 130 + (float)sin(w) * 70.0f,
                                            //                             yPos + 200 + (float)cos(w) * 70.0f,
                                            //                             FIREBALL);
                                            float w = 450.0f - GunWinkel;
                                            Projectiles.PushProjectile(xPos + 130.0f + sin_deg(w) * 70.0f,
                                                                       yPos + 200.0f + cos_deg(w) * 70.0f, FIREBALL);
                                        }

                                        if (yPos > (Value2 + 240.0f))
                                            ShotCount = 0;
                                    }

                                    if (attack == Attack::Bomb) {
                                        SoundManager.PlayWave(100, 128, 14000 + SDL_rand(2000), SOUND::FIREBALL);
                                        Projectiles.PushProjectile(xPos + 180.0f, yPos + 195.0f, FIREBALL_BOMB, pAim);
                                    }

                                    TurbineOff = 15.0f;
                                } else {
                                    ShotDelay = 0.5f;

                                    if (attack == Attack::Spread)
                                        Projectiles.PushProjectile(xPos + 95.0f,
                                                                   yPos + 185.0f + static_cast<float>(GetRandom(5)),
                                                                   WALKERFIRE,
                                                                   pAim);
                                    else {
                                        if (ShotCount % 12 == 0) {
                                            Projectiles.PushProjectile(xPos + 100.0f,
                                                                       yPos + 213.0f + static_cast<float>(GetRandom(5)),
                                                                       PFLANZESHOT,
                                                                       pAim);

                                            PartikelSystem.PushPartikel(xPos + 80.0f, yPos + 150.0f, EXPLOSIONFLARE);

                                            PartikelSystem.PushPartikel(xPos + 80.0f, yPos + 150.0f, EXPLOSIONFLARE);
                                        }
                                    }
                                }

                                ShotCount--;
                            }
                        }
                    } break;

                    case MetalHeadJaw::Phase::Closing: {
                        const bool closed = jaw.close(Timer.sync(0.2f));
                        KieferPos = jaw.amount() * 50.0f;
                        TurbineOff = jaw.amount() * 30.0f;
                        if (!closed)
                            break;

                        Attack next;
                        do {
                            next = static_cast<Attack>(GetRandom(Energy < 2000.0f ? 4 : 3));
                        } while (next == attack);

                        switch (next) {
                            case Attack::Aimed:
                                MoveToAttack(Value1 + 70.0f, Value2 + 80.0f, next);
                                break;
                            case Attack::Spread:
                                MoveToAttack(Value1 + 130.0f, static_cast<float>(Value2), next);
                                break;
                            case Attack::Bomb:
                                MoveToAttack(Value1 + 10.0f, static_cast<float>(Value2), next);
                                break;
                            case Attack::Slam:
                                ySpeed = 50.0f;
                                Handlung = GEGNER::CRUSHEN2;
                                SoundManager.PlayWave(100, 128, 11025, SOUND::STONEFALL);
                                yAcc = 10.0f;
                                Moving = false;
                                break;
                        }
                    } break;
                }
            } break;

            case GEGNER::EXPLODIEREN: {
                Energy = 100.0f;

                Eye_Alpha -= Timer.sync(0.3f);
                while (Eye_Alpha < 0)
                    Eye_Alpha += TWO_PI;

                AnimCount -= Timer.sync(1.0f);

                // Detach and explode the next neck segment
                //
                if (AnimCount < 0.0f) {
                    PartikelSystem.PushPartikel(Hals[AnimEnde].x,
                                                Hals[AnimEnde].y, HALSWIRBEL);

                    PartikelSystem.PushPartikel(Hals[AnimEnde].x - 20.0f,
                                                Hals[AnimEnde].y - Hals[AnimEnde].w / 3.0f, EXPLOSION_MEDIUM2);

                    for (int i = 0; i < 30; i++)
                        PartikelSystem.PushPartikel(
                            Hals[AnimEnde].x + static_cast<float>(GetRandom(20) - 20),
                            Hals[AnimEnde].y + static_cast<float>(GetRandom(20) - 20), FUNKE);

                    SoundManager.PlayWave(100, 128, 10000 + SDL_rand(2000), SOUND::EXPLOSION1);
                    AnimCount = 2.5f;
                    AnimEnde--;

                    // Destroy the head after five neck segments break off
                    //
                    if (AnimEnde == MAXWIRBEL - 5) {
                        for (int i = 0; i < 20; i++)
                            PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(160)),
                                                        yPos + 20.0f + static_cast<float>(GetRandom(80)),
                                                        EXPLOSION_MEDIUM2);

                        for (int i = 0; i < 5; i++)
                            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(160)),
                                                        yPos + 40.0f + GetRandom(80), EXPLOSION_BIG);

                        for (int i = 0; i < 40; i++)
                            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(180)),
                                                        yPos + static_cast<float>(GetRandom(140)), SCHROTT1);

                        for (int i = 0; i < 10; i++)
                            PartikelSystem.PushPartikel(xPos + 30.0f + static_cast<float>(GetRandom(160)),
                                                        yPos + 50.0f + static_cast<float>(GetRandom(80)), SPLITTER);

                        for (int i = 0; i < 100; i++)
                            PartikelSystem.PushPartikel(xPos + 30.0f + static_cast<float>(GetRandom(160)),
                                                        yPos + 50.0f + static_cast<float>(GetRandom(80)), SMOKE3);

                        SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);
                    }

                    if (AnimEnde <= 0)
                        Energy = 0.0f;
                }

            } break;

            default:
                break;
        }  // switch

    // Check for contact with the skull
    //
    RECT_struct r;
    r.top = 0;
    r.left = 0;
    r.bottom = 140;
    r.right = 110;

    for (int p = 0; p < NUMPLAYERS; p++)
        if (Handlung != GEGNER::EXPLODIEREN &&
            SpriteCollision(xPos + 50.0f, yPos + 130.0f, r,
                            Player[p].xpos, Player[p].ypos, Player[p].CollideRect) == true) {
            // Stop suction after a direct hit on the player
            //
            if (Handlung == GEGNER::SPECIAL2 &&
                    Player[p].Handlung != PlayerActionEnum::RADELN &&
                    Player[p].Handlung != PlayerActionEnum::RADELN_FALL) {
                    Player[p].DamagePlayer(500.0f);
                AnimPhase = 1600;
            } else
                Player[p].DamagePlayer(Timer.sync(4.0f));
        }
}

// --------------------------------------------------------------------------------------
// MetalHead Explodes
// --------------------------------------------------------------------------------------

void GegnerMetalHead::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);

    Player[0].Score += 12500;

    ScrolltoPlayeAfterBoss();
}
