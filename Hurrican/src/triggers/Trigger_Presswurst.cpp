// --------------------------------------------------------------------------------------
// The press sausage
//
// Come down, smother the Hurrican and plant spiders and wait as long as Value2 says
// --------------------------------------------------------------------------------------

#include "Trigger_Presswurst.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerPresswurst::GegnerPresswurst(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::INIT;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = 0;
    ChangeLight = Light;
    Destroyable = false;
    Active = true;
    OwnDraw = true;
    TestBlock = false;
    oldy = 0.0f;
    SmokeCount = 0.0f;
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerPresswurst::DoDraw() {
    // Render
    //
    int size = static_cast<int>(oldy - yPos) + GegnerRect[GegnerArt].top;
    pGegnerGrafix[GegnerArt]->SetRect(0, size, 185, 357);
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset + static_cast<float>(size), 0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerPresswurst::DoKI() {
    // Player cannot jump from below
    //
    for (int p = 0; p < NUMPLAYERS; p++)
        if (SpriteCollision(Player[p].xpos, Player[p].ypos, Player[p].CollideRect, xPos, yPos, GegnerRect[GegnerArt]) ==
                true &&
            yPos < Player[p].ypos && Player[p].yspeed < 0.0f)
            Player[p].yspeed *= -0.25f;

    // Collision rectangle for pushing away
    GegnerRect[GegnerArt].top = 0;
    Wegschieben(GegnerRect[GegnerArt], 0.0f);

    // Collision rectangle for the lower part
    GegnerRect[GegnerArt].top = 251;

    blocko = TileEngine.BlockOben(xPos, yPos, yPosOld, yPosOld, GegnerRect[GegnerArt]);
    blocku = TileEngine.BlockUntenNormal(xPos, yPos, yPosOld, yPosOld, GegnerRect[GegnerArt]);

    // Behavioural right after action
    switch (Handlung) {
        // Initialize at the beginning
        case GEGNER::INIT: {
            yPos -= GegnerRect[GegnerArt].top;
            oldy = yPos;
            Handlung = GEGNER::INIT2;

        } break;

        // Waiting for players
        case GEGNER::INIT2: {
            for (int p = 0; p < NUMPLAYERS; p++)
                if (Player[p].ypos > yPos && PlayerAbstandHoriz(&Player[p]) < 200 &&
                    PlayerAbstandVert(&Player[p]) < 500) {
                    Handlung = GEGNER::LAUFEN;
                    ySpeed = 10.0f;
                    yAcc = 2.5f;

                    if (PlayerAbstand(true) < 600)
                        SoundManager.PlayWave3D(static_cast<int>(xPos + 90.0f),
                                                static_cast<int>(yPos + 330.0f), 11025,
                                                SOUND::PRESSE);
                }
        } break;

        // Presses
        case GEGNER::LAUFEN: {
            // Player touched when he fell? then unfortunately he dies ;
            //
            for (int p = 0; p < NUMPLAYERS; p++)
                if (SpriteCollision(Player[p].xpos, Player[p].ypos, Player[p].CollideRect, xPos, yPos,
                                    GegnerRect[GegnerArt]) == true &&
                    Player[p].ypos > yPos) {
                    // When he stands, then squash it.
                    if (Player[p].Handlung != PlayerActionEnum::SPRINGEN)
                        Player[p].DamagePlayer(500.0f);

                    // When he jumps, push down.
                    else {
                        // pPlayer->yspeed = 0.0f;
                        // pPlayer->yadd = 0.0f;
                        Player[p].ypos = yPos + GegnerRect[PRESSWURST].bottom;
                    }
                }

            // Then create particles and switch to "producing"
            if (ySpeed > 0.0f && (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND)) {
                // Player touched when he fell? then unfortunately he dies ;
                //
                for (int p = 0; p < NUMPLAYERS; p++)
                    if (SpriteCollision(Player[p].xpos, Player[p].ypos, Player[p].CollideRect, xPos, yPos,
                                        GegnerRect[GegnerArt]) == true &&
                        Player[p].ypos > yPos)
                        Player[p].DamagePlayer(500.0f);

                // DKS - Disabled this, as it had no effect (default paremeter resolv==false and
                //      return value isn't used here for anything:
                // TileEngine.BlockUnten(xPos, yPos, yPosOld, yPosOld, GegnerRect[GegnerArt]);

                ySpeed = 0.0f;
                yAcc = 0.0f;
                SmokeCount = 5.0f;

                if (PlayerAbstand() < 600)
                    SoundManager.PlayWave3D(static_cast<int>(xPos + 90.0f),
                                            static_cast<int>(yPos + 330.0f), 11025,
                                            SOUND::DOORSTOP);

                ShakeAtCenter(2.0f);

                Handlung = GEGNER::SPECIAL;
            }

            // On the ceiling? Then put it back to waiting.
            if (ySpeed < 0.0f && (blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND)) {
                ySpeed = 0.0f;
                yAcc = 0.0f;

                Handlung = GEGNER::INIT2;
            }

        } break;

        // Press waits below and then spits steam
        case GEGNER::SPECIAL: {
            SmokeCount -= Timer.sync(1.0f);

            if (SmokeCount <= 0.0f) {
                Handlung = GEGNER::SPECIAL2;
                AnimCount = 28.0f;
                if (PlayerAbstand() < 600)
                    SoundManager.PlayWave3D(static_cast<int>(xPos + 90.0f),
                                            static_cast<int>(yPos + 330.0f), 13000,
                                            SOUND::STEAM2);
            }
        } break;

        // Press steaming
        case GEGNER::SPECIAL2: {
            // Smoking
            SmokeCount -= Timer.sync(1.0f);
            if (SmokeCount <= 0.0f) {
                SmokeCount = 0.2f;

                PartikelSystem.PushPartikel(xPos + 30.0f, yPos + 300.0f, SMOKE3_LU);
                PartikelSystem.PushPartikel(xPos + 135.0f, yPos + 300.0f, SMOKE3_RU);
            }

            // Spider spawns
            AnimCount -= Timer.sync(1.0f);
            if (AnimCount < 0.0f) {
                // Spider spawns
                Gegner.PushGegner(xPos + 60.0f,
                                  yPos + 357.0f - GegnerRect[SPIDERBOMB].bottom,
                                  SPIDERBOMB, 0, 0, false, true);

                // restarting
                Handlung = GEGNER::LAUFEN;
                ySpeed = -15.0f;
                yAcc = 0.2f;

                if (PlayerAbstand() < 600)
                    SoundManager.PlayWave3D(static_cast<int>(xPos + 90.0f),
                                            static_cast<int>(yPos + 330.0f), 11025,
                                            SOUND::PRESSE);
            }
        } break;

    }  // switch
}

// --------------------------------------------------------------------------------------
// Press sausage exploded (goes garnish *g*)
// --------------------------------------------------------------------------------------

void GegnerPresswurst::GegnerExplode() {}
