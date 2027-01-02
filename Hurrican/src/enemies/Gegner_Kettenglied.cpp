// --------------------------------------------------------------------------------------
// The chain link
//
// hangs, for example, on the rollermop
// --------------------------------------------------------------------------------------

#include "Gegner_Kettenglied.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerKettenglied::GegnerKettenglied(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Energy = 1000;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    OwnDraw = true;
    AnimCount = 255.0f;
    AnimSpeed = -1.0f;
}

void GegnerKettenglied::DoDraw() {
    // Render
    //
    // Encounter hit? Then light up again in white
    int Wert = 255 - static_cast<int>(DamageTaken);

    D3DCOLOR Color;

    if (AnimSpeed < 0.0f) {
        if (DirectGraphics.GetBlendMode() == BlendModeEnum::ADDITIV)
            Color = D3DCOLOR_RGBA(255, 255, 255, Wert);
        else
            Color = 0xFFFFFFFF;
    } else {
        Wert = static_cast<int>(AnimSpeed);
        Color = D3DCOLOR_RGBA(255, 255, 255, Wert);
    }

    pGegnerGrafix[GegnerArt]->RenderSpriteRotated(xPos - TileEngine.XOffset,
                                                  yPos - TileEngine.YOffset, AnimCount, AnimPhase,
                                                  Color);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerKettenglied::DoKI() {
    // Update the current action
    //
    switch (Handlung) {
        // Stone waits until the player runs over it
        case GEGNER::STEHEN: {
            // Damaged? then do this damage to the parent
            if (Energy < 1000.0f) {
                if (pParent->AnimCount <= 0.0f) {
                    pParent->AnimCount = 0.1f;
                    pParent->Energy -= (1000.0f - Energy);
                }

                Energy = 1000.0f;
            }
        } break;

        // Chain link flies
        case GEGNER::SPECIAL: {
            AnimCount = static_cast<float>(GetRandom(360));

            Destroyable = false;
            xSpeed = static_cast<float>(GetRandom(40) - 20);
            ySpeed = -static_cast<float>(GetRandom(40) - 20);
            yAcc = 5.0f;

            Handlung = GEGNER::SPECIAL2;

            AnimSpeed = 255.0f;
        } break;

        case GEGNER::SPECIAL2: {
            uint32_t bu = TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, GegnerRect[GegnerArt]);

            if (bu & BLOCKWERT_WAND && ySpeed > 0.0f) {
                ySpeed *= -0.3f;

                if (ySpeed > -0.1f)
                    ySpeed = 0.0f;
            }

            AnimSpeed -= Timer.sync(5.0f);

            if (AnimSpeed < 0.0f)
                Energy = 0.0f;

            if (ySpeed != 0.0f)
                AnimCount += Timer.sync(50.0f);

            if (AnimCount > 360.0f)
                AnimCount = 0.0f;

        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// Explode
// --------------------------------------------------------------------------------------

void GegnerKettenglied::GegnerExplode() {}
