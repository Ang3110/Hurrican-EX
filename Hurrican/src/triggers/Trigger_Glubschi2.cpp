// --------------------------------------------------------------------------------------
// The Glubschauge 2
//
// Just hang out and look up the Hurrican (value1 == 0) or slowly look around (value1 == 1)
// --------------------------------------------------------------------------------------

#include "Trigger_Glubschi2.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerGlubschi2::GegnerGlubschi2(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 100;
    Value1 = Wert1;  // yPos of the platform
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    rot = 0.0;
    rotspeed = static_cast<float>(GetRandom(10) + 1) / 5.0f;
    TestBlock = false;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerGlubschi2::DoDraw() {
    BlickRichtung = DirectionEnum::LINKS;

    // Set the right animation phase depending on the horizontal player distance
    //
    int anim = 0;

    float a = xPos - pAim->xpos;

    if (a < 200.0f) {
        anim = static_cast<int>((200.0f - a) / 18.0f);

        if (anim > 20)
            anim = 20;

        AnimPhase = anim;
    }

    // Glubschi rendering
    //
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, AnimPhase, 0xFFFFFFFF);

    // Corona rendering
    //
    DirectGraphics.SetAdditiveMode();
    Projectiles.LavaFlare.RenderSpriteScaledRotated(
        xPos - TileEngine.XOffset - 36.0f + static_cast<float>(anim) * 1.5f,
        yPos - TileEngine.YOffset - 60.0f + static_cast<float>(GegnerRect[GegnerArt].bottom), 92, 92, rot, 0x60FFFFFF);
    DirectGraphics.SetColorKeyMode();
}

// --------------------------------------------------------------------------------------
// Glubschi behavior
// --------------------------------------------------------------------------------------

void GegnerGlubschi2::DoKI() {
    // Corona rotate
    rot += Timer.sync(rotspeed);
    clampAngle(rot);
}

// --------------------------------------------------------------------------------------
// Glubschi Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerGlubschi2::GegnerExplode() {}
