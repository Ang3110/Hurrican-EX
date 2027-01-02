// --------------------------------------------------------------------------------------
// The Flight Cannon
//
// Surrounds the player and Ballert down on him
// --------------------------------------------------------------------------------------

#include "Gegner_FlugKanone.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFlugKanone::GegnerFlugKanone(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 30;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    xSpeed = 0.0f;
    ySpeed = 0.0f;
    yAcc = 0.0f;
    AnimSpeed = 1.0f;
    AnimEnde = 19;
    ShotDelay = 0.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFlugKanone::DoKI() {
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

    // Fly toward the player
    if (xPos + 30 < pAim->xpos + 35)
        xAcc = 2.5f;
    if (xPos + 30 > pAim->xpos + 35)
        xAcc = -2.5f;

    if (yPos < pAim->ypos - 100)
        yAcc = 2.5f;
    if (yPos > pAim->ypos - 100)
        yAcc = -2.5f;

    xSpeed = std::clamp(xSpeed, -20.0f, 20.0f);
    ySpeed = std::clamp(ySpeed, -10.0f, 10.0f);

    if (ShotDelay > 0.0f)
        ShotDelay -= Timer.sync(1.0f);
    if (ShotDelay <= 0.0f) {
        if (Skill == SKILL_EASY)
            ShotDelay = 10.0f;
        if (Skill == SKILL_MEDIUM)
            ShotDelay = 7.5f;
        if (Skill >= SKILL_HARD)
            ShotDelay = 5.0f;

        if (abs(static_cast<int>(pAim->xpos - xPos)) < 100 && PlayerAbstand() < 300) {
            Projectiles.PushProjectile(xPos + 30.0f, yPos + 40.0f, FLUGLASER);
            PartikelSystem.PushPartikel(xPos + 24.0f, yPos + 30.0f, SMOKE);
            SoundManager.PlayWave(50, 128, 30000, SOUND::LASERSHOT);
        }
    }

    if ((blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND) && ySpeed < 0.0f)
        ySpeed *= 1.0f;
    if ((blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND) && ySpeed > 0.0f)
        ySpeed *= 1.0f;
    if ((blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND) && xSpeed < 0.0f)
        xSpeed *= 1.0f;
    if ((blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND) && xSpeed > 0.0f)
        xSpeed *= 1.0f;
#if 0
    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Race through the area
        {
        } break;

        default:
            break;
    }  // switch
#endif
    // Test whether the player has touched the flight cannon
    TestDamagePlayers(Timer.sync(1.0f));
}

// --------------------------------------------------------------------------------------
// Flight Cannon Explodes
// --------------------------------------------------------------------------------------

void GegnerFlugKanone::GegnerExplode() {
    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 20.0f + static_cast<float>(GetRandom(45)),
                                    yPos - 20.0f + static_cast<float>(GetRandom(45)), EXPLOSION_MEDIUM2);
    for (int i = 0; i < 20; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(65)),
                                    yPos + static_cast<float>(GetRandom(35)), LASERFUNKE2);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 150;
}
