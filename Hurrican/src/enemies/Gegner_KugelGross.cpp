// --------------------------------------------------------------------------------------
// The large spiked ball
//
// Just jumping in the aisle
// Depending on how high it was placed above the ground in the editor, it will also jump around later.
// If it is destroyed, it is divided into 2 smaller balls
// --------------------------------------------------------------------------------------

#include "Gegner_KugelGross.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerKugelGross::GegnerKugelGross(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 40;
    BlickRichtung = DirectionEnum::LINKS;
    yAcc = 5.0f;                                         // Dropping
    Value1 = Wert1;
    Value2 = Wert2;
    if (Value1 != 0)  // Use predefined speed if applicable
        xSpeed = static_cast<float>(Value1);
    else
        xSpeed = (GetRandom(2) == 0) ? -8.0f : 8.0f;  // x-direction at the beginning random
    AnimSpeed = 0.3f;
    AnimStart = 0;
    AnimEnde = 19;
    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerKugelGross::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;
    AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;  // Reset the counter

        // Animate forwards or backwards, depending on which direction the ball is flying
        //
        if (xSpeed > 0.0f) {
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
                AnimPhase = AnimStart;  // Restart the animation
        } else {
            AnimPhase--;                // Go back one animation frame
            if (AnimPhase < AnimStart)  // Has the animation finished?
                AnimPhase = AnimEnde;   // Restart from the last frame
        }
    }  // Animate

    // Setting the limit for y-movement
    //
    if (ySpeed > 20.0f)
        ySpeed = 20.0f;

    // Update the current action
    //
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Ball bouncing along the corridor
        {
            // vertically hopping off
            //
            if ((ySpeed > 0.0f &&  // Floor
                 (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND ||
                  blocku & BLOCKWERT_PLATTFORM)) ||  // Ceiling
                (ySpeed < 0.0f && (blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND))) {
                ySpeed *= -1.0f;

                // Set minimum jump height
                //
                if (ySpeed < 0.0f && ySpeed > -18.0f)
                    ySpeed = -18.0f;
            }

            // Hop horizontally
            //
            if ((xSpeed < 0.0f &&                                                // Left
                 (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND)) ||  // Right
                (xSpeed > 0.0f && (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND)))
                xSpeed *= -1.0f;
        } break;

        default:
            break;
    }  // switch

    // Does the ball touch the player?
    //
    TestDamagePlayers(Timer.sync(6.0f));
}

// --------------------------------------------------------------------------------------
// Spiked ball explosion
// --------------------------------------------------------------------------------------

void GegnerKugelGross::GegnerExplode() {
    // Spawning two new balls
    Gegner.PushGegner(xPos + 12.0f, yPos + 12.0f, KUGELMEDIUM, -8, 0, ChangeLight);
    Gegner.PushGegner(xPos + 12.0f, yPos + 12.0f, KUGELMEDIUM, 8, 0, ChangeLight);

    // Explosion
    PartikelSystem.PushPartikel(xPos - 20.0f, yPos - 20.0f, EXPLOSION_BIG);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION4);  // Play the sound

    Player[0].Score += 300;
}
