// --------------------------------------------------------------------------------------
// The Giant Caterpillar
//
// creeps towards the player and shoots 2 search shots at the right distance
// --------------------------------------------------------------------------------------

#include "Boss_RiesenRaupe.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerRiesenRaupe::GegnerRiesenRaupe(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 800;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    AnimEnde = 10;
    AnimSpeed = 1.5f;
    BlickRichtung = DirectionEnum::LINKS;
    ShotCount = 0;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerRiesenRaupe::DoKI() {
    // Animate
    AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;  // Reset the counter
        AnimPhase++;    // Advance to the next animation frame

        if (AnimPhase > AnimEnde)  // Has the animation finished?
        {
            AnimPhase = AnimStart;
            xSpeed = 0.0f;

            if (PlayerAbstand() > 400 || ShotCount == 0) {
                ShotCount = GetRandom(5);
                AnimEnde = 10;
                AnimSpeed = 1.5f;
            }

            // Maybe shooting?
            //
            else {
                // Shooting if players are too close
                ShotCount--;

                AnimPhase = 10;
                AnimEnde = 13;
                AnimSpeed = 1.5f;

                PartikelSystem.PushPartikel(xPos + 30.0f, yPos - 2.0f, SMOKE);
                PartikelSystem.PushPartikel(xPos + 120.0f, yPos - 2.0f, SMOKE);

                Projectiles.PushProjectile(xPos + 30.0f, yPos - 2.0f, PFLANZESHOT, pAim);
                Projectiles.PushProjectile(xPos + 120.0f, yPos - 2.0f, PFLANZESHOT, pAim);

                SoundManager.PlayWave(100, 128, 11025, SOUND::ROCKET);
            }
        }
    }

    if (AnimPhase < 10) {
        if (BlickRichtung == DirectionEnum::LINKS)
            xSpeed = -1.0f;
        else
            xSpeed = 1.0f;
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
    if ((blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND) && xSpeed < 0.0f) {
        BlickRichtung = DirectionEnum::RECHTS;
        xSpeed *= -1;
    }

    if ((blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND) && xSpeed > 0.0f) {
        BlickRichtung = DirectionEnum::LINKS;
        xSpeed *= -1;
    }

    // Test whether the player has touched the caterpillar
    TestDamagePlayers(Timer.sync(5.0f));
}

// --------------------------------------------------------------------------------------
// Giant crawler exploded
// --------------------------------------------------------------------------------------

void GegnerRiesenRaupe::GegnerExplode() {
    // Creating explosions
    for (int i = 0; i < 10; i++) {
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(180)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(60)), EXPLOSION_BIG);
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(180)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(60)), SPIDERSPLITTER);
    }

    for (int i = 0; i < 20; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(180)),
                                    yPos - 10.0f + static_cast<float>(GetRandom(60)), EXPLOSION_MEDIUM2);

    for (int i = 0; i < 300; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(180)),
                                    yPos + static_cast<float>(GetRandom(50)), ROCKETSMOKE);

    SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::EXPLOSION3);  // Play the sound

    Player[0].Score += 250;
}
