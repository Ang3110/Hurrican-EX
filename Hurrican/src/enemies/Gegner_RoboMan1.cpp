// --------------------------------------------------------------------------------------
// The RoboMan1
//
// Flying and shooting rockets
// --------------------------------------------------------------------------------------

#include "Gegner_RoboMan1.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerRoboMan1::GegnerRoboMan1(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 150;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    AnimEnde = 0;
    AnimSpeed = 1.0f;

    ShotCount = 1.0f;
    SmokeCount = 0.2f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerRoboMan1::DoKI() {
    blocko = TileEngine.BlockOben(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt], true);
    blocku = TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt], true);
    blockl = TileEngine.BlockLinks(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt], true);
    blockr = TileEngine.BlockRechts(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt], true);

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
                if (AnimPhase == 14)
                    BlickRichtung = Direction::invert(BlickRichtung);

                AnimEnde = 0;
                AnimPhase = 0;
            }
        }
    }  // Animate

    // Smoke issuing
    SmokeCount -= Timer.sync(1.0f);
    if (SmokeCount < 0.0f) {
        SmokeCount += 0.1f;

        PartikelSystem.PushPartikel(xPos + 29.0f + static_cast<float>(GetRandom(5)),
                                    yPos + 90.0f, ROBOMANSMOKE);
        PartikelSystem.PushPartikel(xPos + 40.0f + static_cast<float>(GetRandom(5)),
                                    yPos + 90.0f, ROBOMANSMOKE);
    }

    // Always keep an eye on the player
    //
    if (AnimPhase == 0 && BlickRichtung == DirectionEnum::RECHTS && pAim->xpos + 45 < xPos + 45) {
        AnimPhase = 3;
        AnimStart = 0;
        AnimEnde = 14;
        AnimSpeed = 0.5f;
    }

    if (AnimPhase == 0 && BlickRichtung == DirectionEnum::LINKS && pAim->xpos + 45 > xPos + 45) {
        AnimPhase = 3;
        AnimStart = 0;
        AnimEnde = 14;
        AnimSpeed = 0.5f;
    }

    // Flying away from the player?
    if (PlayerAbstand() < 200 && Handlung != GEGNER::FALLEN) {
        if (pAim->xpos + 45 > xPos + 45)
            xPos -= Timer.sync(8.0f);
        if (pAim->xpos + 45 < xPos + 45)
            xPos += Timer.sync(8.0f);
    }

    // Flying to the player?
    if (PlayerAbstand() > 300 && Handlung != GEGNER::FALLEN) {
        if (pAim->xpos + 45 > xPos + 45)
            xPos += Timer.sync(8.0f);
        if (pAim->xpos + 45 < xPos + 45)
            xPos -= Timer.sync(8.0f);
    }

    // Maybe shooting.
    if (PlayerAbstand() < 500 && PlayerAbstand() > 50 && Handlung != GEGNER::FALLEN && AnimEnde == 0) {
        ShotCount -= Timer.sync(1.0f);

        if (ShotCount <= 0.0f) {
            SoundManager.PlayWave(100, 128, 11025, SOUND::GRANATE);

            if (BlickRichtung == DirectionEnum::LINKS)
                Projectiles.PushProjectile(xPos - 20.0f, yPos + 75.0f, ROBOROCKET, pAim);
            else
                Projectiles.PushProjectile(xPos + 70.0f, yPos + 75.0f, ROBOROCKET, pAim);

            ShotCount = 15.0f;
            AnimEnde = 3;
            AnimStart = 0;
            AnimPhase = 0;
            AnimSpeed = 1.0f;
            AnimCount = 0.0f;
        }
    }

    // yPosition with the player match
    if (Handlung != GEGNER::FALLEN) {
        if (yPos < pAim->ypos - 40)
            yAcc = 2.5f;
        if (yPos > pAim->ypos - 40)
            yAcc = -2.5f;

        ySpeed = std::clamp(ySpeed, -10.0f, 10.0f);
    }

    if ((blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND) && ySpeed < 0.0f)
        ySpeed *= -1.0f;

    if ((blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND) && ySpeed > 0.0f)
        ySpeed *= -1.0f;

    switch (Handlung) {
        // Robo crashes
        case GEGNER::FALLEN: {
            // Hit a wall?
            if (blockl & BLOCKWERT_WAND || blockr & BLOCKWERT_WAND || blocko & BLOCKWERT_WAND ||
                blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)
                Energy = 0.0f;

            // Maximum falling speed
            if (ySpeed > 35.0f)
                yAcc = 0.0f;

            // Smoking robo
            ShotCount -= Timer.sync(3.0f);
            if (ShotCount <= 0.0f) {
                PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(80)),
                                            yPos + static_cast<float>(GetRandom(90)), SMOKE);
                ShotCount = 1.0f;
            }
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the robo
    if (Handlung != GEGNER::FALLEN)
        TestDamagePlayers(Timer.sync(4.0f));

    // So much energy lost that the robo crashes?
    if (Energy <= 0.0f && Handlung != GEGNER::FALLEN) {
        Handlung = GEGNER::FALLEN;
        Energy = 60.0f;
        ySpeed = 3.0f;
        yAcc = 2.0f;

        /*		if (BlickRichtung == DirectionEnum::LINKS)
                    xSpeed = -5.0f;
                else
                    xSpeed = 5.0f;*/
    }
}

// --------------------------------------------------------------------------------------
// RoboMan Explodes
// --------------------------------------------------------------------------------------

void GegnerRoboMan1::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION3);

    for (int i = 0; i < 3; i++)
        PartikelSystem.PushPartikel(xPos - 40.0f + static_cast<float>(GetRandom(70)),
                                    yPos + static_cast<float>(GetRandom(40)), EXPLOSION_BIG);
    for (int i = 0; i < 10; i++)
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(70)),
                                    yPos + static_cast<float>(GetRandom(60)), EXPLOSION_MEDIUM2);
    for (int i = 0; i < 10; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(70)),
                                    yPos + 20.0f + static_cast<float>(GetRandom(60)), SPIDERSPLITTER);
}
