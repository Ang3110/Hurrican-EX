// --------------------------------------------------------------------------------------
// The particle spawner
//
// Spawns particles by a distance Value2
// Value1 indicates the type of particles, where
// 0 = rain, 1 = snow, 2 = smoke, 3 = sparks, 4 = air bubbles
// 5 = Ascending smoke, 6 = Ascending smoke that stops from time to time
// 7 = splash for the waterfall, 8 = drops of water from the ceiling
// 9 = Lightning and Thunder, 10 = Scrollspeed
// 11 = fog, 12 = sparks without "bzzzzt" sound =
// 13 = Light flickers (like 9, only in black and with sound)
// 14 = Spider parts
// 15 = Sheets
// 16 = Dust
// 17 = maggots
// 18 = Lava sparks
// --------------------------------------------------------------------------------------

#include "Trigger_PartikelSpawner.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerPartikelSpawner::GegnerPartikelSpawner(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    DontMove = true;
    Energy = 100;
    Aussetzer = 0.0f;  // For suspended, buoyant smoke
    AnimCount = static_cast<float>(Value2);
    Active = true;
    pAim = &Player[0];

    // Start drops by chance
    //
    if (Value1 == 8)
        AnimCount = static_cast<float>(GetRandom(Value2));

    if (Value1 == 18)
        AnimCount = 3.0f;

    if (Value1 == 11 || Value1 == 19)
        AnimCount = 0.5f;

    // activate immediately, so that he already spits particles before he is in the picture ;
    //
    Active = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerPartikelSpawner::DoKI() {
    // Smoke emitters provide buoyancy when jumping up in straight smoke (Value2 == 0)
    if (Value1 == 19 || ((Value1 == 5 || (Value1 == 6 && Aussetzer > 6.0f)) && Value2 == 0)) {
        for (int p = 0; p < NUMPLAYERS; p++)
            if (Player[p].yspeed != 0.0f && Player[p].xpos + Player[p].CollideRect.left < xPos + 40 &&
                xPos < Player[p].xpos + Player[p].CollideRect.right &&
                Player[p].ypos + Player[p].CollideRect.top < yPos + 40 &&
                yPos - 300 < Player[p].ypos + Player[p].CollideRect.bottom) {
                if (Value1 == 19)
                    Player[p].yspeed -= Timer.sync(static_cast<float>(Value2));
                else
                    Player[p].yspeed -= Timer.sync(6.0f);
            }
    }

    Aussetzer += Timer.sync(0.2f);
    if (Aussetzer > 10.0f)
        Aussetzer = 0.0f;

    // Is a new particle spwanted?
    AnimCount -= Timer.sync(1.0f);
    if (AnimCount < 0) {
        AnimCount = static_cast<float>(Value2);

        if (Value1 == 18)
            AnimCount = 3.0f;
        if (Value1 == 11)
            AnimCount = 2.0f;

        // Particles that are also spawned when they are not in the picture (from a certain distance to the
        // player)
        //
        // float pa;
        if (PlayerAbstand() < 1000) {
            // Proper Particles Spawn
            switch (Value1) {
                // Rain
                case 0: {
                    // Would the particle even be on screen?
                    float sx, sy;

                    sx = xPos - 320.0f + static_cast<float>(GetRandom(RENDERWIDTH));
                    sy = TileEngine.YOffset - 16.0f - static_cast<float>(GetRandom(64));

                    if (sx + 20.0f < TileEngine.XOffset || sx - 180.0f > TileEngine.XOffset + RENDERWIDTH)
                        break;

                    PartikelSystem.PushPartikel(sx, sy, REGENTROPFEN);
                    AnimCount = Value2 / 4.0f;
                    if (AnimCount == 0.0f)
                        AnimCount = 1.0f;
                } break;

                // Snowflakes
                case 1: {
                    PartikelSystem.PushPartikel(xPos - 320.0f + static_cast<float>(GetRandom(RENDERWIDTH)),
                                                TileEngine.YOffset - 16.0f - static_cast<float>(GetRandom(64)),
                                                SCHNEEFLOCKE);
                    AnimCount = 0.5f;
                } break;

                // Blubbing bubbles
                case 4: {
                    if (PlayerAbstand() < 800)
                        PartikelSystem.PushPartikel(xPos + 12.0f, yPos + 26.0f, BUBBLE);
                } break;

                // Rising smoke
                case 5: {
                    PartikelSystem.PushPartikel(xPos + 8.0f + static_cast<float>(GetRandom(10)),
                                                yPos + 24.0f + static_cast<float>(GetRandom(10)), SMOKE3 + Value2);
                    AnimCount = 0.25f;
                } break;

                // Ascending smoke that occasionally sets
                case 6: {
                    if (Aussetzer > 4.0f)
                        PartikelSystem.PushPartikel(xPos + 8.0f + static_cast<float>(GetRandom(10)),
                                                    yPos + 24.0f + static_cast<float>(GetRandom(10)), SMOKE3 + Value2);

                    AnimCount = 0.25f;
                } break;

                // Water vapour from the waterfall
                case 7: {
                    for (int i = 0; i < 3; i++)
                        PartikelSystem.PushPartikel(xPos - 26.0f + static_cast<float>(GetRandom(50)),
                                                    yPos - 26.0f + static_cast<float>(GetRandom(40)), WATERFLUSH);

                } break;  // steam

                // Drops of water from the ceiling
                case 8: {
                    float xdrop = xPos + GetRandom(40);

                    if (xdrop < TileEngine.XOffset || xdrop > TileEngine.XOffset + RENDERWIDTH ||
                        yPos < TileEngine.YOffset - 240.0f || yPos > TileEngine.YOffset + RENDERHEIGHT) {
                    } else
                        PartikelSystem.PushPartikel(xdrop, yPos, SPAWNDROP, &Player[0]);

                    AnimCount -= GetRandom(5);
                } break;

                // Lightning and thunder
                case 9: {
                    PartikelSystem.SetThunderColor(228, 242, 255, 128);
                    SoundManager.PlayWave(20 + GetRandom(60), 128, 8000 + SDL_rand(4000), SOUND::THUNDER);

                    Value2 = GetRandom(80) + 10;
                } break;

                // Mist
                case 11: {
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(Value2 * 2) - Value2),
                                                yPos - 20.0f + static_cast<float>(GetRandom(40)), FOG);
                } break;

                // Light flickers (like flash, only in black)
                case 13: {
                    PartikelSystem.SetThunderColor(0, 0, 0, 160);
                    SoundManager.PlayWave(80, 128, 11025 + SDL_rand(2000), SOUND::FUNKE + GetRandom(4));

                    Value2 = GetRandom(20) + 10;
                } break;

                // Spider part
                case 14: {
                    PartikelSystem.PushPartikel(xPos + 4.0f, yPos + 4.0f, SPIDERPARTS);

                    AnimCount = static_cast<float>(GetRandom(5) + 10);
                } break;

                // Sheets
                case 15: {
                    WinkelUebergabe = 0.0f;

                    if (Value2 == 0) {
                        PartikelSystem.PushPartikel(TileEngine.XOffset + RENDERWIDTH,
                                                    yPos - 240.0f + static_cast<float>(GetRandom(RENDERHEIGHT)), BLATT2);
                        AnimCount = (GetRandom(5) + 1) / 5.0f;
                    } else {
                        PartikelSystem.PushPartikel(TileEngine.XOffset + RENDERWIDTH,
                                                    yPos - 240.0f + static_cast<float>(GetRandom(RENDERHEIGHT)), DUST);
                        AnimCount = (GetRandom(5) + 1) / 2.0f;
                    }

                } break;

                // Dust
                case 16: {
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(200) - 100),
                                                yPos + static_cast<float>(GetRandom(200) - 100), DUST);

                    AnimCount = (GetRandom(5) + 1) / 5.0f;
                } break;

                case 18: {
                    AnimCount = 3.0f;
                    PartikelSystem.PushPartikel(xPos - (Value2) + rand() % (Value2 * 2), yPos, LAVADUST);
                } break;

                // Rising smoke with buoyancy (Value2)
                case 19: {
                    if (GetRandom(3) == 0)
                        PartikelSystem.PushPartikel(xPos - 10.0f, yPos - 20.0f, SMOKEBIG);
                    else
                        PartikelSystem.PushPartikel(xPos + 8.0f + static_cast<float>(GetRandom(10)),
                                                    yPos + 24.0f + static_cast<float>(GetRandom(10)), SMOKE3);

                    AnimCount = 0.25f;
                }
            }  // switch
        }

        // Particles that are only spwanted when the trigger is in the picture
        // Is the trigger in the picture?
        if (xPos + 40 > TileEngine.XOffset && xPos < TileEngine.XOffset + RENDERWIDTH &&
            yPos + 40 > TileEngine.YOffset && yPos < TileEngine.YOffset + RENDERHEIGHT) {
            // Proper Particles Spawn
            switch (Value1) {
                // Smoke
                case 2: {
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(5)), yPos + 24.0f, SMOKE);
                } break;

                // Sparks
                case 3:
                case 12: {
                    if (GetRandom(4) == 0) {
                        // With sound?
                        if (Value1 == 3)
                            SoundManager.PlayWave3D(static_cast<int>(xPos), static_cast<int>(yPos), 11025 + SDL_rand(1000), SOUND::FUNKE);

                        PartikelSystem.PushPartikel(xPos, yPos - 24.0f, LASERFLAME);

                        for (int i = 0; i < 10; i++) {
                            PartikelSystem.PushPartikel(xPos + 19.0f, yPos, FUNKE);
                            PartikelSystem.PushPartikel(xPos + 19.0f, yPos, LASERFUNKE2);
                        }
                    }
                } break;

                // Set scroll speed and then remove triggers
                case 10: {
                    Player[0].AutoScrollspeed = static_cast<float>(Value2);
                    Energy = 0.0f;
                } break;

                // Maggots
                case 17: {
                    Gegner.PushGegner(xPos + static_cast<float>(GetRandom(20) - 10),
                                      yPos + 16.0f, MADE,
                                      0, 0, false, false);
                } break;
            }  // switch
        }
    }
}

// --------------------------------------------------------------------------------------
// ParticleSpawner Explodes (not *g*)
// --------------------------------------------------------------------------------------

void GegnerPartikelSpawner::GegnerExplode() {}
