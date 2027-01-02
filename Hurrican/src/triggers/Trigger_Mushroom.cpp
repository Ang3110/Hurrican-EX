// --------------------------------------------------------------------------------------
// The Mushroom Couple
//
// Can be used by the Hurrican as a trampoline
// --------------------------------------------------------------------------------------

#include "Trigger_Mushroom.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerMushroom::GegnerMushroom(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 100;
    Value1 = Wert1;  // yPos of the platform
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    TestBlock = false;
    OwnDraw = true;
    ySize = 61.0f;
    count = 0.0f;
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerMushroom::DoDraw() {
    // Mushroom rendering
    //
    pGegnerGrafix[GegnerArt]->RenderSpriteScaled(xPos - TileEngine.XOffset,
                                                 yPos - TileEngine.YOffset + (61.0f - ySize) * 2.0f,
                                                 135, static_cast<int>(ySize), 0, 0xFFFFFFFF);
}

// --------------------------------------------------------------------------------------
// The player jumps off
// --------------------------------------------------------------------------------------

void GegnerMushroom::PlayerJumps(PlayerClass *pPlayer) {
    if (count > 0.0f) {
        pPlayer->AufPlattform = nullptr;
        pPlayer->yspeed = -(PLAYER_MAXJUMPSPEED * (0.5f + count));

        if (pPlayer->yspeed > -PLAYER_MAXJUMPSPEED)
            pPlayer->yspeed = -PLAYER_MAXJUMPSPEED;

        pPlayer->yadd = PLAYER_JUMPADDSPEED;
        pPlayer->Handlung = PlayerActionEnum::SPRINGEN;

        SoundManager.PlayWave(100, 128, 11000, SOUND::MUSHROOMJUMP);
    }
}

// --------------------------------------------------------------------------------------
// Mushroom AI
// --------------------------------------------------------------------------------------

void GegnerMushroom::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;

    switch (Handlung) {
        case GEGNER::STEHEN: {
            // Enlarge the fungus again
            ySize += Timer.sync(10.0f);
            if (ySize > 61.0f)
                ySize = 61.0f;

            for (int p = 0; p < NUMPLAYERS; p++)
                if (Player[p].AufPlattform == this) {
                    Handlung = GEGNER::SPRINGEN;
                    count = 2.0f;
                }
        } break;

        case GEGNER::SPRINGEN: {
            // Reduce fungus
            ySize -= Timer.sync(20.0f);
            if (ySize < 55.0f)
                ySize = 55.0f;

            count -= Timer.sync(1.0f);

            // No one on it anymore? Then back to normal
            bool beideweg = true;
            for (int p = 0; p < NUMPLAYERS; p++)
                if (Player[p].AufPlattform == this)
                    beideweg = false;

            if (beideweg)
                Handlung = GEGNER::STEHEN;
        } break;
    }

    PlattformTest(GegnerRect[GegnerArt]);
}

// --------------------------------------------------------------------------------------
// Mushroom Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerMushroom::GegnerExplode() {}
