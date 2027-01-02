// --------------------------------------------------------------------------------------
// The Spider Bomb
//
// Runs towards the player and explodes on him
// --------------------------------------------------------------------------------------

#include "Gegner_SpiderBomb.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSpiderBomb::GegnerSpiderBomb(int Wert1, int Wert2, bool Light) {
    AnimStart = 0;
    AnimEnde = 5;
    AnimSpeed = 0.75f;
    BlickRichtung = DirectionEnum::LINKS;
    xAcc = 0.0f;
    Energy = 30;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;

    // Spitted out by the spider machine?
    if (Wert1 == 99) {
        Handlung = GEGNER::FALLEN;
        AnimPhase = 6;
        xSpeed = static_cast<float>(GetRandom(10)) + 20.0f;
        ySpeed = -(static_cast<float>(GetRandom(10)) + 30.0f);
        yAcc = 5.0f;
    } else {
        Handlung = GEGNER::LAUFEN;
        xSpeed = 0.0;
        ySpeed = 0.0f;
        yAcc = 0.0f;
    }
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSpiderBomb::DoKI() {
    if (Handlung == GEGNER::LAUFEN)
        SimpleAnimation();

    // Reverse direction on a wall collision
    if (BlickRichtung == DirectionEnum::LINKS)
        if (blockl & BLOCKWERT_WAND)  // || blockl & BLOCKWERT_GEGNERWAND
        {
            BlickRichtung = DirectionEnum::RECHTS;
            xSpeed = -xSpeed;
        }

    if (BlickRichtung == DirectionEnum::RECHTS)
        if (blockr & BLOCKWERT_WAND)  // || blockr & BLOCKWERT_GEGNERWAND
        {
            BlickRichtung = DirectionEnum::LINKS;
            xSpeed = -xSpeed;
        }

    const bool onGround = blocku & (BLOCKWERT_WAND | BLOCKWERT_PLATTFORM | BLOCKWERT_SCHRAEGE_L | BLOCKWERT_SCHRAEGE_R);

    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Spider running around
        {
            // No more ground under your feet?
            if (!onGround) {
                Handlung = GEGNER::FALLEN;
                yAcc = 5.0f;
                ySpeed = 1.0f;
            }

            // Players to the left of the bomb?
            if (pAim->xpos + 35 < xPos + 25) {
                xAcc = -4.0f;
                BlickRichtung = DirectionEnum::LINKS;
            } else {
                xAcc = 4.0f;
                BlickRichtung = DirectionEnum::RECHTS;
            }

            // Limiting speed
            if (xSpeed > 10.0f) {
                xSpeed = 10.0f;
                xAcc = 0.0f;
            }

            if (xSpeed < -10.0f) {
                xSpeed = -10.0f;
                xAcc = 0.0f;
            }

            // Players in range? Then go lurking
            if (PlayerAbstand() < 150) {
                Handlung = GEGNER::SPECIAL;
                AnimPhase = 5;
                AnimCount = 5.0f;
                xSpeed = 0.0f;
                xAcc = 0.0f;
                ySpeed = 0.0f;
            }

        } break;

        // Stay short on the ground
        case GEGNER::SPECIAL: {
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount <= 0.0f) {
                Handlung = GEGNER::FALLEN;
                AnimPhase = 6;
                ySpeed = -22.0f;
                yPos -= 5.0f;
                yAcc = 5.0f;

                if (pAim->xpos + 35 > xPos + 15)
                    xSpeed = 25.0f;
                else
                    xSpeed = -25.0f;
            }
        } break;

        case GEGNER::SPRINGEN: {
        } break;

        case GEGNER::FALLEN:  // Spider falls down
        {
            // Ground under your feet again? Then walk normally
            if (onGround) {
                Handlung = GEGNER::LAUFEN;
                ySpeed = 0.0f;
                yAcc = 0.0f;
                AnimPhase = 0;
            }
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the bomb
    TestDamagePlayers(20.0f, true);
}

// --------------------------------------------------------------------------------------
// Explode
// --------------------------------------------------------------------------------------

void GegnerSpiderBomb::GegnerExplode() {
    ShakeAtCenter(5);

    for (int i = 0; i < 6; i++)
        PartikelSystem.PushPartikel(xPos + 60.0f + static_cast<float>(GetRandom(80)),
                                    yPos + 40.0f + static_cast<float>(GetRandom(30)), EXPLOSION_MEDIUM2);

    PartikelSystem.PushPartikel(xPos - 20.0f,
                                yPos - 40.0f, EXPLOSION_BIG);

    for (int i = 0; i < 4; i++)
        PartikelSystem.PushPartikel(xPos + 10.0f,
                                    yPos + 10.0f, SPLITTER);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION3);  // Play the sound

    Player[0].Score += 250;
}
