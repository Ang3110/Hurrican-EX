// --------------------------------------------------------------------------------------
// The spinning machine
//
// Opens the pot cover and lets enemies out
// --------------------------------------------------------------------------------------

#include "Boss_Spinnenmaschine.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSpinnenmaschine::GegnerSpinnenmaschine(int Wert1, int Wert2, bool Light) :
    DisplayState(0),
    OldDisplayState(0),
    DeckelPhase(0),
    AnimUnten(0),
    DeckelStatus(DeckelStateEnum::ZU),
    HochStatus(DeckelStateEnum::ZU),
    DeckelCount(0.0f),
    DeckelOffset(0.0f),
    OpenCounter(TIME_TILL_OPEN),
    HochCounter(TIME_TILL_HOCH),
    ShotDelay(5.0f),
    SpawnDelay(8.0f),
    SmokeDelay(0.0f),
    SmokeDelay2(0.0f),
    LightRayCount(0.0f),
    AktionFertig(false)
{
    Handlung = GEGNER::INIT;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 4000;
    ChangeLight = Light;
    Destroyable = true;
    Value1 = Wert1;
    Value2 = Wert2;
    TestBlock = false;
    OwnDraw = true;

    GegnerRect[SPINNENMASCHINE].left = 0;
    GegnerRect[SPINNENMASCHINE].right = 400;
    GegnerRect[SPINNENMASCHINE].top = 0;
    GegnerRect[SPINNENMASCHINE].bottom = 300;

    // Load additional sprites
    //
    Display.LoadImage("spinnenmaschine_states.png", 280, 84, 70, 84, 4, 1);

    Deckel.LoadImage("spinnenmaschine_topf.png", 372, 264, 186, 44, 2, 6);
    Unten[0].LoadImage("spinnenmaschine_unten.png", 228, 129, 228, 129, 1, 1);
    Unten[1].LoadImage("spinnenmaschine_unten2.png", 228, 129, 228, 129, 1, 1);

    Strahl.LoadImage("blitztexture.png", 64, 64, 64, 64, 1, 1);
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerSpinnenmaschine::DoDraw() {

    int Wert = 255 - (static_cast<int>(DamageTaken));

    D3DCOLOR Color;

    if (DirectGraphics.GetBlendMode() == BlendModeEnum::ADDITIV)
        Color = D3DCOLOR_RGBA(255, 255, 255, Wert);
    else
        Color = 0xFFFFFFFF;

    if (Handlung != GEGNER::SPECIAL) {
        // Possibly beam rendering when the cover opens
        if (DeckelStatus != DeckelStateEnum::ZU) {
            DirectGraphics.SetAdditiveMode();
            Strahl.RenderSpriteScaled(xPos - TileEngine.XOffset - LightRayCount * 8.0f + 170.0f,
                                      yPos - TileEngine.YOffset,
                                      static_cast<int>(LightRayCount * 16.0f), 190, 0xFFFF8822);
            DirectGraphics.SetColorKeyMode();
        }

        // Upper part
        // DKS - Optimized cos(PI) to be a constant (-1):
        // DeckelOffset = -(static_cast<float>(cos(DeckelCount) * 20.0f) + static_cast<float>(cos(PI) * 20));
        DeckelOffset = -(static_cast<float>(cos(DeckelCount) * 20.0f) - 20.0f);
        pGegnerGrafix[GegnerArt]->RenderMirroredSprite(xPos - TileEngine.XOffset,
                                               yPos - TileEngine.YOffset - DeckelOffset, 0, Color);

        // Display
        Display.RenderMirroredSprite(xPos - TileEngine.XOffset + 133.0f,
                             yPos - TileEngine.YOffset + 263.0f - DeckelOffset, DisplayState, Color);

        // pot cover
        Deckel.RenderMirroredSprite(xPos - TileEngine.XOffset + 75.0f,
                            yPos - TileEngine.YOffset + 159.0f - DeckelOffset, DeckelPhase, Color);
    }

    // Lower part
    Unten[AnimUnten].RenderMirroredSprite(xPos - TileEngine.XOffset + 45.0f,
                                  yPos - TileEngine.YOffset + 352.0f, 0, 0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// lid up and down
// --------------------------------------------------------------------------------------

void GegnerSpinnenmaschine::DoDeckel() {
    switch (DeckelStatus) {
        // Deckel is closed and Counter counts when he goes on
        case DeckelStateEnum::ZU: {
            OpenCounter -= Timer.sync(1.0f);

            if (OpenCounter < 0.0f) {
                OpenCounter = 0.0f;
                DeckelStatus = DeckelStateEnum::OEFFNEN;
                AnimCount = 0.0f;
            }
        } break;

        // The lid is just opening
        case DeckelStateEnum::OEFFNEN: {
            LightRayCount += Timer.sync(1.0f);

            AnimCount += Timer.sync(1.0f);

            if (AnimCount > 0.8f) {
                AnimCount = 0.0f;
                DeckelPhase += 1;
            }

            if (DeckelPhase > 10) {
                DeckelPhase = 10;
                DeckelStatus = DeckelStateEnum::OFFEN;
                OpenCounter = TIME_TILL_CLOSE;
            }
        } break;

        // The lid is open and Counter counts when it closes
        case DeckelStateEnum::OFFEN: {
            OpenCounter -= Timer.sync(1.0f);

            if (OpenCounter < 0.0f) {
                OpenCounter = 0.0f;
                DeckelStatus = DeckelStateEnum::SCHLIESSEN;
                AnimCount = 0.0f;
            }

            // Spawning enemies
            SpawnDelay -= Timer.sync(1.0f);
            if (SpawnDelay < 0.0f) {
                // Depending on the type of green display in front, spawn another enemy
                switch (DisplayState) {
                    // Climber
                    case 1: {
                        SpawnDelay = 6.0f;
                        Gegner.PushGegner(xPos + 100.0f + static_cast<float>(GetRandom(60)),
                                          yPos + 190.0f - DeckelOffset, CLIMBSPIDER, 99, 0,
                                          false, false);
                    } break;

                    // Drones
                    case 2: {
                        SpawnDelay = 20.0f;
                        Gegner.PushGegner(xPos + 135.0f,
                                          yPos + 190.0f - DeckelOffset, DRONE, 99, 0, false, false);
                    } break;

                    // Spider bomb
                    case 3: {
                        SpawnDelay = 15.0f;
                        Gegner.PushGegner(xPos + 100.0f + static_cast<float>(GetRandom(80)),
                                          yPos + 180.0f - DeckelOffset, SPIDERBOMB, 99, 0, false,
                                          false);
                    } break;
                }
            }
        } break;

        // The cover closes straight
        case DeckelStateEnum::SCHLIESSEN: {
            LightRayCount -= Timer.sync(1.0f);

            AnimCount += Timer.sync(1.0f);

            if (AnimCount > 0.8f) {
                AnimCount = 0.0f;
                DeckelPhase -= 1;
            }

            if (DeckelPhase < 0) {
                DeckelPhase = 0;
                DeckelStatus = DeckelStateEnum::ZU;
                OpenCounter = TIME_TILL_OPEN;
                LightRayCount = 0.0f;

                AktionFertig = true;
            }
        } break;

    }  // switch (DeckelStatus)
}

// --------------------------------------------------------------------------------------
// Head up and down
// --------------------------------------------------------------------------------------

void GegnerSpinnenmaschine::DoHoch() {
    switch (HochStatus) {
        // Head is down, Counter counts when it goes up
        case DeckelStateEnum::ZU: {
            HochCounter -= Timer.sync(1.0f);

            if (HochCounter < 0.0f) {
                HochCounter = 0.0f;
                HochStatus = DeckelStateEnum::OEFFNEN;

                SoundManager.PlayWave(100, 128, 11025, SOUND::STEAM);
            }
        } break;

        // Head is just going up
        case DeckelStateEnum::OEFFNEN: {
            DeckelCount += Timer.sync(0.2f);

            if (DeckelCount > PI) {
                DeckelCount = PI;
                HochStatus = DeckelStateEnum::OFFEN;
                HochCounter = TIME_TILL_HOCH * 2;
                ShotDelay = 10.0f;

                SoundManager.PlayWave(50, 128, 14000, SOUND::DOORSTOP);
            }

            if (DeckelCount < PI) {
                SmokeDelay -= Timer.sync(1.0f);

                if (SmokeDelay < 0.0f) {
                    SmokeDelay = 0.4f;
                    PartikelSystem.PushPartikel(xPos + 55.0f, yPos + 375.0f, SMOKE3_LU);
                    PartikelSystem.PushPartikel(xPos + 245.0f, yPos + 375.0f, SMOKE3_RU);
                }
            }
        } break;

        // Head is up and Counter counts when he goes down
        case DeckelStateEnum::OFFEN: {
            HochCounter -= Timer.sync(1.0f);

            if (HochCounter < 0.0f) {
                HochCounter = 0.0f;
                HochStatus = DeckelStateEnum::SCHLIESSEN;

                SoundManager.PlayWave(50, 128, 11025, SOUND::STEAM);
            }

            ShotDelay -= Timer.sync(1.0f);

            // Give a shot
            if (ShotDelay <= 0.0f) {
                ShotDelay = 15.0f;

                Projectiles.PushProjectile(xPos + 230.0f, yPos + 310.0f, PHARAOLASER, pAim);

                // Play the sound
                SoundManager.PlayWave(50, 128, 22050, SOUND::PHARAODIE);
                SoundManager.PlayWave(70, 128, 11025, SOUND::LASERSHOT);
            }
        } break;

        // Head goes down again
        case DeckelStateEnum::SCHLIESSEN: {
            DeckelCount -= Timer.sync(0.2f);

            if (DeckelCount <= 0.0f) {
                DeckelCount = 0.0f;
                HochStatus = DeckelStateEnum::ZU;
                HochCounter = TIME_TILL_HOCH;

                // Smoke
                for (int i = 1; i < 10; i++)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(i * 25), yPos + 330.0f, SMOKEBIG);

                SoundManager.PlayWave(100, 128, 11025, SOUND::DOORSTOP);

                AktionFertig = true;
            }
        } break;

    }  // switch (DeckelStatus)
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSpinnenmaschine::DoKI() {
    // Draw the health bar
    if (Handlung != GEGNER::INIT && Handlung != GEGNER::SPECIAL && Handlung != GEGNER::EXPLODIEREN)
        HUD.ShowBossHUD(4000, Energy);

    // Activate the boss and start the music
    //
    if (Active == true && Handlung != GEGNER::SPECIAL && TileEngine.Zustand == TileStateEnum::SCROLLBAR) {
        if (PlayerAbstandHoriz() < 450) {
            TileEngine.ScrollLevel(static_cast<float>(Value1), static_cast<float>(Value2),
                                   TileStateEnum::SCROLLTOLOCK);             // Center the camera on the boss
            SoundManager.FadeSong(MUSIC::STAGEMUSIC, -2.0f, 0, true);  // Fade out and pause
        }
    }

    // The miniboss flashes for less time than regular enemies
    if (DamageTaken > 0.0f)
        DamageTaken -= Timer.sync(50.0f);  // Fade the red damage flash
    else
        DamageTaken = 0.0f;  // or clear it completely

    // Does the machine run out of energy?
    if (Energy <= 100.0f && Handlung != GEGNER::EXPLODIEREN && Handlung != GEGNER::SPECIAL) {
        Handlung = GEGNER::EXPLODIEREN;
        SpawnDelay = 0.0f;
        xSpeed = 0.0f;
        ySpeed = 0.0f;
        xAcc = 0.0f;
        yAcc = 0.0f;
        DeathCount = 40.0f;

        Gegner.PushGegner(140, 820, ONEUP, 0, 0, false);

        TileEngine.MaxOneUps++;

        // Fade out and stop the boss music
        SoundManager.FadeSong(MUSIC::BOSS, -2.0f, 0, false);
    }

    // Steaming at Damage
    if (Handlung != GEGNER::SPECIAL)
        SmokeDelay2 -= Timer.sync(1.0f);

    if (SmokeDelay2 < 0.0f) {
        SmokeDelay2 = 0.3f;

        // The left side of the top.
        if (Energy < 3800)
            PartikelSystem.PushPartikel(xPos + 45.0f, yPos + 200.0f - DeckelOffset, SMOKE3_LO);

        // Allow to steam on the hose
        if (Energy < 3600)
            PartikelSystem.PushPartikel(xPos + 247.0f, yPos + 278.0f - DeckelOffset, SMOKE3_RO);

        if (Energy < 3400)
            PartikelSystem.PushPartikel(xPos + 228.0f, yPos + 202.0f - DeckelOffset, SMOKE3_RO);

        if (Energy < 3100)
            PartikelSystem.PushPartikel(xPos + 40.0f, yPos + 228.0f - DeckelOffset, SMOKE3_LO);

        if (Energy < 2600)
            PartikelSystem.PushPartikel(xPos + 270.0f, yPos + 310.0f - DeckelOffset, SMOKE3_R);

        if (Energy < 2200)
            PartikelSystem.PushPartikel(xPos + 178.0f, yPos + 205.0f - DeckelOffset, SMOKE3);

        if (Energy < 1800)
            PartikelSystem.PushPartikel(xPos + 178.0f, yPos + 205.0f - DeckelOffset, SMOKE3);

        if (Energy < 1400)
            PartikelSystem.PushPartikel(xPos + 73.0f, yPos + 280.0f - DeckelOffset, SMOKE3_L);

        if (Energy < 1000)
            PartikelSystem.PushPartikel(xPos + 108.0f, yPos + 389.0f, SMOKE3_LU);
    }

    // Update the current action
    switch (Handlung) {
        // Wait for the camera to center on the arena
        case GEGNER::INIT: {
            if (TileEngine.Zustand == TileStateEnum::LOCKED) {
                // Start the miniboss theme if it is not already playing
                //
                // DKS - Added function SongIsPlaying() to SoundManagerClass:
                if (!SoundManager.SongIsPlaying(MUSIC::BOSS)) {
                    SoundManager.PlaySong(MUSIC::BOSS, false);

                    // Bring the boss into view
                    //
                    Handlung = GEGNER::EINFLIEGEN;
                }
            }
        } break;

        case GEGNER::EINFLIEGEN:  // Fly into view
        {
            Energy = 4000;
            DamageTaken = 0.0f;

            DisplayState = GetRandom(3) + 1;
            OldDisplayState = DisplayState;

            Handlung = GEGNER::LAUFEN;

        } break;

        // Head up/down
        case GEGNER::STEHEN: {
            // Treat when the head goes up
            DoHoch();

            if (AktionFertig == true) {
                AktionFertig = false;
                Handlung = GEGNER::LAUFEN;

                do {
                    DisplayState = GetRandom(3) + 1;
                } while (DisplayState == OldDisplayState);

                OldDisplayState = DisplayState;
            }
        } break;

        // Opening the cover
        case GEGNER::LAUFEN: {
            // Treat the lid
            DoDeckel();

            if (AktionFertig == true) {
                AktionFertig = false;
                Handlung = GEGNER::STEHEN;
                DisplayState = 0;
            }
        } break;

        case GEGNER::SPECIAL: {
            if (PlayerAbstand(true) < 800) {
                SmokeDelay -= Timer.sync(1.0f);

                if (SmokeDelay < 0.0f) {
                    SmokeDelay = 1.0f;
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(250)),
                                                yPos + static_cast<float>(GetRandom(100) + 300), SMOKEBIG);
                }
            }
        } break;

        case GEGNER::EXPLODIEREN: {
            Energy = 100.0f;

            SpawnDelay -= Timer.sync(1.0f);

            if (SpawnDelay < 0.0f) {
                SpawnDelay = 0.4f;

                int xo = GetRandom(300);
                int yo = GetRandom(400);

                PartikelSystem.PushPartikel(xPos + static_cast<float>(xo),
                                            yPos + static_cast<float>(yo), EXPLOSION_MEDIUM2);

                // Smoke, if any
                if (GetRandom(2) == 0)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(300)),
                                                yPos + static_cast<float>(GetRandom(400)), SMOKEBIG);

                // ggf Explosion Traces
                if (GetRandom(10) == 0)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(100) + 100),
                                                yPos + static_cast<float>(GetRandom(200) + 200), EXPLOSION_TRACE);

                // ggf. Sound
                if (GetRandom(3) == 0)
                    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION3 + GetRandom(2));

                // If necessary, generate splitters
                if (yo > 100 && GetRandom(5) == 0)
                    for (int i = 0; i < 10; i++)
                        PartikelSystem.PushPartikel(xPos + static_cast<float>(xo - 10 + GetRandom(20)),
                                                    yPos + static_cast<float>(yo - 10 + GetRandom(20)),
                                                    SPIDERSPLITTER);
            }

            DeathCount -= Timer.sync(1.0f);

            // Then it's completely disassembled, the bottom part stops.
            if (DeathCount < 0.0f) {
                Handlung = GEGNER::SPECIAL;
                Energy = 1.0f;
                Destroyable = false;
                Player[0].Score += 8000;

                SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);
                ScrolltoPlayeAfterBoss();

                ShakeAtCenter(5.0f);

                // Splitters and Great Explosions
                for (int i = 0; i < 10; i++) {
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(300)),
                                                yPos + static_cast<float>(GetRandom(400)), SPIDERSPLITTER);
                    PartikelSystem.PushPartikel(xPos + 50.0f + static_cast<float>(GetRandom(200)),
                                                yPos + 100.0f + static_cast<float>(GetRandom(300)), EXPLOSION_TRACE);
                }

                // Explosions and smoke
                for (int i = 0; i < 50; i++) {
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(300)),
                                                yPos + 100.0f + static_cast<float>(GetRandom(300)), EXPLOSION_MEDIUM2);
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(300)),
                                                yPos + 100.0f + static_cast<float>(GetRandom(300)), SMOKEBIG);
                }

                // Sparks
                for (int i = 0; i < 300; i++)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(300)),
                                                yPos + 100.0f + static_cast<float>(GetRandom(300)), FUNKE);

                // Subpart anime == Defective
                AnimUnten = 1;
            }
        } break;

        default:
            break;
    }  // switch

    // Testing whether the player touched the spider machine for this we take a different rect because the
    // normal enemy rect is only the eye where you can hit the enemy
    //
    // RECT_struct rect;

    // rect.top    = 0;
    // rect.left   = 0;
    // rect.bottom = 317;
    // rect.right  = 400;

    // if (SpriteCollision(xPos, yPos, rect,
    //					pPlayer->xpos, pPlayer->ypos, pPlayer->CollideRect) == true)
    //	pPlayer->DamagePlayer(static_cast<float>(Timer.sync(4.0)));

    // Closed cover? Then the boss can't be hit
    if (HochStatus == DeckelStateEnum::ZU) {
        GegnerRect[GegnerArt].left = 0;
        GegnerRect[GegnerArt].top = 0;
        GegnerRect[GegnerArt].bottom = 0;
        GegnerRect[GegnerArt].right = 0;

        Destroyable = false;
    }

    // On the other hand, you can see him in the eye.
    else if (Handlung != GEGNER::SPECIAL) {
        GegnerRect[GegnerArt].left = 204;
        GegnerRect[GegnerArt].top = 350 - static_cast<int>(DeckelOffset);
        GegnerRect[GegnerArt].bottom = 350;
        GegnerRect[GegnerArt].right = 204 + 47;

        Destroyable = true;
    }

    // The player does not get past it
    if (Handlung != GEGNER::SPECIAL)
        for (int p = 0; p < NUMPLAYERS; p++)
            if (Player[p].xpos < xPos + 250.0f) {
                if (Player[p].Handlung == PlayerActionEnum::RADELN ||
                        Player[p].Handlung == PlayerActionEnum::RADELN_FALL) {
                    if (Player[p].Blickrichtung == DirectionEnum::LINKS)
                        Player[p].Blickrichtung = DirectionEnum::RECHTS;
                } else
                    Player[p].xpos = xPos + 250.0f;
            }
}

// --------------------------------------------------------------------------------------
// Spinning machine does not explode, but remains broken
// --------------------------------------------------------------------------------------

void GegnerSpinnenmaschine::GegnerExplode() {}
