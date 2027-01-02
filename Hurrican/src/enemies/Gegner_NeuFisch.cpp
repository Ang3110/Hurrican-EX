// --------------------------------------------------------------------------------------
// The New Fish
//
// Swim like the old fish in the water, and go for the Hurrican
// --------------------------------------------------------------------------------------

#include "Gegner_NeuFisch.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerNeuFisch::GegnerNeuFisch(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    HitSound = 1;
    Energy = 60;
    AnimEnde = 9;
    AnimSpeed = 0.5f;
    AnimCount = 0.0f;
    ChangeLight = Light;
    Destroyable = true;
    pFest = nullptr;
    MoveSpeed = 5.0f + static_cast<float>(GetRandom(50)) / 10.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerNeuFisch::DoKI() {
    // Animate
    //
    AnimCount += Timer.getSpeedFactor();  // Advance the animation timer
    if (Handlung == GEGNER::LAUFEN || Handlung == GEGNER::SPECIAL) {
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;              // Reset the counter
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
                AnimPhase = AnimStart;  // Restart the animation
        }
    } else if (Handlung == GEGNER::DREHEN) {
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;              // Reset the counter
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
            {
                AnimCount = 0.0f;
                Handlung = GEGNER::DREHEN2;
                BlickRichtung = Direction::invert(BlickRichtung);
            }
        }
    } else if (Handlung == GEGNER::DREHEN2) {
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;       // Reset the counter
            AnimPhase--;         // Advance to the next animation frame
            if (AnimPhase <= 9)  // Has the animation finished?
            {
                AnimPhase = AnimStart;  // Restart the animation
                AnimEnde = 9;
                Handlung = GEGNER::LAUFEN;
                AnimSpeed = 0.5f;

                xSpeed = Direction::asInt(BlickRichtung) * MoveSpeed;
            }
        }
    }

    // Follow the player
    //
    ySpeed = 0.0f;

    if (Handlung != GEGNER::SPECIAL) {
        // Tracing
        xSpeed = Direction::asInt(BlickRichtung) * MoveSpeed;

        if (pAim->InLiquid == true) {
            if (yPos < pAim->ypos - 8 && (blocku & BLOCKWERT_WASSER))
                ySpeed = static_cast<float>(GetRandom(50) + 50) / 10.0f;
            if (yPos > pAim->ypos - 8 && (blocko & BLOCKWERT_WASSER))
                ySpeed = -static_cast<float>(GetRandom(50) + 50) / 10.0f;
        }
    }

    switch (Handlung) {
        // In the soup floundering
        //
        case GEGNER::LAUFEN: {

            bool onWall = (BlickRichtung == DirectionEnum::LINKS && ((blockl & BLOCKWERT_WAND) || (blockl & BLOCKWERT_GEGNERWAND))) ||
                          (BlickRichtung == DirectionEnum::RECHTS && ((blockr & BLOCKWERT_WAND) || (blockr & BLOCKWERT_GEGNERWAND)));

            if (onWall || (pAim->InLiquid == true && ((xPos + 30 < pAim->xpos + 35 && BlickRichtung == DirectionEnum::LINKS) ||
                                                      (xPos + 30 > pAim->xpos + 35 && BlickRichtung == DirectionEnum::RECHTS)))) {
                Handlung = GEGNER::DREHEN;
                AnimPhase = 9;
                AnimCount = 0.0f;
                AnimEnde = 14;
                AnimSpeed = 0.3f;
                xSpeed = 0.0f;
                ySpeed = 0.0f;
            }

            blockl = blockr = 0;

            RECT_struct rect;
            rect.top = 32;
            rect.bottom = 40;

            if (BlickRichtung == DirectionEnum::LINKS) {
                rect.left = 10;
                rect.right = 20;
            } else {
                rect.left = 70;
                rect.right = 80;
            }

            // Pinned down?
            for (int p = 0; p < NUMPLAYERS; p++)
                if (SpriteCollision(Player[p].xpos, Player[p].ypos, Player[p].CollideRect, xPos, yPos, rect) == true) {
                    pFest = &Player[p];
                    TestBlock = false;
                    Handlung = GEGNER::SPECIAL;
                    AnimSpeed = 0.3f;

                    Value1 = static_cast<int>(pAim->xpos - xPos);
                    Value2 = static_cast<int>(pAim->ypos - yPos);

                    AnimPhase = 0;
                    AnimEnde = 9;
                    AnimSpeed = 0.5f;
                }
        } break;

        // Fish Sticks to Player
        case GEGNER::SPECIAL: {
            pFest->GegnerDran = true;
            AnimPhase = 0;
            TestDamagePlayers(Timer.sync(1.5f));

            xPos = pFest->xpos - Value1;
            yPos = pFest->ypos - Value2;

            if (pFest->Handlung == PlayerActionEnum::RADELN ||
                    pFest->Handlung == PlayerActionEnum::RADELN_FALL) {
                Handlung = GEGNER::LAUFEN;
                ;
                AnimEnde = 9;
                AnimSpeed = 0.5f;
                AnimCount = 0.0f;
                TestBlock = true;

                if (pFest->InLiquid == false)
                    Energy = 0.0f;
            }
        } break;
    }
}

// --------------------------------------------------------------------------------------
// NewFish Explodes
// --------------------------------------------------------------------------------------

void GegnerNeuFisch::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

    for (int i = 0; i < 10; i++) {
        // Creating shreds
        PartikelSystem.PushPartikel(xPos - 20.0f + static_cast<float>(GetRandom(90)),
                                    yPos - 5.0f + static_cast<float>(GetRandom(70)), PIRANHATEILE);

        // and n more air bubbles.
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(90)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(70)), BUBBLE);
    }

    // Blood cloud for this
    //
    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(60)),
                                    yPos + static_cast<float>(GetRandom(40)), PIRANHABLUT);

    Player[0].Score += 250;
}
