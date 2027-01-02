// --------------------------------------------------------------------------------------
// The Great Snow Ball
// --------------------------------------------------------------------------------------

#include "Gegner_SnowBomb.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSnowBomb::GegnerSnowBomb(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::INIT;
    Energy = 30;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    AnimSpeed = 0.5f;
    AnimEnde = 19;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerSnowBomb::DoDraw() {
    int anim;

    if (xSpeed < 0.0f)
        anim = AnimPhase;
    else
        anim = AnimEnde - AnimPhase;

    // Only render when the ball also rolls
    //
    if (Handlung != GEGNER::INIT)
        pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                               yPos - TileEngine.YOffset, anim, 0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSnowBomb::DoKI() {
    PlattformTest(GegnerRect[GegnerArt]);
    SimpleAnimation();

    // Update the current action
    //
    switch (Handlung) {
        // Then put it in the desired position (value1/value2)
        //
        case GEGNER::INIT: {
            // Release a snow bomb when the player is nearby
            //
            if (pAim->xpos > xPos)
                xSpeed = 15.0f;
            else
                xSpeed = -15.0f;

            Handlung = GEGNER::LAUFEN;
        } break;

        // Side balls
        //
        case GEGNER::LAUFEN: {
            if (!(blocku & BLOCKWERT_WAND)) {
                ySpeed = 10.0f;
                yAcc = 5.0f;
                Handlung = GEGNER::FALLEN;
            }
        } break;

        // Traps and, if necessary, jumping off the ground
        //
        case GEGNER::FALLEN: {
            if (ySpeed > 0.0f && (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)) {
                ySpeed *= -0.7f;

                if (ySpeed > -1.0f) {
                    ySpeed = 0.0f;
                    yAcc = 0.0f;
                    Handlung = GEGNER::LAUFEN;

                    // Position "straighten"
                    //
                    blocku = TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]);
                }

                for (int i = 0; i < 10; i++)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(50)),
                                                yPos + static_cast<float>(GetRandom(20)) + 50, WATERFLUSH2);

                SoundManager.PlayWave(100, 128, 6000 + SDL_rand(2000), SOUND::LANDEN);
            }

            if (ySpeed > 30.0f)
                ySpeed = 30.0f;
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the ball (only if he is not on it)
    //
    // TestDamagePlayers(Timer.sync(4.0f));

    // bounce on the wall (and lose energy in the process)
    //
    if ((xSpeed < 0.0f && blockl & BLOCKWERT_WAND) || (xSpeed > 0.0f && blockr & BLOCKWERT_WAND)) {
        Energy -= 1.0f;
        xSpeed *= -1.0f;
    }

    // Player move sideways when on ball on it
    //
    // for (int i = 0; i < NUMPLAYERS; i++)
    //	if (Player[i].AufPlattform == this)
    //		Player[i].xpos += Timer.sync(xSpeed / 2.0f);
}

// --------------------------------------------------------------------------------------
// Snow Bomb Explodes
// --------------------------------------------------------------------------------------

void GegnerSnowBomb::GegnerExplode() {
    for (int i = 0; i < 8; i++)
        Projectiles.PushProjectile(xPos + static_cast<float>(GetRandom(60)),
                                   yPos + static_cast<float>(GetRandom(50)), SNOWBOMBSMALL);

    for (int i = 0; i < 20; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(70)),
                                    yPos - 10.0f + static_cast<float>(GetRandom(70)), SNOWFLUSH);

    SoundManager.PlayWave(100, 128, 6000 + SDL_rand(2000), SOUND::LANDEN);

    for (int i = 0; i < NUMPLAYERS; i++)
        if (Player[i].AufPlattform == this)
            Player[i].AufPlattform = nullptr;
}
