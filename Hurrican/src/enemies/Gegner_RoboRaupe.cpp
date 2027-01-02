// --------------------------------------------------------------------------------------
// The robot caterpillar
//
// Crawls towards the player and shoots 3 fireballs at regular intervals
// --------------------------------------------------------------------------------------

#include "Gegner_RoboRaupe.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerRoboRaupe::GegnerRoboRaupe(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 60;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    AnimEnde = 9;
    AnimSpeed = 1.0f;
    BlickRichtung = DirectionEnum::LINKS;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerRoboRaupe::DoKI() {
    // Animate
    AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;             // Reset the counter
        AnimPhase++;               // Advance to the next animation frame
        if (AnimPhase > AnimEnde)  // Has the animation finished?
            AnimPhase = AnimStart;

        if (AnimPhase == 5)  // Moving
        {
            if (BlickRichtung == DirectionEnum::LINKS)
                xPos -= 18.0f;
            else
                xPos += 18.0f;

            // Shooting if players are too close
            if (PlayerAbstand(true) < 200 && GetRandom(2) == 0) {
                if (BlickRichtung == DirectionEnum::RECHTS) {
                    Projectiles.PushProjectile(xPos + 31.0f, yPos + 10.0f, ARCSHOT);

                    WinkelUebergabe = 1.5f;
                    Projectiles.PushProjectile(xPos + 15.0f, yPos + 10.0f, ARCSHOTLEFT);
                    Projectiles.PushProjectile(xPos + 51.0f, yPos + 10.0f, ARCSHOTRIGHT);
                } else {
                    Projectiles.PushProjectile(xPos + 50.0f, yPos + 10.0f, ARCSHOT);

                    WinkelUebergabe = 1.5f;
                    Projectiles.PushProjectile(xPos + 32.0f, yPos + 10.0f, ARCSHOTLEFT);
                    Projectiles.PushProjectile(xPos + 70.0f, yPos + 10.0f, ARCSHOTRIGHT);
                }

                SoundManager.PlayWave(100, 128, 11025, SOUND::GRANATE);
            }
        }
    }

    // Falling down?
    if (!(blocku & BLOCKWERT_WAND) && !(blocku & BLOCKWERT_PLATTFORM)) {
        yAcc = 3.0f;

        if (ySpeed > 20.0f)
            ySpeed = 20.0f;
    } else {
        ySpeed = 0.0f;
        yAcc = 0.0f;
    }

    // Turn around?
    if (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND)
        BlickRichtung = DirectionEnum::RECHTS;
    if (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND)
        BlickRichtung = DirectionEnum::LINKS;

    // Test whether the player has touched the caterpillar
    TestDamagePlayers(Timer.sync(5.0f));
}

// --------------------------------------------------------------------------------------
// Explode
// --------------------------------------------------------------------------------------

void GegnerRoboRaupe::GegnerExplode() {
    // Creating blue explosions
    for (int i = 0; i < 50; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(90)),
                                    yPos - 10.0f + static_cast<float>(GetRandom(40)), BLUE_EXPLOSION);

    for (int i = 0; i < 300; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(90)),
                                    yPos + 5.0f + static_cast<float>(GetRandom(25)), ROCKETSMOKEBLUE);

    SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::EXPLOSION3);  // Play the sound

    Player[0].Score += 250;
}
