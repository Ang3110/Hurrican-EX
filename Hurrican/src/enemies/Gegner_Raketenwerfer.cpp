// --------------------------------------------------------------------------------------
// The Rocket Launcher
//
// Located on the ceiling or floor and shoots rockets when the player gets too close
// --------------------------------------------------------------------------------------

#include "Gegner_Raketenwerfer.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerRaketenwerfer::GegnerRaketenwerfer(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 60;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    AnimSpeed = 1.3f;
    AnimEnde = 9;
    TestBlock = false;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerRaketenwerfer::DoKI() {
    // Animate when the player is nearby

    if (PlayerAbstand() < 600 && pAim->ypos > yPos)
        AnimCount += Timer.getSpeedFactor();  // Advance the animation timer

    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;  // Reset the counter
        AnimPhase++;    // Advance to the next animation frame

        // Rocket shooting
        if (AnimPhase == 6) {
            SoundManager.PlayWave(100, 128, 11025, SOUND::GRANATE);
            Projectiles.PushProjectile(xPos + 2.0f, yPos + 5.0f, ROCKETWERFER, pAim);
        }

        if (AnimPhase > AnimEnde)  // Animation from the front?
        {
            AnimPhase = AnimStart;  // Then from the front
            AnimCount = -2.0f;      // and a short break
        }
    }
}

// --------------------------------------------------------------------------------------
// Rocket Launcher Explodes
// --------------------------------------------------------------------------------------

void GegnerRaketenwerfer::GegnerExplode() {
    PartikelSystem.PushPartikel(xPos - 20.0f, yPos - 15.0f, EXPLOSION_BIG);

    for (int i = 0; i < 20; i++) {
        PartikelSystem.PushPartikel(xPos - 8.0f + static_cast<float>(GetRandom(40)),
                                    yPos - 8.0f + static_cast<float>(GetRandom(20)), SMOKE);
    }

    SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::EXPLOSION4);  // Play the sound

    Player[0].Score += 400;
}
