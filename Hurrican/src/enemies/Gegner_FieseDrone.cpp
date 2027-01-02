// --------------------------------------------------------------------------------------
// The Little Drone
//
// Surrounds the player and Ballert on him
// --------------------------------------------------------------------------------------

#include "Gegner_FieseDrone.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFieseDrone::GegnerFieseDrone(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 70;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    xSpeed = 0.0f;
    ySpeed = 0.0f;
    yAcc = 0.0f;
    AnimSpeed = 1.5f;
    AnimEnde = 12;
    ShotDelay = static_cast<float>(GetRandom(12) + 12);
    SmokeDelay = 0.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFieseDrone::DoKI() {
    static int flamex = 0;

    // Animate
    //
    AnimCount += Timer.getSpeedFactor();  // Advance the animation timer
    if (Handlung == GEGNER::LAUFEN) {
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;              // Reset the counter
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
                AnimPhase = AnimStart;  // Restart the animation
        }
    } else if (Handlung == GEGNER::DREHEN) {
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;             // Reset the counter
            AnimPhase++;               // Advance to the next animation frame
            if (AnimPhase > AnimEnde)  // Has the animation finished?
            {
                AnimCount = 0.0f;
                Handlung = GEGNER::DREHEN2;
                BlickRichtung = Direction::invert(BlickRichtung);
                xPos -= Direction::asInt(BlickRichtung) * 5.0f;
                AnimPhase = AnimEnde;
            }
        }
    } else if (Handlung == GEGNER::DREHEN2) {
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;        // Reset the counter
            AnimPhase--;          // Advance to the next animation frame
            if (AnimPhase <= 13)  // Has the animation finished?
            {
                AnimPhase = 0;  // Restart the animation
                AnimStart = 0;
                AnimEnde = 12;
                Handlung = GEGNER::LAUFEN;
                AnimSpeed = 1.5f;
            }
        }
    }

    // Fly toward the player
    //
    if (xPos + 30.0f < pAim->xpos + 35.0f)
        xAcc = 1.0f;
    if (xPos + 30.0f > pAim->xpos + 35.0f)
        xAcc = -1.0f;

    if (yPos < pAim->ypos - 100.0f)
        yAcc = 1.0f;
    if (yPos > pAim->ypos - 100.0f)
        yAcc = -1.0f;

    xSpeed = std::clamp(xSpeed, -10.0f, 10.0f);
    ySpeed = std::clamp(ySpeed, -8.0f, 8.0f);

    if (Handlung == GEGNER::LAUFEN && PlayerAbstand() < 600) {
        if (ShotDelay > 0.0f)
            ShotDelay -= Timer.sync(1.0f);
        else {
            ShotDelay = static_cast<float>(GetRandom(12) + 12);

            float ydiv = (pAim->ypos + 40.0f) - (yPos + 20.0f);

            if (ydiv == 0.0f)
                ydiv = 0.00001f;

            float xdiv = (pAim->xpos + 35.0f) - (xPos + 20.0f);

            // DKS - Use new Rad/Deg macros - converted to float:
            // newwinkel = (float)atan(xdiv / ydiv) * 180.0f / D3DX_PI + 180.0f;
            float newwinkel = RadToDeg(atanf(xdiv / ydiv)) + 180.0f;

            if (xdiv >= 0.0f && ydiv >= 0.0f)
                newwinkel = newwinkel;
            else if (xdiv > 0.0f && ydiv < 0.0f)
                newwinkel = 180.0f + newwinkel;
            else if (xdiv < 0.0f && ydiv > 0)
                newwinkel = 360.0f + newwinkel;
            else if (xdiv < 0.0f && ydiv < 0.0f)
                newwinkel = 180.0f + newwinkel;

            WinkelUebergabe = 360.0f - newwinkel;

            Projectiles.PushProjectile(xPos + 20.0f, yPos + 20.0f, FLUGLASER);
            PartikelSystem.PushPartikel(xPos + 20.0f, yPos + 20.0f, SMOKE);
            SoundManager.PlayWave(50, 128, 25000 + SDL_rand(5000), SOUND::LASERSHOT);
        }
    }

    if ((blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND) && ySpeed < 0.0f)
        ySpeed *= 1.0f;
    if ((blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND) && ySpeed > 0.0f)
        ySpeed *= 1.0f;
    if ((blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND) && xSpeed < 0.0f)
        xSpeed *= 1.0f;
    if ((blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND) && xSpeed > 0.0f)
        xSpeed *= 1.0f;

    switch (Handlung) {
        // Floundering in the air
        //
        case GEGNER::LAUFEN: {
            if ((xPos + 30.0f < pAim->xpos + 35.0f && BlickRichtung == DirectionEnum::LINKS) ||
                (xPos + 30.0f > pAim->xpos + 35.0f && BlickRichtung == DirectionEnum::RECHTS)) {
                Handlung = GEGNER::DREHEN;
                AnimPhase = 13;
                AnimStart = 13;
                AnimCount = 0.0f;
                AnimEnde = 17;
                AnimSpeed = 0.5f;
            }

        } break;
    }

    // Smoke
    //
    if (Handlung == GEGNER::LAUFEN) {
        if (BlickRichtung == DirectionEnum::LINKS)
            flamex = 31;
        else
            flamex = -12;
    } else {
        if (BlickRichtung == DirectionEnum::LINKS)
            flamex = 31 - (AnimPhase - 13) * 5;
        else
            flamex = -12 + (AnimPhase - 13) * 5;
    }

    SmokeDelay -= Timer.sync(1.0f);

    while (SmokeDelay < 0.0f) {
        SmokeDelay += 0.7f;

        PartikelSystem.PushPartikel(xPos + static_cast<float>(flamex), yPos + 28.0f, SMOKE);
    }

    // Test whether the player has touched the drone
    TestDamagePlayers(Timer.sync(1.0f));
}

// --------------------------------------------------------------------------------------
// FieseDrone Explodes
// --------------------------------------------------------------------------------------

void GegnerFieseDrone::GegnerExplode() {
    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos - 25.0f + static_cast<float>(GetRandom(40)),
                                    yPos - 25.0f + static_cast<float>(GetRandom(40)), EXPLOSION_MEDIUM2);
    for (int i = 0; i < 20; i++)
        PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(30)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(30)), LASERFUNKE2);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 80;
}
