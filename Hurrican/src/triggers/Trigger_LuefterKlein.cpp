// --------------------------------------------------------------------------------------
// The Little Luefter
// --------------------------------------------------------------------------------------

#include "Trigger_LuefterKlein.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerLuefterKlein::GegnerLuefterKlein(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    ForceLight = true;
    OwnDraw = true;
    Energy = 100;
    AnimEnde = 11;
    BackGround = true;

    if (Value1 == 0)
        AnimSpeed = 0.5f;
    else
        AnimSpeed = Value1 / 10.0f;
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerLuefterKlein::DoDraw() {
    D3DCOLOR Color = TileEngine.LightValue(xPos, yPos, GegnerRect[GegnerArt], ForceLight);
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, AnimPhase, Color);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerLuefterKlein::DoKI() {
    SimpleAnimation();
}

// --------------------------------------------------------------------------------------
// LuefterKlein exploded

void GegnerLuefterKlein::GegnerExplode() {}
