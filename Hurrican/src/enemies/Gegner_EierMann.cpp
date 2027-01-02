// --------------------------------------------------------------------------------------
// The Spider Egg Man
//
// Lay eggs that roll towards Hurrican and then explode
// --------------------------------------------------------------------------------------

#include "Gegner_EierMann.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerEierMann::GegnerEierMann(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 50;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimStart = 0;
    AnimEnde = 10;

    switch (Skill) {
        case SKILL_EASY:     AnimSpeed = 1.9f; break;
        case SKILL_MEDIUM:   AnimSpeed = 1.6f; break;
        case SKILL_HARD:     AnimSpeed = 1.3f; break;
        case SKILL_HURRICAN: AnimSpeed = 1.0f; break;
    }

    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerEierMann::DoKI() {
    // Animate
    if (AnimEnde > 0)  // Is animation enabled?
    {
        AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;              // Reset the counter
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
            {
                AnimPhase = AnimStart;  // Restart the animation

                if (PlayerAbstand() <= 700)
                    Projectiles.PushProjectile(xPos + 16.0f, yPos + 40.0f, EIERBOMBE, pAim);
            }
        }
    }  // Animate
#if 0
    // Update the current action
    //
    switch (Handlung) {
        case GEGNER::LAUFEN: {
        } break;

        default:
            break;

    }  // switch
#endif
}

// --------------------------------------------------------------------------------------
// Egg Man Explodes
// --------------------------------------------------------------------------------------

void GegnerEierMann::GegnerExplode() {
    PartikelSystem.PushPartikel(xPos, yPos, EXPLOSION_GIANT);

    for (int i = 0; i < 10; i++) {
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(100)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(80)), EXPLOSION_MEDIUM2);
        PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(40)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(40)), SPIDERSPLITTER);
    }

    for (int i = 0; i < 4; i++)
        PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(80)),
                                    yPos + static_cast<float>(GetRandom(80)), SPLITTER);

    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION4);

    Player[0].Score += 1500;  // Award points
}
