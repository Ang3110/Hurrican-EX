// --------------------------------------------------------------------------------------
// The Tutorial Text
//
// If the player is close enough to the trigger, the tutorial text with the ID "Value1" is faded in and if
// the player is far enough away again, this is hidden again.
// --------------------------------------------------------------------------------------

#include "stdafx.hpp"

#include "Trigger_TutorialText.hpp"
#include "enemies/Gegner_PowerBlock.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerTutorialText::GegnerTutorialText(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = 0;
    ChangeLight = Light;
    Destroyable = false;
    Active = true;
    DontMove = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerTutorialText::DoKI() {
    bool near = false, usedShockwave = false, upgraded = false;
    int lines = 0, grenades = 0;
    const auto &rect = GegnerRect[GegnerArt];
    for (int p = 0; p < NUMPLAYERS; ++p) {
        auto &player = Player[p];
        if (!CoopPlayerReady(player) || player.StageClearRunning)
            continue;
        lines += player.PowerLines;
        grenades += player.Grenades;
        upgraded |= player.CurrentWeaponLevel[0] >= 2 && player.BlinkCounter <= 3.0f;
        const float dx = player.xpos + 35.0f - (xPos + rect.right * 0.5f);
        const float dy = player.ypos + 40.0f - (yPos + rect.bottom * 0.5f);
        const float distance = dx * dx + dy * dy;
        if (distance >= 120.0f * 120.0f)
            continue;
        near = true;
        if (Value1 == 28) {
            if (!receivedShockwave[p]) {
                player.SmartBombs = std::max(1, player.SmartBombs);
                receivedShockwave[p] = true;
            } else if (player.SmartBombs == 0) {
                usedShockwave = true;
            }
        }
        if (Value1 != 9)
            OfferTutorialLesson(p, Value1, distance);
    }
    if (!near)
        return;
    // Diamonds are shared by the game. Equipment is stored on its actual collector.
    if (Value1 == 7 && Player[0].CollectedDiamonds < 5)
        Value2 = Player[0].CollectedDiamonds = 5;
    bool stillAlive = false;
    switch (Value1) {
        // The first 5 diamonds collected?
        //
        case 2:
            if (Player[0].CollectedDiamonds >= 5) {
                Value1 = 3;
            }
            break;

        // The next three diamonds?
        //
        case 7:
            if (Player[0].CollectedDiamonds >= 8) {
                Value1 = 8;
            }
            break;

        // The first three eyes flattened?
        //
        case 9: {
            for (auto& pEnemy: Gegner.enemies) {
                // At least one eye alive.
                //
                if (pEnemy->GegnerArt == AUGE && pEnemy->Value2 == 99)
                    stillAlive = true;
            }

            if (stillAlive == false) {
                Value1 = 10;
            }
        } break;

        // Spreadshot Boosted for the First Time
        //
        case 10: {
            if (upgraded) {
                Value1 = 11;
            }
        } break;

        // Show arrow on spreadshot level
        case 11: {
            HUD.ShowArrow(256, 60);
        } break;

        // Show arrow to flash level
        case 15: {
            HUD.ShowArrow(351, 60);
        } break;

        // The first Powerblock shot?
        case 16: {
            for (auto& pEnemy: Gegner.enemies) {
                if (pEnemy->GegnerArt == POWERBLOCK) {
                    // Searching for PowerBlock
                    //
                    GegnerPowerBlock *pPower = reinterpret_cast<GegnerPowerBlock *>(pEnemy.get());

                    if (pPower->ExtraType == 7 && pPower->AnimPhase == 1) {
                        Value1 = 17;
                        break;
                    }
                }
            }
        } break;

        // All PowerLines collected?
        case 17: {
            if (lines >= 5)
                Value1 = 18;
        } break;

        // Arrow on PowerLines
        case 18: {
            HUD.ShowArrow(391, 60);
        } break;

        // Collected all the grenades?
        case 20: {
            if (grenades >= 2) {
                for (int p = 0; p < NUMPLAYERS; ++p)
                    Player[p].PowerLines = 0;
                Value1 = 21;
            }
        } break;

        // Arrow on wheel energy
        case 24: {
            HUD.ShowArrow(548, 70);
        } break;

        // Shockwaver message
        case 28: {
            if (usedShockwave)
                Value1 = 29;
        } break;

        // Arrow on Shockwave
        case 29: {
            HUD.ShowArrow(434, 42);
        } break;

        default:
            break;
    }
}

// --------------------------------------------------------------------------------------
// Trigger Explodes
// --------------------------------------------------------------------------------------

void GegnerTutorialText::GegnerExplode() {}
