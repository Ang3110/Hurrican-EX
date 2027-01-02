// --------------------------------------------------------------------------------------
// The Spikelift
//
// Follow the Hurrican as soon as it is above
// He can stand on it, but loses an enormous amount of energy
// --------------------------------------------------------------------------------------

#include "Trigger_Spikelift.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSpikelift::GegnerSpikelift(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::INIT;
    BlickRichtung = DirectionEnum::RECHTS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    AnimCount = 0.0f;
    TestBlock = false;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Own Drawfuction
// --------------------------------------------------------------------------------------

void GegnerSpikelift::DoDraw() {
    // Subpart rendering
    //
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset + 40.0f, 1, 0xFFFFFFFF);

    // Upper (Spikes) rendering
    if (Value1 == 0)
        pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                               yPos - TileEngine.YOffset, 0, 0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// "Spikelift KI"
// --------------------------------------------------------------------------------------

void GegnerSpikelift::DoKI() {
#if 0  // PICKLE was turned off by comments, this is cleaner
    // Update the current action
    //
    switch (Handlung)
    {
    // init
    case GEGNER::INIT:
    {
        // Remember ypos
        oldypos = yPos;

        // Waiting for Hurrican?
        if (Value1 == 0)
            Handlung = GEGNER::STEHEN;

        // or can be pressed down
        else
        {
            yAcc = -1.0f;
            Handlung = GEGNER::LAUFEN;
        }
    }
    break;

    // Wait until the hurri is over it
    case GEGNER::STEHEN:
    {
        if (PlayerAbstandHoriz() < 200 &&
                PlayerAbstandVert()  > 100 &&
                PlayerAbstandVert()  < 300 &&
                pPlayer->ypos < yPos)
        {
            Handlung = GEGNER::LAUFEN;
            yAcc = -1.0f;
        }
    }
    break;

    case GEGNER::LAUFEN:
    {
        // Driving upwards
        if (ySpeed < - 7.0f)
            ySpeed = -7.0f;

        // Hurrican trapped, then stop
        if (pPlayer->AufPlattform == this &&
                TileEngine.BlockOben(pPlayer->xpos,	 pPlayer->ypos,
                                       pPlayer->xposold, pPlayer->yposold,
                                       pPlayer->CollideRect) & BLOCKWERT_WAND)
            ySpeed = 0.0f;

        // Hurrican jumped on, then pushed down
        if (pPlayer->AufPlattform != this)
        {
            PlattformTest(GegnerRect[GegnerArt]);

            // Now on it?
            if (pPlayer->AufPlattform == this)
                ySpeed = 7.0f;
        }

        // Do not go higher than the starting point?
        if (Value1 != 0 &&
                yPos < oldypos)
            yPos = oldypos;

    }
    break;
    }

    // Serving as a platform
    PlattformTest(GegnerRect[GegnerArt]);

    // Collision?
    GegnerRect[GegnerArt].top = 10;

    if (pPlayer->ypos < yPos)
        TestDamagePlayers(Timer.sync(20.0f));

    // Normal Collision Box
    GegnerRect[GegnerArt].top = 40;

    // Jumped from below.
    if (pPlayer->ypos      > yPos      &&
            pPlayer->yspeed    < 0.0f      &&
            pPlayer->ypos + 80 > yPos + 40 &&
            pPlayer->ypos + 10 < yPos + 80 &&
            pPlayer->xpos + 70 > xPos      &&
            pPlayer->xpos      < xPos + 460)
    {
        pPlayer->Handlung = SPRINGEN;
        pPlayer->yspeed  = 0.0f;
        pPlayer->JumpAdd = PLAYER_JUMPADDSPEED;
    }

    if (NUMPLAYERS == 2)
        if (pPlayer2->ypos      > yPos      &&
                pPlayer2->yspeed    < 0.0f      &&
                pPlayer2->ypos + 80 > yPos + 40 &&
                pPlayer2->ypos + 10 < yPos + 80 &&
                pPlayer2->xpos + 70 > xPos      &&
                pPlayer2->xpos      < xPos + 460)
            pPlayer2->yspeed = 0.0f;
    {
        pPlayer2->Handlung = SPRINGEN;
        pPlayer2->yspeed  = 0.0f;
        pPlayer2->JumpAdd = PLAYER_JUMPADDSPEED;
    }
#endif
}

// --------------------------------------------------------------------------------------
// Spikelift Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerSpikelift::GegnerExplode() {}
