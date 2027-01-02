// --------------------------------------------------------------------------------------
// The elevator
//
// Go down as soon as the player steps on it
// Value1 == 0 : Elevator for the elevator level, i.e. changes pace
// Value1 > 0 : Passover heads down normally (temple exit)
// --------------------------------------------------------------------------------------

#include "Trigger_Fahrstuhl.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFahrstuhl::GegnerFahrstuhl(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = 0;
    ChangeLight = Light;
    Destroyable = false;
    g_Fahrstuhl_Offset = 70.0f;
    new_ySpeed = 0.0f;
    TestBlock = false;
    OwnDraw = true;

    if (Value1 == 0) {
        TileEngine.ParallaxLayer[2].LoadImage("fahrstuhl_parallax.png", 400, 480, 400, 480, 1, 1,
                                            TextureLayout::VerticalParallax);
        TileEngine.IsElevatorLevel = true;
    }
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerFahrstuhl::DoDraw() {
    DirectGraphics.SetFilterMode(true);
    const float liftY = g_Fahrstuhl_yPos >= 0.0f ? g_Fahrstuhl_yPos : yPos;

    // Shadow rendering
    float l = liftY - TileEngine.YOffset - 80.0f;
    pGegnerGrafix[GegnerArt]->RenderSpriteScaled(
        xPos - TileEngine.XOffset - 10.0f,
        liftY - TileEngine.YOffset,
        GegnerRect[GegnerArt].right + 20,
        static_cast<int>(static_cast<float>(GegnerRect[GegnerArt].bottom) + l / 5.0f),
        AnimPhase, 0x99000000);

    DirectGraphics.SetFilterMode(false);

    // Elevator rendering
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           liftY - TileEngine.YOffset, AnimPhase,
                                           0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFahrstuhl::DoKI() {
    if (Value1 == 0)
        TileEngine.XOffset = xPos + 200 - 320.0f;

    // Determine if the Hurrican is on the elevator
    PlattformTest(GegnerRect[GegnerArt]);

    if (Handlung != GEGNER::FALLEN) {
        int riders = 0;
        int waiting = 0;
        for (int p = 0; p < NUMPLAYERS; ++p) {
            if (CoopPlayerReady(Player[p]) && Player[p].AufPlattform == this) {
                ++riders;
                waiting = p;
            }
        }

        if (riders == 1 && CoopNeedsPartner()) {
            WaitForCoopPartner(waiting);
        } else if (riders > 0) {
            if (Value1 == 0)
                TileEngine.Zustand = TileStateEnum::LOCKED;
            else if (TileEngine.Zustand != TileStateEnum::SCROLLTOPLAYER)
                TileEngine.ScrollLevel(xPos - 50.0f, yPos - 400.0f, TileStateEnum::SCROLLTOLOCK);
            Handlung = GEGNER::FALLEN;
        }
    }

    // Update the current action
    switch (Handlung) {
        // Waiting for the Hurrican =
        case GEGNER::STEHEN: {
        } break;

        // Elevator goes down
        case GEGNER::FALLEN: {
            if (Value1 == 0)
                TileEngine.NewYOffset = yPos - 320.0f - g_Fahrstuhl_Offset;

            // Players "put on" the elevator
            if (Value1 != 0) {
                for (int p = 0; p < NUMPLAYERS; p++) {
                    if (!CoopPlayerReady(Player[p]))
                        continue;
                    Player[p].JumpPossible = false;
                    Player[p].ypos = yPos - Player[p].CollideRect.bottom;
                }

                if (TileEngine.Zustand == TileStateEnum::LOCKED)
                    new_ySpeed = 8.0f;
            } else if (CoopLiftWaitingForBoss()) {
                ySpeed = new_ySpeed = 0.0f;
            } else {
                new_ySpeed = Player[0].AutoScrollspeed;
            }

            // Adjusting speed
            if (ySpeed < new_ySpeed)
                ySpeed += Timer.sync(0.3f);
            if (ySpeed > new_ySpeed)
                ySpeed -= Timer.sync(0.3f);

            // Spraying sparks
            static float sparkcount = 0.0f;

            sparkcount -= Timer.sync(1.0f);

            if (sparkcount < 0.0f) {
                sparkcount = 0.05f;

                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(5)),
                                            yPos + static_cast<float>(GetRandom(5)), FUNKE);
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(5)) +
                                                static_cast<float>(GegnerRect[GegnerArt].right),
                                            yPos + static_cast<float>(GetRandom(5)), FUNKE);

                if (GetRandom(20) == 0)
                    PartikelSystem.PushPartikel(xPos - 20.0f, yPos - 10.0f, SMOKEBIG);
                if (GetRandom(20) == 0)
                    PartikelSystem.PushPartikel(xPos - 20.0f + static_cast<float>(GegnerRect[GegnerArt].right),
                                                yPos - 10.0f, SMOKEBIG);
            }

        } break;

        default:
            break;
    }  // switch

    // Then explode (only in the elevator level)
    //
    if (Value1 == 0 && yPos >= Value2)
        Energy = 0.0f;

    // Keep free exploration and respawn points active at a stationary exit lift.
    if (Value1 == 0 || Handlung == GEGNER::FALLEN || !CoopNeedsPartner()) {
        g_Fahrstuhl_yPos = yPos;
        g_Fahrstuhl_Speed = ySpeed;
    }
}

// --------------------------------------------------------------------------------------
// Elevator Explodes
// --------------------------------------------------------------------------------------

void GegnerFahrstuhl::GegnerExplode() {
    FahrstuhlPos = -1.0f;

    ShakeAtCenter(10);
    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION2);

    for (int j = 0; j < 100; j++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(400)),
                                    yPos + static_cast<float>(GetRandom(100)), SPIDERSPLITTER);

    for (int j = 0; j < 50; j++) {
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(400)),
                                    yPos + static_cast<float>(GetRandom(100)), ROCKETSMOKE);
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(400)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(100)), EXPLOSION_MEDIUM2);
    }

    for (int j = 0; j < 20; j++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(400)),
                                    yPos + static_cast<float>(GetRandom(100)), SPLITTER);

    TileEngine.Zustand = TileStateEnum::SCROLLBAR;

    // The player jumps off
    //
    for (int p = 0; p < NUMPLAYERS; p++) {
        if (!CoopPlayerReady(Player[p]))
            continue;
        Player[p].JumpPossible = false;
        Player[p].AnimPhase = 0;
        Player[p].Handlung = PlayerActionEnum::SPRINGEN;
        Player[p].JumpStart = Player[p].ypos;
        Player[p].yspeed = -PLAYER_MAXJUMPSPEED;
        Player[p].JumpAdd = 0.0f;
        Player[p].AufPlattform = nullptr;
    }
}
