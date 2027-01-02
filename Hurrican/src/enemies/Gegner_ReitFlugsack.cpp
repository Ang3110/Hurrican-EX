// --------------------------------------------------------------------------------------
// The Flying Riding large Bag
//
// Fly around until the Hurrican kicks him off, then he crashes and stays there until the
// Then the flight level starts and the large bag carries the Hurrican piggyback ;
// --------------------------------------------------------------------------------------

#include "Gegner_ReitFlugsack.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerReitFlugsack::GegnerReitFlugsack(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 50;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    xSpeed = 0.0f;
    ySpeed = 0.0f;
    xAcc = 2.0f;
    yAcc = 2.0f;
    AnimSpeed = 1.5f;
    AnimEnde = 10;
    ShotCount = 1.0f;
    SmokeCount = 0.2f;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerReitFlugsack::DoDraw() {
    bool mirror = BlickRichtung != DirectionEnum::LINKS;

    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, AnimPhase, 0xFFFFFFFF,
                                           mirror);

    if (Handlung == GEGNER::SPECIAL) {
        if (AdvanceDrawEffects)
            ArrowCount -= Timer.sync(0.2f);
        if (ArrowCount < 0.0f)
            ArrowCount = 2.0f;

        if (static_cast<int>(ArrowCount) % 2 == 0)
            HUD.Arrow.RenderMirroredSprite(xPos - TileEngine.XOffset + 35.0f,
                                           yPos - TileEngine.YOffset - 40.0f, 0xFF00FF00, false, true);
    }
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerReitFlugsack::DoKI() {
    SimpleAnimation();

    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Fly normally and shoot every now and then
        {
            if (pAim->xpos + 45 <= xPos + 40)
                BlickRichtung = DirectionEnum::LINKS;
            else
                BlickRichtung = DirectionEnum::RECHTS;

            // Flying around
            if (ySpeed > 6.0f)
                yAcc = -2.0f;
            if (ySpeed < -6.0f)
                yAcc = 2.0f;
            if (xSpeed > 5.0f)
                xAcc = -2.0f;
            if (xSpeed < -5.0f)
                xAcc = 2.0f;

            // Follow the player
            if (pAim->ypos + 45 < yPos + 45 && !(blocko & BLOCKWERT_WAND))
                yPos -= Timer.sync(4.0f);
            if (pAim->ypos + 45 > yPos + 45 && !(blocku & BLOCKWERT_WAND))
                yPos += Timer.sync(4.0f);

            if (blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND)
                ySpeed = 4.0f;
            if (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND)
                ySpeed = -4.0f;
            if (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND)
                xSpeed = 4.0f;
            if (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND)
                xSpeed = -4.0f;

            // Smoke issuing
            SmokeCount -= Timer.sync(1.0f);
            if (SmokeCount < 0.0f) {
                SmokeCount += 0.1f;

                if (BlickRichtung == DirectionEnum::LINKS)
                    PartikelSystem.PushPartikel(xPos + 66.0f, yPos + 50.0f, FLUGSACKSMOKE2);
                else
                    PartikelSystem.PushPartikel(xPos, yPos + 50.0f, FLUGSACKSMOKE);
            }
        } break;

        // The sack falls
        case GEGNER::FALLEN: {
            // Taking off on the ground?
            if (ySpeed > 0.0f && (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)) {
                ySpeed *= -0.3f;

                // No more dropping off?
                if (ySpeed > -1.0f) {
                    ySpeed = 0.0f;
                    yAcc = 0.0f;
                    Handlung = GEGNER::SPECIAL;  // Wait for the Hurrican to jump
                    ArrowCount = 2.0f;
                }
            }

            // Maximum falling speed
            if (ySpeed > 35.0f)
                ySpeed = 35.0f;

            // Smoking a flight drone
            if (AnimCount == 0.0f) {
                PartikelSystem.PushPartikel(xPos + 20.0f + static_cast<float>(GetRandom(40)),
                                            yPos + 20.0f + static_cast<float>(GetRandom(30)), SMOKE);
            }

            if (AnimCount == 0.0f && AnimPhase % 2 == 0 && GetRandom(2) == 0) {
                PartikelSystem.PushPartikel(xPos + GetRandom(80) - 30, yPos + GetRandom(70) - 30, EXPLOSION_MEDIUM2);
                SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::EXPLOSION1);
            }

        } break;

        case GEGNER::SPECIAL: {
            // Smoking a flight drone
            if (AnimCount == 0.0f) {
                PartikelSystem.PushPartikel(xPos + 20.0f + static_cast<float>(GetRandom(40)),
                                            yPos + 20.0f + static_cast<float>(GetRandom(30)), SMOKE);
            }

            // Check for contact with the player
            PlattformTest(GegnerRect[GegnerArt]);

            // The player is on it?
            for (int i = 0; i < NUMPLAYERS; i++)
                if (Player[i].AufPlattform == this && !Player[i].OnDrone()) {
                    Player[i].BoardDrone(xPos, yPos);
                    Energy = 0.0f;
                    FlugsackFliesFree = (Value1 != 1);
                    break;
                }

        } break;

        default:
            break;
    }  // switch

    // So much energy lost that the Spacko crashes?
    if (Energy <= 0.0f && Handlung != GEGNER::FALLEN && Handlung != GEGNER::SPECIAL) {
        Destroyable = false;
        Handlung = GEGNER::FALLEN;
        Energy = 40.0f;
        xSpeed = 0.0f;
        ySpeed = 3.0f;
        xAcc = 0.0f;
        yAcc = 2.0f;
        AnimSpeed = 0.5f;
    }
}

// --------------------------------------------------------------------------------------
// flight drone explodes (without much tamm tamm *g*)
// --------------------------------------------------------------------------------------

void GegnerReitFlugsack::GegnerExplode() {}
