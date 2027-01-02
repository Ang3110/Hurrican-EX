// --------------------------------------------------------------------------------------
// Secret Area
//
// If it is touched by the player, the "Secret per Level" counter will be incremented for the "Level Final
// Accounting/Summary Screen" required
// --------------------------------------------------------------------------------------

#include "Trigger_Secret.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSecret::GegnerSecret(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    TestBlock = false;
    DontMove = true;
}

// --------------------------------------------------------------------------------------
// "Secret KI"
// --------------------------------------------------------------------------------------

void GegnerSecret::DoKI() {
    // Secret not in the picture?
    //
    if (!TileEngine.IsInPlayerViews(xPos, yPos, xPos + 10.0f, yPos + 10.0f, false)) {
        return;
    }

    switch (Handlung) {
        case GEGNER::STEHEN: {
            // Player touches the secret? then increase counter and disable
            //
            GegnerRect[GegnerArt].left = -(Value1 / 2) + 20;
            GegnerRect[GegnerArt].right = (Value1 / 2) + 20;
            GegnerRect[GegnerArt].top = -(Value2 / 2) + 20;
            GegnerRect[GegnerArt].bottom = (Value2 / 2) + 20;

            for (int p = 0; p < NUMPLAYERS; p++)
                if (SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], Player[p].xpos, Player[p].ypos,
                                    Player[p].CollideRect) == true) {
                    Player[p].SecretThisLevel++;
                    Player[0].SecretFullGame++;
                    Handlung = GEGNER::FALLEN;

                    SoundManager.PlayWave(100, 128, 11025, SOUND::SECRET);

                    for (int i = 0; i < 200; i++)
                        PartikelSystem.PushPartikel(xPos + 20.0f, yPos + 20.0f, KRINGELSECRET);

                    WinkelUebergabe = -1.0f;
                    PartikelSystem.PushPartikel(xPos + 20.0f, yPos + 12.0f, TEXTSECRET);
                    PartikelSystem.PushPartikel(xPos - 100.0f, yPos - 100.0f, GRENADEFLARE);
                    PartikelSystem.PushPartikel(xPos + 5.0f, yPos + 5.0f, EXPLOSION_KRINGEL);
                    break;
                }
        } break;
    }
}

// --------------------------------------------------------------------------------------
// Secret Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerSecret::GegnerExplode() {}
