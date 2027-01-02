// --------------------------------------------------------------------------------------
// The second pillar
//
// Stands around in level and drops when you shoot, and the level turns back again.
// --------------------------------------------------------------------------------------

#include "Trigger_Column2.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerColumn2::GegnerColumn2(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 120;
    Value1 = Wert1;  // yPos of the platform
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    TestBlock = false;
    OwnDraw = true;
    FallSpeed = 0.0f;
    FallValue = 0.0f;
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerColumn2::DoDraw() {

    // Rotation angle
    int Winkel = static_cast<int>(AnimCount);

    // Wrap the angle to the 0–360 degree range
    //
    clampAngle(Winkel);

    glm::mat4x4 matRot = glm::rotate(glm::mat4x4(1.0f), DegreetoRad[Winkel], glm::vec3(0.0f, 0.0f, 1.0f));

    glm::mat4x4 matTrans, matTrans2;  // Rotation and translation matrices

    D3DXMatrixTranslation(&matTrans,
                          -(xPos - TileEngine.XOffset + 40.0f),
                          -(yPos - TileEngine.YOffset + 100.0f), 0.0f);  // Translate to the origin
    D3DXMatrixTranslation(&matTrans2,
                          xPos - TileEngine.XOffset + 40.0f,
                          yPos - TileEngine.YOffset + 100.0f,
                          0.0f);  // Undo the transform

    glm::mat4x4 matWorldLocal = glm::mat4x4(1.0f);
    matWorldLocal = matTrans * matWorldLocal;   // Translate
    matWorldLocal = matRot * matWorldLocal;     // Rotate
    matWorldLocal = matTrans2 * matWorldLocal;  // Translate back to the original position

    // Setting a Rotated Matrix
    g_matModelView = matWorldLocal * g_matView;
#if defined(USE_GL1)
    load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif

    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, 0, 0xFFFFFFFF);

    // Restore the projection matrix
    matWorldLocal = glm::mat4x4(1.0f);
    g_matModelView = matWorldLocal * g_matView;
#if defined(USE_GL1)
    load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif
}

// --------------------------------------------------------------------------------------
// "Column KI"
// --------------------------------------------------------------------------------------

void GegnerColumn2::DoKI() {
    // Is the pillar being overturned?
    //
    if (Energy < 100.0f && Handlung != GEGNER::EXPLODIEREN) {
        Handlung = GEGNER::EXPLODIEREN;

        for (int i = 0; i < 20; i++)
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(40)),
                                        yPos - 20.0f + static_cast<float>(GetRandom(15)), SMOKE);

        for (int i = 0; i < 10; i++)
            PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(40)),
                                        yPos - 5.0f + static_cast<float>(GetRandom(10)), ROCKSPLITTERSMALL);

        FallSpeed = 2.0f;

        SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::STONEFALL);
        SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::COLUMN);
        PartikelSystem.SetThunderColor(255, 255, 255, 255);
    }

    switch (Handlung) {
        case GEGNER::STEHEN: {
        } break;

        // Pillar just falls over?
        //
        case GEGNER::EXPLODIEREN: {
            FallSpeed += Timer.sync(0.5f);
            AnimCount += Timer.sync(FallSpeed);

            FallValue += Timer.sync(0.5f);
            if (FallValue < 6.0f)
                ScreenWinkel += Timer.sync(0.5f);

            Energy = 100.0f;

            // Completely dropped?
            //
            if (AnimCount >= 90 || AnimCount <= -90.0f)
                Energy = 0.0f;
        } break;
    }

    // Test whether the player has touched the pillar
    //
    if (Handlung == GEGNER::STEHEN)
        Wegschieben(GegnerRect[GegnerArt], 0.0f);
}

// --------------------------------------------------------------------------------------
// Column 2 is flying apart
// --------------------------------------------------------------------------------------

void GegnerColumn2::GegnerExplode() {
    for (int i = 0; i < 30; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(100)),
                                    yPos + 80.0f + static_cast<float>(GetRandom(40)), SMOKE);

    for (int i = 0; i < 40; i++) {
        PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(90)),
                                    yPos + 60.0f + static_cast<float>(GetRandom(40)), ROCKSPLITTERSMALL);
        PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(90)),
                                    yPos + 60.0f + static_cast<float>(GetRandom(40)), ROCKSPLITTER);
    }

    SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::STONEEXPLODE);

    ShakeAtCenter(2.0f);
}
