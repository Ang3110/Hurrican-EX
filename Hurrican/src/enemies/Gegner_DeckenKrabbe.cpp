// --------------------------------------------------------------------------------------
// The ceilings crab
//
// Hangs on the ceiling and falls when fired or if the player is down below
// --------------------------------------------------------------------------------------

#include "Gegner_DeckenKrabbe.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerDeckenKrabbe::GegnerDeckenKrabbe(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Energy = 80;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    zRot = 180.0f;
    OwnDraw = true;
    AnimSpeed = 0.75f;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerDeckenKrabbe::DoDraw() {
    bool mirror = (BlickRichtung != DirectionEnum::LINKS);

    pGegnerGrafix[GegnerArt]->RenderSpriteRotated(xPos - TileEngine.XOffset,
                                                  yPos - TileEngine.YOffset, zRot, AnimPhase,
                                                  0xFFFFFFFF, mirror);

    // Test whether the player has touched the crab
    if (AdvanceDrawEffects)
        TestDamagePlayers(Timer.sync(8.0f));
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerDeckenKrabbe::DoKI() {
    clampAngle(zRot);

    const bool grounded = (blocku & (BLOCKWERT_WAND | BLOCKWERT_PLATTFORM | BLOCKWERT_GEGNERWAND |
                                     BLOCKWERT_SCHRAEGE_L | BLOCKWERT_SCHRAEGE_R)) != 0;
    if (Handlung != GEGNER::STEHEN) {
        if (grounded) {
            ySpeed = yAcc = 0.0f;
        } else {
            if (ySpeed == 0.0f)
                ySpeed = 5.0f;
            yAcc = 3.0f;
        }
    }

    switch (Handlung) {
        // Crab hangs on the ceiling
        case GEGNER::STEHEN: {
            // Shot or player underneath?
            //
            if (DamageTaken != 0.0f || (PlayerAbstandHoriz() < 100 && PlayerAbstandVert() < 800 && pAim->ypos > yPos)) {
                // Calculate rotational speed, depending on how far the ground is
                //
                const float landingY = TileEngine.ClipVerticalMotion(yPos, yPos + 20 * TILESIZE_Y, xPos,
                    GegnerRect[GegnerArt], BLOCKWERT_WAND | BLOCKWERT_PLATTFORM | BLOCKWERT_GEGNERWAND);
                zSpeed = 50.0f - (landingY - yPos) / TILESIZE_Y * 1.8f;
                ySpeed = 5.0f;
                yAcc = 5.0f;
                Handlung = GEGNER::FALLEN;
            }
        } break;

        // Krabbe has landed and turns towards the player
        case GEGNER::DREHEN: {
            zRot = 0.0f;
            AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
            if (AnimCount > AnimSpeed)  // Reached the limit?
            {
                AnimCount = 0.0f;    // Reset the counter
                AnimPhase--;         // Advance to the next animation frame
                if (AnimPhase <= 0)  // Has the animation finished?
                {
                    AnimPhase = 0;
                    AnimCount = 0.0f;
                    Handlung = GEGNER::DREHEN2;
                    BlickRichtung = Direction::invert(BlickRichtung);
                }
            }
        } break;

        // Krabbe has landed and turns towards the player
        case GEGNER::DREHEN2: {
            zRot = 0.0f;
            AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
            if (AnimCount > AnimSpeed)  // Reached the limit?
            {
                AnimCount = 0.0f;    // Reset the counter
                AnimPhase++;         // Advance to the next animation frame
                if (AnimPhase >= 4)  // Has the animation finished?
                {
                    AnimPhase = 5;
                    AnimCount = 0.0f;
                    Handlung = GEGNER::LAUFEN;
                }
            }
        } break;

        // Crab has landed and crawls towards the player
        case GEGNER::LAUFEN: {
            // Turning at the bevels?
            //
            if (Handlung != GEGNER::STEHEN && Handlung != GEGNER::FALLEN) {
                // Run up obliquely to the left
                if (BlickRichtung == DirectionEnum::RECHTS) {
                    if (blockl & BLOCKWERT_SCHRAEGE_L) {
                        if (zRot < 45.0f) {
                            zRot += Timer.sync(20.0f);
                            if (zRot > 45.0f)
                                zRot = 45.0f;
                        }
                    } else if (zRot > 0.0f) {
                        zRot -= Timer.sync(20.0f);
                        if (zRot < 0.0f)
                            zRot = 0.0f;
                    }
                }

                if (BlickRichtung == DirectionEnum::LINKS) {
                    if (blockr & BLOCKWERT_SCHRAEGE_R) {
                        if (zRot < 45.0f) {
                            zRot += Timer.sync(20.0f);
                            if (zRot > 45.0f)
                                zRot = 45.0f;
                        }
                    } else if (zRot > 0.0f) {
                        zRot -= Timer.sync(20.0f);
                        if (zRot < 0.0f)
                            zRot = 0.0f;
                    }
                }
            }

            xPos += Timer.sync(7.0f * static_cast<float>(Direction::asInt(Direction::invert(BlickRichtung))));

            AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
            if (AnimCount > AnimSpeed)  // Reached the limit?
            {
                AnimCount = 0.0f;     // Reset the counter
                AnimPhase++;          // Advance to the next animation frame
                if (AnimPhase >= 14)  // Has the animation finished?
                    AnimPhase = 5;
            }

            // Turning around?
            if ((BlickRichtung == DirectionEnum::LINKS && xPos + 35.0f > pAim->xpos + 35.0f) ||
                (BlickRichtung == DirectionEnum::RECHTS && xPos + 35.0f < pAim->xpos + 35.0f)) {
                Handlung = GEGNER::DREHEN;
                AnimCount = 0.0f;
                AnimPhase = 4;
            }
        } break;

        // Crab flies from the ceiling
        case GEGNER::FALLEN: {
            if (ySpeed > 30.0f) {
                ySpeed = 30.0f;
                yAcc = 0.0f;
            }

            if (zRot >= 180.0f)
                zRot += Timer.sync(zSpeed);
            else
                zRot = 0.0f;

            // Landed on the ground?
            if (grounded) {
                Handlung = GEGNER::DREHEN2;
                ySpeed = 0.0f;
                yAcc = 0.0f;
                AnimPhase = 1;
                AnimEnde = 4;
                AnimSpeed = 0.75f;
                Destroyable = true;

                if (xPos + 35.0f < pAim->xpos + 35.0f)
                    BlickRichtung = DirectionEnum::LINKS;
                if (xPos + 35.0f > pAim->xpos + 35.0f)
                    BlickRichtung = DirectionEnum::RECHTS;
            }
        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// Ceiling crab exploded
// --------------------------------------------------------------------------------------

void GegnerDeckenKrabbe::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 9000 + SDL_rand(2000), SOUND::EXPLOSION3);

    PartikelSystem.PushPartikel(xPos + 15.0f, yPos + 10.0f, LAVAKRABBE_KOPF);

    for (int i = 0; i < 4; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(30)),
                                    yPos - 10.0f + static_cast<float>(GetRandom(10)), EXPLOSION_MEDIUM2);

    for (int i = 0; i < 4; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(30)),
                                    yPos - 10.0f + static_cast<float>(GetRandom(10)), LAVAKRABBE_BEIN);
}
