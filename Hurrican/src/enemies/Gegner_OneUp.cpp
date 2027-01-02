// --------------------------------------------------------------------------------------
// Extra life
//
// Brings an extra life when collecting, what else
// --------------------------------------------------------------------------------------

#include "Gegner_OneUp.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerOneUp::GegnerOneUp(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::FALLEN;  // In the beginning, the extra life falls
    Energy = 1.0f;
    Value1 = Wert1;
    Value2 = Wert2;

    if (Value2 != 99)
        yAcc = 2.0f;

    AnimSpeed = 0.75f;
    ChangeLight = Light;
    Destroyable = false;
    AnimEnde = 20;
    AnimSpeed = 0.5f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerOneUp::DoKI() {
    SimpleAnimation();

    // Move on the assembly line
    if (blocku & BLOCKWERT_FLIESSBANDL)
        xSpeed = -11.0f;

    if (blocku & BLOCKWERT_FLIESSBANDR)
        xSpeed = 11.0f;

    BlickRichtung = DirectionEnum::LINKS;

    switch (Handlung) {
        case GEGNER::FALLEN:  // Life falls down
        {
            if (ySpeed > 50.0f)  // Do not exceed the fall limit
                ySpeed = 50.0f;
            // Taking off on the ground?
            if (TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]) & BLOCKWERT_WAND ||
                TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]) &
                    BLOCKWERT_PLATTFORM) {
                yPos -= 1.0f;
                ySpeed = -ySpeed * 0.2f;
                if (ySpeed > -0.5f)  // Are you going to jump back or stay?
                {
                    xSpeed = 0.0f;
                    ySpeed = 0.0f;
                    yAcc = 0.0f;
                    Handlung = GEGNER::SPECIAL;
                }
            }
        } break;

        case GEGNER::STEHEN: {
            // Falling off again
            //
            if (!(TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]) & BLOCKWERT_WAND) &&
                !(TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]) &
                  BLOCKWERT_PLATTFORM)) {
                Handlung = GEGNER::FALLEN;
                yAcc = 2.0f;
            }
        } break;

    }  // switch

    // Test whether the player has collected the extra life
    for (int i = 0; i < NUMPLAYERS; i++)
        if (SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], Player[i].xpos, Player[i].ypos, Player[i].CollideRect) ==
            true) {
            Player[0].Score += 1000;  // Points awarded
            Player[i].Lives++;        // Increase the number of lives
            Player[0].LivesFullGame++;
            Player[i].LivesThisLevel++;
            Energy = 0.0f;  // and make life disappear

            PartikelSystem.PushPartikel(xPos - 40.0f, yPos - 40.0f, EXPLOSIONFLARE);
            PartikelSystem.PushPartikel(xPos - 40.0f, yPos - 40.0f, EXPLOSIONFLARE);

            for (int j = 0; j < 200; j++)
                PartikelSystem.PushPartikel(xPos + 20.0f, yPos + 20.0f, KRINGELSECRET);
            break;
        }
}

// --------------------------------------------------------------------------------------
// Extra life disappears
// --------------------------------------------------------------------------------------

void GegnerOneUp::GegnerExplode() {
    SoundManager.PlayWave(100, 128, 11025, SOUND::COLLECT);          // Play the sound
    SoundManager.PlayWave(100, 128, 11025, SOUND::VOICE_EXTRALIFE);  // Play the sound
}
