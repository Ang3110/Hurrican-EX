// --------------------------------------------------------------------------------------
// The big star in the flight drone level
//
// Blow off the wall and shoot from time to time
// --------------------------------------------------------------------------------------

#include "Gegner_StarBig.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerStarBig::GegnerStarBig(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimStart = 0;
    AnimEnde = 4;
    AnimSpeed = 0.75f;
    AnimCount = 0.0f;
    ChangeLight = Light;
    Destroyable = true;
    ShotCount = 0;

    ySpeed = 12.0f;
    yAcc = 0.0f;
    xAcc = 0.0f;

    // Fly toward the player
    //
    if (pAim->xpos + 80 < xPos)
        xSpeed = -12.0f;
    else
        xSpeed = 12.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerStarBig::DoKI() {
    if (xSpeed > 0.0f)
        BlickRichtung = DirectionEnum::RECHTS;
    else
        BlickRichtung = DirectionEnum::LINKS;

    // Animate
    AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;              // Reset the counter
        AnimPhase++;                // Advance to the next animation frame
        if (AnimPhase >= AnimEnde)  // Has the animation finished?
        {
            AnimPhase = AnimStart;  // Restart the animation
            ShotCount++;

            // Fire
            //
            if (ShotCount > Skill + 2) {
                ShotCount = 0;
                SoundManager.PlayWave(100, 128, 15000 + SDL_rand(4000), SOUND::CANON);
                Projectiles.PushProjectile(xPos + 36.0f, yPos + 36.0f, SUCHSCHUSS);
            }
        }
    }  // Animate

    // Update the current action
    //
    switch (Handlung) {
        case GEGNER::LAUFEN: {
            // Turn around on the walls
            //
            if ((xSpeed < 0.0f && blockl & BLOCKWERT_WAND) || (xSpeed > 0.0f && blockr & BLOCKWERT_WAND))
                xSpeed *= -1.0f;

            if ((ySpeed < 0.0f && blocko & BLOCKWERT_WAND) || (ySpeed > 0.0f && blocku & BLOCKWERT_WAND) ||
                (ySpeed < 0.0f && yPos - TileEngine.YOffset < 0.0f) ||
                (ySpeed > 0.0f && yPos - TileEngine.YOffset > 400.0f))
                ySpeed *= -1.0f;
        } break;

        default:
            break;

    }  // switch

    // Check for contact with the player
    TestDamagePlayers(Timer.sync(2.0f));
}

// --------------------------------------------------------------------------------------
// StarBig Explodes
// --------------------------------------------------------------------------------------

void GegnerStarBig::GegnerExplode() {
    PartikelSystem.PushPartikel(xPos - 20.0f, yPos - 20.0f, EXPLOSION_GIANT);

    for (int i = 0; i < 10; i++)
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(80)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(80)), EXPLOSION_MEDIUM2);

    for (int i = 0; i < 15; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(80)),
                                    yPos + static_cast<float>(GetRandom(80)), LONGFUNKE);

    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION3);

    Player[0].Score += 150;  // Award points
}
