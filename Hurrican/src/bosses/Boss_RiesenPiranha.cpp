// --------------------------------------------------------------------------------------
// The Giant Piranha
//
// Swims from one side of the pool to another and spits when the player is nearby small piranhas
// --------------------------------------------------------------------------------------

#include "Boss_RiesenPiranha.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerRiesenPiranha::GegnerRiesenPiranha(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    AnimStart = 0;
    AnimEnde = 4;
    AnimSpeed = 2.0f;
    xSpeed = -7.0;
    ySpeed = 0.0f;
    xAcc = 0.0f;
    yAcc = 0.0f;
    Energy = 3000;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerRiesenPiranha::DoKI() {
    // Animate
    if (AnimEnde > 0)  // Is animation enabled?
    {
        AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;              // Reset the counter
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
                AnimPhase = AnimStart;  // Restart the animation
        }
    }  // Animate

    // Creating bubbles by chance
    if (GetRandom(10) == 0)
        PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(230)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(190)), BUBBLE);

    // Reverse direction on a wall collision
    if (BlickRichtung == DirectionEnum::LINKS)
        if (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND) {
            xSpeed = 0;
            Handlung = GEGNER::DREHEN;
            AnimPhase = 4;
            AnimStart = 0;
            AnimEnde = 8;
        }

    if (BlickRichtung == DirectionEnum::RECHTS)
        if (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND) {
            xSpeed = 0;
            xPos -= 1.0f;
            Handlung = GEGNER::DREHEN;
            AnimPhase = 4;
            AnimStart = 0;
            AnimEnde = 8;
        }

    // Players in the water and within sight?
    if (pAim->InLiquid == true && PlayerAbstand() <= 300) {
        // If necessary, spit out small piranha
        if (AnimPhase == 0 && AnimCount == 0.0f && GetRandom(2) == 0) {
            Gegner.PushGegner(xPos + 110.0f, yPos + 100.0f, PIRANHA, 0, 0, ChangeLight);
        }

        if (pAim->ypos - 70 < yPos &&  // Players above or
            !(blocko & BLOCKWERT_WAND) && !(blocko & BLOCKWERT_GEGNERWAND))
            yPos -= Timer.sync(6.0f);

        if (pAim->ypos - 70 > yPos &&  // Below the piranha
            !(blocku & BLOCKWERT_WAND) && !(blocku & BLOCKWERT_GEGNERWAND))
            yPos += Timer.sync(6.0f);  // Then swim on him.
    }

    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Piranha is swimming around
        {
            if (pAim->InLiquid == true &&  // Players in the water and
                PlayerAbstand() <= 300)    // in sight?
            {
                // Piranha left or right past the player?
                // Then turn around and follow.
                if (Handlung == GEGNER::LAUFEN) {
                    if ((BlickRichtung == DirectionEnum::LINKS && pAim->xpos > xPos + GegnerRect[GegnerArt].right - 20) ||

                        (BlickRichtung == DirectionEnum::RECHTS && pAim->xpos + pAim->CollideRect.right < xPos)) {
                        xSpeed = 0;
                        Handlung = GEGNER::DREHEN;
                        AnimPhase = 4;
                        AnimStart = 0;
                        AnimEnde = 8;
                    }
                }
            } else {
                if (BlickRichtung == DirectionEnum::LINKS)
                    xSpeed = -7.0f;
                else
                    xSpeed = 7.0f;
            }
        } break;

        case GEGNER::DREHEN:  // Piranha turns around
        {
            if (AnimPhase == AnimStart) {
                Handlung = GEGNER::LAUFEN;
                AnimEnde = 4;
                AnimStart = 0;
                AnimPhase = 0;

                if (BlickRichtung == DirectionEnum::LINKS)  // Swimming in the other direction from now on
                {
                    BlickRichtung = DirectionEnum::RECHTS;
                    xSpeed = 7.0f;
                } else {
                    BlickRichtung = DirectionEnum::LINKS;
                    xSpeed = -7.0f;
                }
            }
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the piranha
    TestDamagePlayers(Timer.sync(5.0f));
}

// --------------------------------------------------------------------------------------
// Giant Piranha Explodes
// --------------------------------------------------------------------------------------

void GegnerRiesenPiranha::GegnerExplode() {
    // Creating shreds
    for (int i = 0; i < 8; i++)
        PartikelSystem.PushPartikel(xPos + 64.0f + static_cast<float>(GetRandom(64)),
                                    yPos + 64.0f + static_cast<float>(GetRandom(64)), PIRANHATEILE2);

    // and n more air bubbles.
    for (int i = 0; i < 100; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(256)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(210)), BUBBLE);

    // Blood clouds for this
    for (int i = 0; i < 70; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(256)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(210)), PIRANHABLUT);

    // Letting go of extra life
    Gegner.PushGegner(xPos + 110.0f, yPos + 100.0f, ONEUP, 0, 0, ChangeLight);

    // SoundManager.PlayWave(100, 128, -SDL_rand(2000)+11025, SOUND::EXPLOSION1);	// Play the sound

    Player[0].Score += 4000;
}
