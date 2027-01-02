// --------------------------------------------------------------------------------------
// The rocket hanging on the edge
//
// When the Hurrican gets close, time runs out.
// --------------------------------------------------------------------------------------

#include "Gegner_SideRocket.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSideRocket::GegnerSideRocket(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::INIT;
    Energy = 50;
    ChangeLight = Light;
    Destroyable = true;
    Value1 = Wert1;

    if (Wert2 == 0)
        Value2 = 10;
    else  // 10 = Default value for the deceleration
        Value2 = Wert2;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSideRocket::DoKI() {
    if (Value1 == 0)
        BlickRichtung = DirectionEnum::LINKS;
    else
        BlickRichtung = DirectionEnum::RECHTS;

    switch (Handlung) {
        // Jaeger is "activated", i.e. the timer is started
        //
        case GEGNER::INIT: {
            AnimCount = static_cast<float>(Value2);

            if (PlayerAbstandVert() < 100 && PlayerAbstandHoriz() < 400 &&
                ((Value1 == 0 && xPos > pAim->xpos) || (Value1 != 0 && xPos < pAim->xpos)))
                Handlung = GEGNER::STEHEN;
        } break;

        // Timer is running out
        //
        case GEGNER::STEHEN: {
            AnimCount -= Timer.sync(1.0f);

            // Timer to end? Rocket to launch
            //
            if (AnimCount <= 0.0f) {
                AnimCount = 0.1f;
                Handlung = GEGNER::LAUFEN;
                SoundManager.PlayWave(75, 128, 8000 + SDL_rand(4000), SOUND::ROCKET);

                if (Value1 == 0) {
                    xSpeed = -20.0f;
                    xAcc = -5.0f;
                } else {
                    xSpeed = 20.0f;
                    xAcc = 5.0f;
                }
            }

        } break;

        // Rocket flies
        //
        case GEGNER::LAUFEN: {
            if (xSpeed < -30.0f)
                xSpeed = -30.0f;
            else if (xSpeed > 30.0f)
                xSpeed = 30.0f;

            // Propulsion Particles
            //
            AnimCount -= Timer.sync(1.0f);

            while (AnimCount <= 0.0f) {
                AnimCount += 0.05f;

                if (Value1 == 0)
                    PartikelSystem.PushPartikel(xPos + 35.0f, yPos + 3.0f, ROCKETSMOKE);
                else
                    PartikelSystem.PushPartikel(xPos - 5.0f, yPos + 3.0f, ROCKETSMOKE);
            }

            // Flying against the wall? Then exploding
            //
            if ((Value1 == 0 && blockl & BLOCKWERT_WAND) || (Value1 == 1 && blockr & BLOCKWERT_WAND))

                Energy = 0.0f;

        } break;

        default:
            break;
    }  // switch

    // Players hit?
    // Then explode and pull off energy
    //
    TestDamagePlayers(25.0f, true);
}

// --------------------------------------------------------------------------------------
// SideRocket Explodes
// --------------------------------------------------------------------------------------

void GegnerSideRocket::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

    PartikelSystem.PushPartikel(xPos - 10, yPos - 20, EXPLOSION_MEDIUM2);

    for (int i = 0; i < 10; i++) {
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(20)),
                                    yPos - 10.0f + static_cast<float>(GetRandom(20)), MINIFLARE);
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(20)),
                                    yPos - 10.0f + static_cast<float>(GetRandom(20)), SPIDERSPLITTER);
    }

    Player[0].Score += 50;
}
