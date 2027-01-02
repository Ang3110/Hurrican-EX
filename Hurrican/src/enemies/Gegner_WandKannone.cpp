// --------------------------------------------------------------------------------------
// The WandKannone in FlugSack Level
//
// Hangs on the wall and ballers regularly (Value2)
// Value1 = 0 enemy looks left
// Value1 = 1 enemy looks right
// --------------------------------------------------------------------------------------

#include "Gegner_WandKannone.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerWandKannone::GegnerWandKannone(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 30;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimStart = 0;
    AnimEnde = 0;
    AnimSpeed = 0.0f;
    AnimCount = static_cast<float>(Value1);
    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerWandKannone::DoKI() {
    // Setting the direction
    //
    if (Value2 == 0)
        BlickRichtung = DirectionEnum::LINKS;
    else
        BlickRichtung = DirectionEnum::RECHTS;

    // Animate
    if (AnimEnde > 0)  // Is animation enabled?
    {
        AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;              // Reset the counter
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
            {
                AnimPhase = AnimStart;  // Restart the animation
                AnimEnde = 0;
                AnimCount = static_cast<float>(Value1);
                Handlung = GEGNER::LAUFEN;
            }
        }
    }  // Animate

    // Update the current action
    //
    switch (Handlung) {
        case GEGNER::LAUFEN: {
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount <= 0.0f) {
                AnimCount = 0.0f;
                Handlung = GEGNER::SCHIESSEN;
                AnimEnde = 3;
                AnimSpeed = 0.5f;
                AnimStart = 0;
                AnimPhase = 0;

                // Delivering projectile
                //
                if (PlayerAbstand() < 600) {
                    SoundManager.PlayWave(100, 128, 22050, SOUND::LASERSHOT);
                    if (BlickRichtung == DirectionEnum::LINKS) {
                        Projectiles.PushProjectile(xPos - 18.0f, yPos + 15.0f, WALKER_LASER);
                        PartikelSystem.PushPartikel(xPos - 24.0f, yPos - 10.0f, LASERFLAME);

                    } else {
                        Projectiles.PushProjectile(xPos + 30.0f, yPos + 15.0f, WALKER_LASER2);
                        PartikelSystem.PushPartikel(xPos + 21.0f, yPos - 10.0f, LASERFLAME);
                    }
                }
            }
        } break;

        default:
            break;

    }  // switch
}

// --------------------------------------------------------------------------------------
// WallCan exploded
// --------------------------------------------------------------------------------------

void GegnerWandKannone::GegnerExplode() {
    for (int i = 0; i < 10; i++)
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(42)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(32)), EXPLOSION_MEDIUM2);

    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

    Player[0].Score += 150;  // Award points
}
