// --------------------------------------------------------------------------------------
// The slime-bolster
//
// Jumping towards the player
// If it is destroyed, it will be divided into two smaller balls.
// Value1 indicates the size (0 - 60)
// Value2 specifies the new xSpeed
// If a bolt is less than 30, it does not divide anymore.
// --------------------------------------------------------------------------------------

#include "Gegner_SchleimBoller.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSchleimBoller::GegnerSchleimBoller(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::FALLEN;
    HitSound = 1;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;

    if (Value1 != 0)
        Size = Value1;
    else
        Size = 60;

    Energy = static_cast<float>(Size);

    xSpeed = static_cast<float>(Value2);
    OwnDraw = true;

    if (Value2 == 0)
        ySpeed = 0.0f;
    else
        ySpeed = -40.0f;

    AnimSpeed = 2.0f;
    AnimEnde = 2;

    yAcc = 8.0f;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerSchleimBoller::DoDraw() {
    // render differently depending on size
    //
    pGegnerGrafix[GegnerArt]->RenderSpriteScaled(xPos - TileEngine.XOffset + static_cast<float>(30 - Size / 2),
                                                 yPos - TileEngine.YOffset + static_cast<float>(60 - Size), Size,
                                                 Size, AnimPhase, 0xFFFFFFFF);

    // Do the lights still shine?
    //
    if (!AlreadyDrawn && options_Detail >= DETAIL_HIGH && Size > 0)
        Projectiles.QueueLight(Projectiles.LavaFlare, xPos - TileEngine.XOffset + 30 - Size,
                               yPos - TileEngine.YOffset + 40 - Size, 0x8888FF88, Size * 2);

    AlreadyDrawn = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSchleimBoller::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;

    if (Handlung == GEGNER::FALLEN)
        SimpleAnimation();

    // After animation on the ground, jump off again
    //
    else {
        AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;              // Reset the counter
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
            {
                Handlung = GEGNER::FALLEN;
                ySpeed = -static_cast<float>(GetRandom(10) + 30);
                yAcc = 8.0f;
                AnimPhase = 0;
                AnimEnde = 2;
                AnimSpeed = 2.0f;

                if (pAim->xpos + 35 > xPos + 30)
                    xSpeed = static_cast<float>(GetRandom(8) + 6);
                else
                    xSpeed = -static_cast<float>(GetRandom(8) + 6);
            }
        }
    }

    switch (Handlung) {
        // Rumhops
        //
        case GEGNER::FALLEN: {
            if (ySpeed > 50.0f) {
                ySpeed = 50.0f;
                yAcc = 0.0f;
            }

            // Dropped on the ground?
            //
            if (ySpeed > 0.0f && (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)) {
                Handlung = GEGNER::STEHEN;
                AnimEnde = 12;
                AnimSpeed = 0.5f;
                ySpeed = 0.0f;
                yAcc = 0.0f;
                xSpeed = 0.0f;
            }

            // bounce off the ceiling
            if (ySpeed < 0.0f && (blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND))
                ySpeed *= -1;

        } break;

        case GEGNER::STEHEN: {
        } break;
    }

    // Test whether the player has touched the MucusBoller
    TestDamagePlayers(Timer.sync(2.0f));
    Wegschieben(GegnerRect[GegnerArt], 2.0f);
}

// --------------------------------------------------------------------------------------
// Mucus bollards exploded
// --------------------------------------------------------------------------------------

void GegnerSchleimBoller::GegnerExplode() {
    // PartikelSystem.PushPartikel(xPos, yPos, EXPLOSION_GREEN);

    for (int i = 0; i < 3 + Size / 8; i++)
        PartikelSystem.PushPartikel(xPos + 15.0f + static_cast<float>(GetRandom(20)),
                                    yPos + 15.0f + static_cast<float>(GetRandom(20)), SCHLEIM);

    // DKS - Added function WaveIsPlaying() to SoundManagerClass:
    if (!SoundManager.WaveIsPlaying(SOUND::SCHLEIM))
        SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::SCHLEIM);  // Play the sound

    Player[0].Score += 150;

    // Two smaller bobbels spawn if still big enough
    //
    if (Size >= 30) {
        int mul = 1;

        if (xPos + 30 - Size / 2 > pAim->xpos + 35)
            mul = -1;

        Gegner.PushGegner(xPos + static_cast<float>(20 * mul), yPos, SCHLEIMBOLLER, Size - 8, 5, ChangeLight);
        Gegner.PushGegner(xPos - static_cast<float>(20 * mul), yPos, SCHLEIMBOLLER, Size - 8, -5, ChangeLight);
    }
}
