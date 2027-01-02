// --------------------------------------------------------------------------------------
// The wall crab
//
// Crawls around the wall at flight level and jumps on the Hurrican
// --------------------------------------------------------------------------------------

#include "Gegner_WandKrabbe.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerWandKrabbe::GegnerWandKrabbe(int Wert1, int Wert2, bool Light) :
    lastPlayerAction(DirectionEnum::LINKS),
    rot(0.0f)
{
    Handlung = GEGNER::LAUFEN;
    Energy = 100;
    ChangeLight = Light;
    Destroyable = true;
    Value1 = Wert1;
    Value2 = Wert2;
    OwnDraw = true;
    AnimEnde = 10;
    AnimStart = 1;
    AnimSpeed = 0.75f;
    ySpeed = 3.0f;

}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerWandKrabbe::DoDraw() {
    bool mirrored = (BlickRichtung != DirectionEnum::RECHTS);

    // Just in flight? Then rotates render
    if (Handlung == GEGNER::DREHEN || Handlung == GEGNER::FALLEN || Handlung == GEGNER::EXPLODIEREN)
        pGegnerGrafix[GegnerArt]->RenderSpriteRotated(xPos - TileEngine.XOffset,
                                                      yPos - TileEngine.YOffset, rot, AnimPhase,
                                                      0xFFFFFFFF);
    // Otherwise render normally along the wall
    else {
        pGegnerGrafix[GegnerArt]->itsRect = pGegnerGrafix[GegnerArt]->itsPreCalcedRects[AnimPhase];
        pGegnerGrafix[GegnerArt]->RenderMirroredSprite(xPos - TileEngine.XOffset,
                                                       yPos - TileEngine.YOffset, 0xFFFFFFFF,
                                                       mirrored, ySpeed < 0.0f);
    }
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerWandKrabbe::DoKI() {
    if (Handlung != GEGNER::DREHEN && Handlung != GEGNER::EXPLODIEREN)
        SimpleAnimation();

    blockl = TileEngine.BlockLinks(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt], true);
    blockr = TileEngine.BlockRechts(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt], true);

    if (blockl & BLOCKWERT_WAND)
        BlickRichtung = DirectionEnum::RECHTS;
    else
        BlickRichtung = DirectionEnum::LINKS;

    // Turn around walls above and below
    if (((blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND) && ySpeed < 0.0f) ||
        (((blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND) && ySpeed > 0.0f) && Handlung == GEGNER::LAUFEN))
        ySpeed *= -1.0f;

    switch (Handlung) {
        // Walking along the wall
        //
        case GEGNER::LAUFEN: {
            // Enemies near the player?
            //
            if (abs(static_cast<int>(pAim->ypos - yPos)) < 100.0f) {
                float absx = pAim->xpos + 35 - (xPos + 20);
                float absy = pAim->ypos + 40 - (yPos + 20) - 160;

                xSpeed = absx / 10.0f;
                ySpeed = absy / 10.0f;
                yAcc = 3.25f;

                Handlung = GEGNER::DREHEN;
            }
        } break;

        // Flying towards the player and turning
        //
        case GEGNER::DREHEN: {
            rot += Timer.sync(static_cast<float>(GetRandom(50) + 20));

            clampAngle(rot);

            if (ySpeed > 20.0f)
                ySpeed = 20.0f;

        } break;

        // Falling down after "shaking off"
        //
        case GEGNER::FALLEN: {
            rot += Timer.sync(static_cast<float>(GetRandom(50) + 20));

            clampAngle(rot);

            if (ySpeed > 40.0f)
                ySpeed = 40.0f;

        } break;

        case GEGNER::EXPLODIEREN: {
            rot += Timer.sync(static_cast<float>(GetRandom(50) + 20));

            clampAngle(rot);

            if (ySpeed > 40.0f)
                ySpeed = 40.0f;

            // ricochet on the wall
            //

            if ((blockl & BLOCKWERT_WAND && xSpeed < 0.0f) || (blockr & BLOCKWERT_WAND && xSpeed > 0.0f))
                xSpeed *= -1.0f;

            // Smoking
            //
            AnimCount -= Timer.sync(1.0f);

            while (AnimCount <= 0.0f) {
                AnimCount += 0.2f;

                PartikelSystem.PushPartikel(xPos + 8.0f + static_cast<float>(GetRandom(5)),
                                            yPos + 25.0f + static_cast<float>(GetRandom(5)), SMOKE3);
                PartikelSystem.PushPartikel(xPos + 8.0f + static_cast<float>(GetRandom(5)),
                                            yPos + 28.0f + static_cast<float>(GetRandom(5)), FUNKE);
            }

            // Explosive in impact
            //
            if (blocku & BLOCKWERT_WAND)
                Energy = 0.0f;

        } break;

        case GEGNER::SPECIAL: {
            // Enemy targeting can switch between co-op views. An attached
            // spider stays on the rider it actually hit.
            const auto &host = rider ? *rider : *pAim;
            xPos = host.xpos + Value1;
            yPos = host.ypos + Value2;

            if (xPos + 15 < host.xpos + 35)
                BlickRichtung = DirectionEnum::LINKS;
            else
                BlickRichtung = DirectionEnum::RECHTS;

            bool release = host.Energy <= 0.0f || host.Handlung == PlayerActionEnum::TOT;
            if (rider) {
                // The drone changes facing only when its manual turn animation
                // finishes. Two reversals make a full turn, even across frames.
                if (host.Aktion[AKTION_SHOOT])
                    halfTurns = 0;
                else if (host.Blickrichtung != lastPlayerAction)
                    ++halfTurns;
                lastPlayerAction = host.Blickrichtung;
                release |= !host.OnDrone() || halfTurns >= 2;
            } else if (!(host.Aktion[AKTION_LINKS] && host.Aktion[AKTION_RECHTS])) {
                // Preserve the original left/right shake on foot.
                if (lastPlayerAction == DirectionEnum::LINKS && host.Aktion[AKTION_RECHTS]) {
                    lastPlayerAction = DirectionEnum::RECHTS;
                    Value2 += GetRandom(4) + 2;
                }

                if (lastPlayerAction == DirectionEnum::RECHTS && host.Aktion[AKTION_LINKS]) {
                    lastPlayerAction = DirectionEnum::LINKS;
                    Value2 += GetRandom(4) + 2;
                }
                release |= Value2 > 80;
            }

            if (release) {
                rider = nullptr;
                ySpeed = 5.0f;
                yAcc = 3.0f;
                Handlung = GEGNER::FALLEN;
            }

        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the crab
    // If so, then she will stick to him.
    if (Handlung == GEGNER::DREHEN &&
        SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], pAim->xpos, pAim->ypos, pAim->CollideRect) == true) {
        rot = 0.0f;
        xSpeed = 0.0f;
        ySpeed = 0.0f;
        xAcc = 0.0f;
        yAcc = 0.0f;
        AnimPhase = 0;
        AnimEnde = 0;

        // Damage to players
        //
        pAim->DamagePlayer(10.0f);

        Handlung = GEGNER::SPECIAL;
        if (pAim->OnDrone()) {
            rider = pAim;
            lastPlayerAction = rider->Blickrichtung;
            halfTurns = 0;
        }

        // Recognize the position of the player
        //
        Value1 = static_cast<int>(xPos - pAim->xpos);
        Value2 = static_cast<int>(yPos - pAim->ypos);

        Value1 = std::clamp(Value1, -10, 50);
        Value2 = std::clamp(Value2, -30, 80);
    }

    // No more energy, but not yet to "smear"? then let smear ;
    //
    if (Handlung != GEGNER::EXPLODIEREN && (Energy <= 0.0f || (blocku & BLOCKWERT_WAND && Handlung != GEGNER::LAUFEN))) {
        Energy = 100.0f;

        AnimEnde = 0;
        AnimPhase = 0;
        AnimCount = 0.1f;

        ySpeed = -15.0f;
        yAcc = 3.0f;

        if (BlickRichtung == DirectionEnum::RECHTS)
            xSpeed = static_cast<float>(GetRandom(8) + 4);
        else
            xSpeed = -static_cast<float>(GetRandom(8) + 4);

        Handlung = GEGNER::EXPLODIEREN;

        SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION1);
        PartikelSystem.PushPartikel(xPos - 20, yPos, EXPLOSION_MEDIUM2);
    }

    // Out of the screen? Explode
    //
    if (yPos > TileEngine.YOffset + 550.0f)
        Energy = 0.0f;
}

// --------------------------------------------------------------------------------------
// Wall crab exploded
// --------------------------------------------------------------------------------------

void GegnerWandKrabbe::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION1);

    for (int i = 0; i < 6; i++)
        PartikelSystem.PushPartikel(xPos - 20.0f + static_cast<float>(GetRandom(10)),
                                    yPos + static_cast<float>(GetRandom(30)), EXPLOSION_MEDIUM2);

    for (int i = 0; i < 20; i++) {
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(30)),
                                    yPos + static_cast<float>(GetRandom(64)), FUNKE);
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(25)),
                                    yPos + static_cast<float>(GetRandom(50)), SPIDERSPLITTER);
    }

    Player[0].Score += 100;
}
