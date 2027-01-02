// --------------------------------------------------------------------------------------
// The Spitter Bomb
//
// Bomb from which the sparrow comes out.
// Great explanation, right? ;
// --------------------------------------------------------------------------------------

#include "Gegner_Spitterbombe.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSpitterbombe::GegnerSpitterbombe(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 20;
    AnimEnde = 6;
    AnimSpeed = 0.5;
    ChangeLight = Light;
    Destroyable = true;
    ySpeed = 15.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSpitterbombe::DoKI() {
    // Animate
    //
    AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;  // Reset the counter
        AnimPhase++;    // Advance to the next animation frame

        PartikelSystem.PushPartikel(xPos - 5 + GetRandom(10), yPos, SMOKE);

        if (AnimPhase >= AnimEnde)  // Has the animation finished?
            AnimPhase = AnimStart;
    }

    // Test whether the player has touched the bomb
    //
    TestDamagePlayers(Timer.sync(1.0f));

    // Come up on the floor? Then let sparrows out
    if ((blocku & BLOCKWERT_WAND) || (blocku & BLOCKWERT_PLATTFORM)) {
        Energy = 0.0f;
        Gegner.PushGegner(xPos + 4.0f, yPos + 20.0f, SPITTER, 0, 0, false);
    }
}

// --------------------------------------------------------------------------------------
// Bomb Explodes
// --------------------------------------------------------------------------------------

void GegnerSpitterbombe::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 25.0f + static_cast<float>(GetRandom(20)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(50)), EXPLOSION_MEDIUM2);

    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(20)),
                                    yPos + static_cast<float>(GetRandom(40)), SPIDERSPLITTER);

    // Not exploded on the ground? Then he was shot down
    if (!(blocku & BLOCKWERT_WAND) && !(blocku & BLOCKWERT_PLATTFORM)) {
        Projectiles.PushProjectile(xPos + 10.0f, yPos + 30.0f, SPITTERBOMBESHOTLO);
        Projectiles.PushProjectile(xPos + 10.0f, yPos + 30.0f, SPITTERBOMBESHOTLM);
        Projectiles.PushProjectile(xPos + 10.0f, yPos + 30.0f, SPITTERBOMBESHOTLU);
        Projectiles.PushProjectile(xPos + 10.0f, yPos + 30.0f, SPITTERBOMBESHOTRO);
        Projectiles.PushProjectile(xPos + 10.0f, yPos + 30.0f, SPITTERBOMBESHOTRM);
        Projectiles.PushProjectile(xPos + 10.0f, yPos + 30.0f, SPITTERBOMBESHOTRU);
        Player[0].Score += 200;
    }
}
