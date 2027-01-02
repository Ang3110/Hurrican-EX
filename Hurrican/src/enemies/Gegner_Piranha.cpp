// --------------------------------------------------------------------------------------
// The Piranha
//
// Swimming from one side of the pool to the other and flits towards the player when he is nearby
// --------------------------------------------------------------------------------------

#include "Gegner_Piranha.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Piranha constructor

GegnerPiranha::GegnerPiranha(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    HitSound = 1;
    AnimStart = 0;
    AnimEnde = 10;
    AnimSpeed = 0.75f;
    if (GetRandom(2) == 0)
        BlickRichtung = DirectionEnum::LINKS;
    else
        BlickRichtung = DirectionEnum::RECHTS;
    xSpeed = -8.0;
    ySpeed = 0.0f;
    xAcc = 0.0f;
    yAcc = 0.0f;
    Energy = 30;
    Value1 = Wert1;
    Value2 = Wert2;

    // Spitted by the bigfish
    if (Value1 == 98) {
        Value1 = 99;
        Value2 = 0;
        Handlung = GEGNER::SPECIAL;

        xSpeed = -20.0f - GetRandom(20);
        xsave = xSpeed;
        ySpeed = static_cast<float>(Wert2) * 3;
        ysave = ySpeed;

        AnimCount = 1.0f;
    } else

        if (Value2 != 1)
        Value2 = GetRandom(20) + 2;
    ChangeLight = Light;
    Destroyable = true;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerPiranha::DoDraw() {
    // Piranha rendering
    //
    bool mirror = (BlickRichtung != DirectionEnum::LINKS);

    // Attacking players?
    int off;
    if (Value1 == 99)
        off = 0;

    // Or just swimming around.
    else
        off = 20;

    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, off + AnimPhase, 0xFFFFFFFF,
                                           mirror);
}

// --------------------------------------------------------------------------------------
// Piranha movement AI

void GegnerPiranha::DoKI() {
    if (Handlung != GEGNER::SPECIAL)
        SimpleAnimation();

    // Reverse direction on a wall collision
    //
    if ((xSpeed < 0.0f && (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND)) ||
        (xSpeed > 0.0f && (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND)))

    {
        xSpeed = 0;
        Handlung = GEGNER::DREHEN;
        AnimPhase = 10;
        AnimStart = 0;
        AnimEnde = 15;
    }

    // Players in the water and within sight?
    if (pAim->InLiquid == true && Value1 == 99 && (PlayerAbstand() <= 150 || Value2 == 1)) {
        if (pAim->ypos + 4 + Value2 < yPos &&  // Players above or
            !(blocko & BLOCKWERT_WAND) && !(blocko & BLOCKWERT_GEGNERWAND) && blocko & BLOCKWERT_WASSER)
            yPos -= Timer.sync(4.0f);

        if (pAim->ypos + 4 + Value2 > yPos &&  // Below the piranha
            !(TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]) & BLOCKWERT_WAND) &&
            !(TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]) & BLOCKWERT_GEGNERWAND))
            yPos += Timer.sync(4.0f);  // Then swim on him.
    }

    // Update the current action
    //
    switch (Handlung) {
        case GEGNER::SPECIAL: {
            AnimCount -= Timer.sync(0.1f);

            xSpeed = xsave * AnimCount;
            ySpeed = ysave * AnimCount;

            if (AnimCount < 0.0f) {
                xSpeed = 0.0;
                ySpeed = 0.0f;
                Value2 = 1;
                Value1 = 99;
                Handlung = GEGNER::LAUFEN;
            }

        } break;

        case GEGNER::LAUFEN:  // Piranha is swimming around
        {
            if (pAim->InLiquid == true &&                                 // Players in the water and
                Value1 == 99 && (PlayerAbstand() <= 150 || Value2 == 1))  // in sight?
            {
                if (BlickRichtung == DirectionEnum::LINKS)  // Then swim faster
                    xSpeed = -14.0f;
                else
                    xSpeed = 14.0f;

                // Piranha left or right past the player?
                // Then turn around and follow.
                if (Handlung == GEGNER::LAUFEN) {
                    if ((BlickRichtung == DirectionEnum::LINKS && pAim->xpos > xPos + GegnerRect[GegnerArt].right - 20) ||

                        (BlickRichtung == DirectionEnum::RECHTS && pAim->xpos + pAim->CollideRect.right < xPos)) {
                        xSpeed = 0;
                        Handlung = GEGNER::DREHEN;
                        AnimPhase = 10;
                        AnimStart = 0;
                        AnimEnde = 15;
                    }
                }
            } else {
                if (BlickRichtung == DirectionEnum::LINKS)
                    xSpeed = -static_cast<float>(GetRandom(10) + 4);
                else
                    xSpeed = static_cast<float>(GetRandom(10) + 4);
            }
        } break;

        case GEGNER::DREHEN:  // Piranha turns around
        {
            if (AnimPhase == AnimStart) {
                Handlung = GEGNER::LAUFEN;
                AnimEnde = 10;
                AnimStart = 0;
                AnimPhase = 0;

                if (BlickRichtung == DirectionEnum::LINKS)  // Swimming in the other direction from now on
                {
                    BlickRichtung = DirectionEnum::RECHTS;
                    xSpeed = 8.0f;
                } else {
                    BlickRichtung = DirectionEnum::LINKS;
                    xSpeed = -8.0f;
                }
            }
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the piranha
    TestDamagePlayers(Timer.sync(1.0f));
}

// --------------------------------------------------------------------------------------
// Piranha Explodes

void GegnerPiranha::GegnerExplode() {
    // Creating shreds and bubbles

    for (int i = 0; i < 3; i++)
        PartikelSystem.PushPartikel(xPos - 20.0f + static_cast<float>(GetRandom(45)),
                                    yPos - 5.0f + static_cast<float>(GetRandom(30)), PIRANHATEILE);

    for (int i = 0; i < 3; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(45)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(30)), BUBBLE);

    // Blood cloud for this
    PartikelSystem.PushPartikel(xPos + 2.0f,
                                yPos - 5.0f, PIRANHABLUT);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 200;
}
