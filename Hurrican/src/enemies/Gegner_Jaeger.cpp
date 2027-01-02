// --------------------------------------------------------------------------------------
// The interceptor
//
// First fly past in the background and then rush down from above
// --------------------------------------------------------------------------------------

#include "Gegner_Jaeger.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerJaeger::GegnerJaeger(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::INIT;
    ySpeed = -20.0f;
    Energy = 120;
    ChangeLight = Light;
    Destroyable = false;
    Value1 = Wert1;
    Value2 = Wert2;
    OwnDraw = true;
    AnimEnde = 15;
    AnimStart = 0;
    AnimSpeed = 0.5f;
    smokeDelay = 0.1f;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerJaeger::DoDraw() {
    // Flying high
    //
    if (Handlung == GEGNER::DREHEN)
        pGegnerGrafix[GegnerArt]->RenderSpriteScaled(xPos - TileEngine.XOffset,
                                                     yPos - TileEngine.YOffset, 35, 26, AnimPhase,
                                                     0xFFFFFFFF);
    // and flying down
    //
    else if (Handlung == GEGNER::DREHEN2)
        pGegnerGrafix[GegnerArt]->RenderSpriteRotated(xPos - TileEngine.XOffset,
                                                      yPos - TileEngine.YOffset, 180, AnimPhase,
                                                      0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerJaeger::DoKI() {
    SimpleAnimation();

    switch (Handlung) {
        // Jaeger is "activated" (put under the Hurrican so he can fly up from there)
        //
        case GEGNER::INIT: {
            Handlung = GEGNER::DREHEN;
            yPos += 512.0f;
        } break;

        // Enemy flies from the bottom up
        //
        case GEGNER::DREHEN: {
            Destroyable = false;

            // Enemy upstairs out of screeb? then briefly put in pause mode
            //
            if (yPos - TileEngine.YOffset < -53.0f) {
                Handlung = GEGNER::STEHEN;
                smokeDelay = 50.0f;
            }

        } break;

        // Enemy flies from top to bottom
        //
        case GEGNER::DREHEN2: {
            // Enemies at the bottom of the screen?
            //
            if (yPos - TileEngine.YOffset > RENDERHEIGHT) {
                Energy = 0.0f;
            }

            // Propulsion Particles

            smokeDelay -= Timer.sync(1.0f);

            while (smokeDelay <= 0.0f) {
                smokeDelay += 0.1f;

                PartikelSystem.PushPartikel(xPos + 18.0f, yPos - 8.0f, ROCKETSMOKE);
                PartikelSystem.PushPartikel(xPos + 40.0f, yPos - 8.0f, ROCKETSMOKE);
            }

        } break;

        // Wait until Counter expires, and then fly down
        //
        case GEGNER::STEHEN: {
            smokeDelay -= Timer.sync(10.0f);

            if (smokeDelay <= 0.0f) {
                smokeDelay = 0.1f;
                Destroyable = true;
                ySpeed = 22.0f;
                Handlung = GEGNER::DREHEN2;
            }

        } break;

        default:
            break;
    }  // switch

    // Players hit while flying down?
    // Then explode and pull off energy
    //
    if (Handlung == GEGNER::DREHEN2)
        TestDamagePlayers(50.0f, true);
}

// --------------------------------------------------------------------------------------
// Jaeger Explodes
// --------------------------------------------------------------------------------------

void GegnerJaeger::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION1);

    for (int i = 0; i < 6; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(30)),
                                    yPos - 8.0f + static_cast<float>(GetRandom(30)), EXPLOSION_MEDIUM2);

    for (int i = 0; i < 20; i++) {
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(30)),
                                    yPos + static_cast<float>(GetRandom(64)), MINIFLARE);
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(25)),
                                    yPos + static_cast<float>(GetRandom(50)), SPIDERSPLITTER);
    }

    Player[0].Score += 100;
}
