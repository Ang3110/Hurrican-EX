// --------------------------------------------------------------------------------------
// The StelzSack
//
// falls into the elevator and then balloons
// --------------------------------------------------------------------------------------

#include "Gegner_StelzSack.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerStelzSack::GegnerStelzSack(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::NOTVISIBLE;
    Energy = 80;
    if (Wert1 == 0)
        Value1 = static_cast<int>(g_Fahrstuhl_Speed + 25.0f);
    else
        Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    AnimStart = 0;
    AnimSpeed = 0.75f;
    ySpeed = g_Fahrstuhl_Speed;
    yAcc = 10.0f;

    // Players coughing up
    if (xPos + 50 > pAim->xpos + 35)
        BlickRichtung = DirectionEnum::LINKS;
    else
        BlickRichtung = DirectionEnum::RECHTS;

    TestBlock = false;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerStelzSack::DoKI() {
    // Setting y position at elevator height
    if (Handlung != GEGNER::INIT && Handlung != GEGNER::FALLEN)
        yPos = g_Fahrstuhl_yPos - 147;

    switch (Handlung) {
        // Bag is "activated" (set over the Hurrican so that it can fall from there)
        case GEGNER::NOTVISIBLE: {
            Handlung = GEGNER::FALLEN;
            yPos -= RENDERHEIGHT + 160.0f;
            if (yPos < 0.0f)
                yPos = 0.0f;
        } break;

        // The sack falls down
        case GEGNER::FALLEN: {
            if (ySpeed > 80.0f + g_Fahrstuhl_Speed) {
                ySpeed = 80.0f + g_Fahrstuhl_Speed;
                yAcc = 0.0f;
            }

            if (yPos + 147 > g_Fahrstuhl_yPos) {
                ySpeed = 0.0f;
                yPos = g_Fahrstuhl_yPos - 147;
                Handlung = GEGNER::STEHEN;
                AnimEnde = 10;
                AnimStart = 9;
                AnimPhase = 2;
                AnimSpeed = 0.75f;
            }
        } break;

        case GEGNER::STEHEN:  // Commodities and cushions
        {
            AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
            if (AnimCount > AnimSpeed)  // Reached the limit?
            {
                AnimCount = 0;       // Reset the counter
                AnimPhase++;         // Advance to the next animation frame
                if (AnimPhase >= 9)  // Has the animation finished?
                {
                    AnimPhase = 9;
                    AnimEnde = 0;
                    AnimCount = 0.0f;
                    Handlung = GEGNER::LAUFEN;
                }
            }
        } break;

        case GEGNER::LAUFEN:  // standing around and balling or spinning
        {
            // Fire now?
            AnimCount += Timer.sync(1.0f);

            if (AnimCount >= 12.0f) {
                AnimCount = 0.0f;

                SoundManager.PlayWave(100, 128, 18000 + SDL_rand(4000), SOUND::LASERSHOT);

                if (BlickRichtung == DirectionEnum::LINKS) {
                    PartikelSystem.PushPartikel(xPos - 50.0f, yPos, STELZFLARE);
                    Projectiles.PushProjectile(xPos - 30.0f, yPos + 25.0f, STELZLASER);
                } else {
                    PartikelSystem.PushPartikel(xPos + 40.0f, yPos, STELZFLARE);
                    Projectiles.PushProjectile(xPos + 50.0f, yPos + 25.0f, STELZLASER2);
                }
            }

            // Turning around?
            if ((BlickRichtung == DirectionEnum::LINKS && xPos + 50 < pAim->xpos + 35) ||
                (BlickRichtung == DirectionEnum::RECHTS && xPos + 50 > pAim->xpos + 35)) {
                Handlung = GEGNER::DREHEN;
                AnimCount = 0.0f;
            }
        } break;

        case GEGNER::DREHEN:  // Turning around
        {
            AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
            if (AnimCount > AnimSpeed)  // Reached the limit?
            {
                AnimCount = 0.0f;     // Reset the counter
                AnimPhase++;          // Advance to the next animation frame
                if (AnimPhase >= 15)  // Has the animation finished?
                {
                    AnimPhase = 13;
                    AnimCount = 0.0f;
                    Handlung = GEGNER::DREHEN2;
                    BlickRichtung = Direction::invert(BlickRichtung);
                }
            }
        } break;

        case GEGNER::DREHEN2:  // From the centre, turn around
        {
            AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
            if (AnimCount > AnimSpeed)  // Reached the limit?
            {
                AnimCount = 0.0f;    // Reset the counter
                AnimPhase--;         // Advance to the next animation frame
                if (AnimPhase <= 9)  // Has the animation finished?
                {
                    AnimPhase = 9;
                    AnimCount = 0.0f;
                    Handlung = GEGNER::LAUFEN;
                }
            }
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the stilt walker
    TestDamagePlayers(Timer.sync(5.0f));
}

// --------------------------------------------------------------------------------------
// StelzSack Explodes
// --------------------------------------------------------------------------------------

void GegnerStelzSack::GegnerExplode() {
    PartikelSystem.PushPartikel(xPos, yPos, STELZHEAD);

    PartikelSystem.PushPartikel(xPos - 20.0f, yPos - 10.0f, STELZE);
    PartikelSystem.PushPartikel(xPos + 20.0f, yPos - 20.0f, STELZE);

    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION4);

    Player[0].Score += 500;  // Award points
}
