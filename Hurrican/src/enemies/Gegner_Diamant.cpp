// --------------------------------------------------------------------------------------
// Diamonds
//
// Brings points when collecting and but an extra life to a certain number
// --------------------------------------------------------------------------------------

#include "Gegner_Diamant.hpp"
#include "Gegner_Punisher.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerDiamant::GegnerDiamant(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Energy = 1.0f;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = 0;
    AnimStart = 0;
    AnimEnde = 9;
    AnimSpeed = 0.75f;
    ChangeLight = Light;
    Destroyable = false;
    // Active		= true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerDiamant::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;

    // During animation phase 1 short pause so that it does not flash like a fire truck =
    if (AnimPhase == 0)
        AnimSpeed = 4.0f;
    else
        AnimSpeed = 1.0f;

    // Animate
    AnimCount += Timer.sync(1.0f);     // Advance the animation timer
    if (AnimCount > AnimSpeed)  // Reached the limit?
    {
        AnimCount = 0;              // Reset the counter
        AnimPhase++;                // Advance to the next animation frame
        if (AnimPhase >= AnimEnde)  // Has the animation finished?
            AnimPhase = 0;          // Restart the animation
    }

    switch (Handlung) {
        case GEGNER::FALLEN:  // Diamond falls down
        {
            if (ySpeed > 35.0f)  // Do not exceed the fall limit
                ySpeed = 35.0f;

            // Taking off on the ground?
            if (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM) {
                // blocku = TileEngine.BlockUnten (xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]);

                if (ySpeed > 0.0f) {
                    ySpeed = -ySpeed / 2.0f;

                    if (ySpeed > -0.5f)  // Are you going to jump back or stay?
                    {
                        ySpeed = 0.0f;
                        yAcc = 0.0f;
                        Handlung = GEGNER::STEHEN;
                        yPos += 1.0f;
                    }
                }
            }
        } break;

        case GEGNER::STEHEN: {
            // Value1 == 0? then drop down
            //
            if (Value1 == 0)
                if (!(TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]) & BLOCKWERT_WAND) &&
                    !(TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]) &
                      BLOCKWERT_PLATTFORM)) {
                    yAcc = 2.0f;
                    Handlung = GEGNER::FALLEN;
                }

        } break;

    }  // switch

    // Test whether the player has collected the diamond
    for (int i = 0; i < NUMPLAYERS; i++)
        if (SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], Player[i].xpos, Player[i].ypos, Player[i].CollideRect) ==
            true) {
            // Particles are produced
            if (!Player[0].PunisherActive && !Player[1].PunisherActive)
                PartikelSystem.PushPartikel(xPos, yPos, DIAMANTCOLLECTED);

            // Shooting Punishers
            else {
                Projectiles.PushProjectile(xPos, yPos, DIAMONDSHOT);
            }

            Player[0].Score += 100;         // Increase points
            Player[i].DiamondsThisLevel++;
            Player[0].DiamondsFullGame++;
            // A targeted grant pays out on its owner's next pickup, then rejoins
            // the team counter without spending the other player's diamonds.
            if (Player[i].FullDiamonds) {
                Player[i].FullDiamonds = false;
                Player[i].TimeRemaining = std::min(999.0f, Player[i].TimeRemaining + 100.0f);
            } else if (++Player[0].CollectedDiamonds >= DIAMONDS_FOR_EXTRALIFE) {
                Player[0].CollectedDiamonds = 0;
                for (int p = 0; p < NUMPLAYERS; ++p)
                    Player[p].TimeRemaining = std::min(999.0f, Player[p].TimeRemaining + 100.0f);
            }
            Energy = 0.0f;
            break;
        }
}

// --------------------------------------------------------------------------------------
// The diamond is disappearing
// --------------------------------------------------------------------------------------

void GegnerDiamant::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 11025, SOUND::COLLECT);  // Play the sound
}
