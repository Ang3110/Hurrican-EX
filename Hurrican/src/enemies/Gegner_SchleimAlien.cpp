// --------------------------------------------------------------------------------------
// The alien slimeboller
//
// Hangs only around the area as cannon feed
// Possibly has a pointer on his spawner so that the
// Spawner knows how many children he has spawned
// --------------------------------------------------------------------------------------

#include "Gegner_SchleimAlien.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSchleimAlien::GegnerSchleimAlien(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Energy = 30;
    HitSound = 1;

    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    AnimSpeed = (static_cast<float>(GetRandom(4) + 2)) / 5.0f;
    AnimEnde = 15;
    OwnDraw = true;

    // Only hangs around in level? then already maximum size
    if (Wert1 == 0)
        Size = 60.0f;

    // Otherwise grow slowly
    else
        Size = static_cast<float>(Wert1);
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerSchleimAlien::DoDraw() {
    // render differently depending on size
    //
    pGegnerGrafix[GegnerArt]->RenderSpriteScaled(xPos - TileEngine.XOffset + 30.0f - Size / 2.0f,
                                                 yPos - TileEngine.YOffset + 30.0f - Size / 2.0f,
                                                 static_cast<int>(Size), static_cast<int>(Size), AnimPhase, 0xAAFFFFFF);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSchleimAlien::DoKI() {
    SimpleAnimation();

    // Allowing to grow
    if (Size < 60.0f) {
        DamageTaken = 0.0f;
        Energy = 2.0f;
        Destroyable = false;
        Size += Timer.sync(2.5f);
    } else {
        Destroyable = true;
        Size = 60.0f;

        PlattformTest(GegnerRect[GegnerArt]);

        for (int i = 0; i < NUMPLAYERS; i++)
            if (Player[i].AufPlattform == this) {
                int off;

                if (AnimPhase < 8)
                    off = -AnimPhase;
                else
                    off = AnimPhase - 15;

                Player[i].ypos = yPos - Player[i].CollideRect.bottom + GegnerRect[GegnerArt].top - off;
            } else
                Wegschieben(GegnerRect[GegnerArt], 0.0f);
    }

    // Attracting Energy
    TestDamagePlayers(Timer.sync(4.0f));
}

// --------------------------------------------------------------------------------------
// Alien MucusBoller Explodes
// --------------------------------------------------------------------------------------

void GegnerSchleimAlien::GegnerExplode() {
    for (int i = 0; i < NUMPLAYERS; i++)
        if (Player[i].AufPlattform == this)
            Player[i].AufPlattform = nullptr;

    PartikelSystem.PushPartikel(xPos, yPos, EXPLOSION_ALIEN);

    for (int i = 0; i < 16; i++)
        PartikelSystem.PushPartikel(xPos + 15.0f + static_cast<float>(GetRandom(20)),
                                    yPos + 15.0f + static_cast<float>(GetRandom(20)), SCHLEIM2);

    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::SCHLEIM);  // Play the sound

    Player[0].Score += 120;
}
