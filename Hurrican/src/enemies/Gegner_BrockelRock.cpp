// --------------------------------------------------------------------------------------
// The crumbling rock
//
// begins to crumble as soon as the player runs over it and then falls down
// --------------------------------------------------------------------------------------

#include "Gegner_BrockelRock.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerBrockelRock::GegnerBrockelRock(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Energy = 10;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    OwnDraw = true;
    AnimCount = 255.0f;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerBrockelRock::DoDraw() {
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, 0,
                                           D3DCOLOR_RGBA(255, 255, 255, static_cast<int>(AnimCount)));

    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, 1,
                                           D3DCOLOR_RGBA(255, 255, 255, 255 - static_cast<int>(AnimCount)));
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerBrockelRock::DoKI() {
    PlattformTest(GegnerRect[GegnerArt]);

    // Update the current action
    //
    switch (Handlung) {
        // Stone waits until the player runs over it
        case GEGNER::STEHEN: {
            for (int i = 0; i < NUMPLAYERS; i++)
                if (Player[i].AufPlattform == this)
                    Handlung = GEGNER::SPRINGEN;
        } break;

        // Counter counts down until stone falls
        //
        case GEGNER::SPRINGEN: {
            AnimCount -= Timer.sync(50.0f);

            if (AnimCount < 0.0f)  // Slowly crumbling
            {
                AnimCount = 0.0f;

                // Particles are produced
                //
                for (int i = 0; i < 5; i++) {
                    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(60)),
                                                yPos + 20.0f, ROCKSPLITTERSMALL);
                    PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(i * 10),
                                                yPos, SMOKEBIG);
                }

                // Play the sound
                //
                SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::STONEFALL);
                Handlung = GEGNER::FALLEN;
                yAcc = 4.0f;
            }

        } break;

        // The rock falls
        //
        case GEGNER::FALLEN: {
            // Maximum speed limitation
            if (ySpeed > 50.0f)
                yAcc = 0.0f;

            // Stone has landed on the ground
            if (blocku & BLOCKWERT_WAND) {
                Energy = 0;
            }
        } break;

        default:
            break;
    }  // switch
}

// --------------------------------------------------------------------------------------
// Explode
// --------------------------------------------------------------------------------------

void GegnerBrockelRock::GegnerExplode() {
    for (int i = 0; i < NUMPLAYERS; i++)
        if (Player[i].AufPlattform == this)
            Player[i].AufPlattform = nullptr;

    // Slivers produce smoke
    for (int i = 0; i < 10; i++) {
        PartikelSystem.PushPartikel(xPos - 12.0f + static_cast<float>(GetRandom(80)),
                                    yPos + 20.0f + static_cast<float>(GetRandom(20)), SMOKE);
        PartikelSystem.PushPartikel(xPos - 12.0f + static_cast<float>(GetRandom(80)),
                                    yPos + static_cast<float>(GetRandom(40)), ROCKSPLITTER);
        PartikelSystem.PushPartikel(xPos - 12.0f + static_cast<float>(GetRandom(80)),
                                    yPos + static_cast<float>(GetRandom(40)), ROCKSPLITTERSMALL);
    }

    SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::STONEEXPLODE);  // Play the sound
}
