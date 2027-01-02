// --------------------------------------------------------------------------------------
// The sparrow
//
// Moves only from left to right and turns around when it reaches a wall and shoots vertically upward at
// regular intervals
// --------------------------------------------------------------------------------------

#include "Gegner_Spitter.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSpitter::GegnerSpitter(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    AnimEnde = 4;
    AnimSpeed = 1.25f;
    Energy = 20;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSpitter::DoKI() {
    // Animate
    if (AnimEnde > 0)  // Is animation enabled?
    {
        AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;  // Reset the counter
            AnimPhase++;    // Advance to the next animation frame

            if (AnimPhase == 2) {
                Projectiles.PushProjectile(xPos + 8.0f, yPos, STRAIGHTSCHUSS);
                PartikelSystem.PushPartikel(xPos, yPos - 8.0f, SMOKE);
            }

            if (AnimPhase >= AnimEnde)  // Has the animation finished?
                AnimPhase = 0;          // Restart the animation
        }
    }  // Animate

    // Follow the player
    //

    if (PlayerAbstand() > 100) {
        if (pAim->xpos < xPos) {
            BlickRichtung = DirectionEnum::LINKS;
            xAcc = -2.0f;
        } else {
            BlickRichtung = DirectionEnum::RECHTS;
            xAcc = 2.0f;
        }
    }

    if (xSpeed < -7.0f) {
        xSpeed = -7.0f;
        xAcc = 0.0f;
    }

    if (xSpeed > 7.0f) {
        xSpeed = 7.0f;
        xAcc = 0.0f;
    }

    if (blocku & (BLOCKWERT_WAND | BLOCKWERT_PLATTFORM | BLOCKWERT_SCHRAEGE_L | BLOCKWERT_SCHRAEGE_R)) {
        ySpeed = 0.0f;
        yAcc = 0.0f;
    } else {
        if (ySpeed == 0.0f)
            ySpeed = 5.0f;
        yAcc = 3.0f;
    }

    // Turning around on the wall
    //

    if (xSpeed < 0.0f) {
        if (!(blocku & BLOCKWERT_SCHRAEGE_L) && (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND))
            xSpeed *= -1.0f;
    }

    if (xSpeed > 0.0f) {
        if (!(blocku & BLOCKWERT_SCHRAEGE_R) && (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND))
            xSpeed *= -1.0f;
    }

    // Test whether the player has touched the sparrow
    //
    TestDamagePlayers(Timer.sync(1.0f));
}

// --------------------------------------------------------------------------------------
// Spinner exploded
// --------------------------------------------------------------------------------------

void GegnerSpitter::GegnerExplode() {
    Player[0].Score += 50;

    PartikelSystem.PushPartikel(xPos - 10.0f, yPos - 10.0f, EXPLOSION_MEDIUM);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound
}
