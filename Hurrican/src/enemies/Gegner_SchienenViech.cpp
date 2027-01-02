// --------------------------------------------------------------------------------------
// The rail enemy
//
// Runs along rails towards the Hurrican
// --------------------------------------------------------------------------------------

#include "Gegner_SchienenViech.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSchienenViech::GegnerSchienenViech(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 80;
    AnimSpeed = 1.0f;
    AnimEnde = 4;
    ChangeLight = Light;
    Destroyable = true;
    TestBlock = false;
    OwnDraw = true;
    xAcc = 4.0f;
}

// --------------------------------------------------------------------------------------
// Own draw function
// --------------------------------------------------------------------------------------

void GegnerSchienenViech::DoDraw() {

    D3DCOLOR col = 0xFFCCCCCC;

    // Draw comes here only now so that the enemy is rendered over all level tiles
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, AnimPhase, col);

    AlreadyDrawn = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSchienenViech::DoKI() {
    // temporary position for enemy wall check (wallcheck completely momming out so that he is not in the
    // The rail is stuck ;
    //
    float x = xPos;
    float y = yPos;
    blockl = TileEngine.BlockLinks(x, y, x, y, GegnerRect[GegnerArt]);
    blockr = TileEngine.BlockRechts(x, y, x, y, GegnerRect[GegnerArt]);

    if ((((blockl & BLOCKWERT_GEGNERWAND) || (blockl & BLOCKWERT_WAND)) && xSpeed < 0.0f) ||
        (((blockr & BLOCKWERT_GEGNERWAND) || (blockl & BLOCKWERT_WAND)) && xSpeed > 0.0f)) {
        Handlung = GEGNER::LAUFEN;
        xSpeed *= -1.0f;
        xAcc *= -1.0f;
    }

    AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;  // Reset the counter

        // Animate forwards or backwards, depending on which direction the creep is heading
        //
        if (xSpeed < 0.0f) {
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
            {
                AnimPhase = AnimStart;  // Restart the animation

                // Fire
                //
                if (pAim->ypos < yPos)
                    Projectiles.PushProjectile(xPos + 18.0f, yPos - 8.0f, STRAIGHTSCHUSS);
                else
                    Projectiles.PushProjectile(xPos + 18.0f, yPos + 48.0f, STRAIGHTSCHUSS2);
            }
        } else {
            AnimPhase--;                // Go back one animation frame
            if (AnimPhase < AnimStart)  // Has the animation finished?
            {
                AnimPhase = AnimEnde;  // Restart from the last frame

                // Fire
                //
                if (pAim->ypos < yPos)
                    Projectiles.PushProjectile(xPos + 18.0f, yPos - 8.0f, STRAIGHTSCHUSS);
                else
                    Projectiles.PushProjectile(xPos + 18.0f, yPos + 48.0f, STRAIGHTSCHUSS2);
            }
        }
    }  // Animate

    switch (Handlung) {
        // Not tracking players
        case GEGNER::LAUFEN: {
            // Players seen in the direction of travel? Then pursue again
            if ((xSpeed > 0.0f && pAim->xpos + 35 > xPos + 24) || (xSpeed < 0.0f && pAim->xpos + 35 < xPos + 24))
                Handlung = GEGNER::VERFOLGEN;

        } break;

        // Follow the player
        case GEGNER::VERFOLGEN: {
            if (PlayerAbstandHoriz() < 250) {
                if (pAim->xpos + 35 > xPos + 24)
                    xAcc = 4.0f;
                else
                    xAcc = -4.0f;
            }
        } break;
    }

    // Limit tracking speed when approaching the player
    //
    xSpeed = std::clamp(xSpeed, -20.0f, 20.0f);

    // Limit the tracking speed when it is on the player
    //
    if (PlayerAbstandHoriz() < 60) {
        if (xSpeed > 15.0f) {
            xAcc = 0.0f;
            xSpeed = 15.0f;
        }
        if (xSpeed < -15.0f) {
            xAcc = 0.0f;
            xSpeed = -15.0f;
        }
    }
}

// --------------------------------------------------------------------------------------
// RailsExplode
// --------------------------------------------------------------------------------------

void GegnerSchienenViech::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION3);

    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(30)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(40)), EXPLOSION_MEDIUM2);

    Player[0].Score += 500;
}
