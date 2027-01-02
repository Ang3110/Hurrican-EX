// --------------------------------------------------------------------------------------
// Electric lift
// Hitting the button with a lightning bolt raises the platform. The button is a separate trigger.
// --------------------------------------------------------------------------------------

#include "Trigger_ShootPlattform.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerShootPlattform::GegnerShootPlattform(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::RECHTS;
    Energy = 100;
    Value1 = Wert2;  // yPos of the platform
    Value2 = 0;
    ChangeLight = Light;
    Destroyable = false;
    OwnDraw = true;
    TestBlock = false;
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerShootPlattform::DoDraw() {
    // Render button
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, AnimPhase, 0xFFFFFFFF);

    if (Value2 == 1) {
        // Lighflare render when shot
        DirectGraphics.SetAdditiveMode();
        Projectiles.LavaFlare.RenderSprite(xPos - 9.0f - TileEngine.XOffset,
                                           yPos - 5.0f - TileEngine.YOffset,
                                           0, 0xAAFFFFFF);

        Projectiles.LavaFlare.RenderSprite(xPos - 9.0f - TileEngine.XOffset,
                                           yPos - 5.0f - TileEngine.YOffset,
                                           0, 0x88AAAA00);
        Projectiles.LavaFlare.RenderSprite(xPos - 9.0f - TileEngine.XOffset,
                                           yPos - 5.0f - TileEngine.YOffset,
                                           0, 0x88AA0000);
        DirectGraphics.SetColorKeyMode();

        Value2 = 0;
    }
}

// --------------------------------------------------------------------------------------
// "Shootplatform AI"
// --------------------------------------------------------------------------------------

void GegnerShootPlattform::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;

    // Test whether the player is on the platform
    //
    PlattformTest(GegnerRect[GegnerArt]);

    // MaxSpeed
    //
    ySpeed = std::clamp(ySpeed, -30.0f, 30.0f);

    // Back to the starting point?
    //
    if (ySpeed > 0.0f && static_cast<int>(yPos) > Value1) {
        yPos = static_cast<float>(Value1);
        ySpeed = 0.0f;
        yAcc = 0.0f;
    }

    // Bounce on the ceiling
    for (int p = 0; p < NUMPLAYERS; p++)
        if (Player[p].AufPlattform == this) {
            uint32_t bo = TileEngine.BlockOben(Player[p].xpos, Player[p].ypos, Player[p].xposold, Player[p].yposold,
                                               Player[p].CollideRect);

            if (ySpeed < 0.0f && bo & BLOCKWERT_WAND)
                ySpeed *= -1.0f;
        }
}

// --------------------------------------------------------------------------------------
// Shoot Platform Explodes (Doesn't)
// --------------------------------------------------------------------------------------

void GegnerShootPlattform::GegnerExplode() {}
