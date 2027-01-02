// --------------------------------------------------------------------------------------
// The steel press
//
// Moves down with Value1 as y-speed and then waits as long as it indicates Value2
// --------------------------------------------------------------------------------------

#include "Trigger_Presse.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerPresse::GegnerPresse(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    ySpeed = static_cast<float>(Wert2);
    AnimPhase = 0;
    ChangeLight = Light;
    Destroyable = false;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerPresse::DoKI() {
    // Behavioural right after action
    switch (Handlung) {
        // Contraction during spawning
        case GEGNER::LAUFEN: {
            // On the ground? Then pound up and go back up again.
            if (ySpeed > 0.0f &&
                (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND || blocku & BLOCKWERT_WAND)) {
                ySpeed = -static_cast<float>(Value2) / 2;

                // Dust production
                for (int i = 0; i < 8; i++)
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(i * 10), yPos + 244.0f, SMOKE);

                if (PlayerAbstand() < 600)
                    SoundManager.PlayWave(100, 128, 11025, SOUND::PRESSE);
            }

            // Arriving at the ceiling? Then wait
            if (blocko & BLOCKWERT_WAND) {
                Handlung = GEGNER::STEHEN;
                AnimCount = static_cast<float>(Value2);
                ySpeed = 0.0f;
            }

        } break;

        // Wait
        case GEGNER::STEHEN: {
            // Drive back down again
            AnimCount -= Timer.sync(1.0f);

            if (AnimCount <= 0.0f) {
                AnimCount = 0.0f;
                Handlung = GEGNER::LAUFEN;
                ySpeed = static_cast<float>(Value2);

                if (PlayerAbstand() < 600)
                    SoundManager.PlayWave(100, 128, 11025, SOUND::PRESSE);

                PartikelSystem.PushPartikel(xPos + 14.0f, yPos + 230.0f, SMOKE);
                PartikelSystem.PushPartikel(xPos + 54.0f, yPos + 230.0f, SMOKE);
            }
        } break;
    }  // switch

    Wegschieben(GegnerRect[GegnerArt], 10.0f);
}

// --------------------------------------------------------------------------------------
// Press explodes (goes garnich *g*)
// --------------------------------------------------------------------------------------

void GegnerPresse::GegnerExplode() {}
