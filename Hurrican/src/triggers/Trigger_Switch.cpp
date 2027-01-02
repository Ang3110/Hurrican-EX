// --------------------------------------------------------------------------------------
// Switches
//
// Can be activated with pressure on the button "cuck up"
// Activates the object that has set the same value for Value2 as the
// Several activations at the same time are also possible if several objects have the same value2.
// --------------------------------------------------------------------------------------

#include "Trigger_Switch.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSwitch::GegnerSwitch(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    TestBlock = false;
}

// --------------------------------------------------------------------------------------
// "Switch AI"
// --------------------------------------------------------------------------------------

void GegnerSwitch::DoKI() {
    // Test whether the player has touched the switch and activated it by pressing the "cucking up" button
    //
    for (int p = 0; p < NUMPLAYERS; p++)
        if (SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], Player[p].xpos, Player[p].ypos, Player[p].CollideRect) ==
                true &&
            Handlung == GEGNER::STEHEN && Player[p].Aktion[AKTION_OBEN] == true) {
            // Switch overturn
            AnimPhase = 1;
            Handlung = GEGNER::LAUFEN;

            SoundManager.PlayWave(100, 128, 11025, SOUND::SWITCH);

            // Check if an object is activated
            for (auto& pEnemy: Gegner.enemies)
            {
                // Value2 matches that of the switch? Then this object should be activated by the switch
                if (pEnemy.get() != this && pEnemy->Value2 == Value2) {
                    pEnemy->Handlung = GEGNER::OEFFNEN;
                }
            }
        }
}

// --------------------------------------------------------------------------------------
// Switch Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerSwitch::GegnerExplode() {}
