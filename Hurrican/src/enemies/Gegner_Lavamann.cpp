// --------------------------------------------------------------------------------------
// The Lavaman
//
// Run towards the Hurrican and then explode, pulling a trail of fire behind you
// --------------------------------------------------------------------------------------

#include "Gegner_Lavamann.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerLavamann::GegnerLavamann(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::INIT;
    AnimStart = 0;
    AnimEnde = 20;
    AnimSpeed = 0.15f;
    xSpeed = 24.0f;
    ySpeed = 0.0f;
    Energy = 20;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = false;
    Destroyable = true;
    OwnDraw = true;
    FlameCount = 0.0f;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerLavamann::DoDraw() {
    bool mirror =  (BlickRichtung == DirectionEnum::LINKS);

    // Enemy rendering
    //
    DirectGraphics.SetAdditiveMode();
    pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                           yPos - TileEngine.YOffset, AnimPhase, 0xFFFFFFFF,
                                           mirror);
    DirectGraphics.SetColorKeyMode();
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerLavamann::DoKI() {
    SimpleAnimation();

    // Create flame walls
    //
    FlameCount -= Timer.sync(1.0f);
    if (FlameCount < 0.0f) {
        FlameCount = 0.5f;
        Projectiles.PushProjectile(xPos - 10.0f - xSpeed * 0.75f, yPos, FEUERFALLE_LAVAMANN);
    }

    // Run towards the player when shot
    //
    if (DamageTaken > 0) {
        if (pAim->xpos < xPos) {
            BlickRichtung = DirectionEnum::LINKS;
            xSpeed = -24.0f;
        } else {
            BlickRichtung = DirectionEnum::RECHTS;
            xSpeed = 24.0f;
        }
    }

    // Falling down?
    //
    const bool onSlope = blocku & (BLOCKWERT_SCHRAEGE_L | BLOCKWERT_SCHRAEGE_R);
    const bool onGround = onSlope || (blocku & (BLOCKWERT_WAND | BLOCKWERT_PLATTFORM));
    if (Handlung != GEGNER::STEHEN) {
        if (onGround) {
            ySpeed = 0.0f;
            yAcc = 0.0f;
        } else {
            if (ySpeed == 0.0f)
                ySpeed = 5.0f;
            yAcc = 3.0f;
        }

        if (!onSlope) {
            // Check for collision to the left or right and, if necessary, reverse
            if (BlickRichtung == DirectionEnum::LINKS)
                if (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND) {
                    BlickRichtung = DirectionEnum::RECHTS;
                    xSpeed *= -1.0f;
                }

            if (BlickRichtung == DirectionEnum::RECHTS)
                if (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND) {
                    BlickRichtung = DirectionEnum::LINKS;
                    xSpeed *= -1.0f;
                }
        }
    }

    // Update the current action
    switch (Handlung) {
        // For the first time on screen?
        // And then you get the sound.
        //
        case GEGNER::INIT: {
            SoundManager.PlayWave(100, 128, 10000 + SDL_rand(1000), SOUND::FEUERFALLE);
            Handlung = GEGNER::LAUFEN;
        } break;

        case GEGNER::FALLEN:  // Normally falling down
        {
            // Not too high speed
            if (ySpeed > 25.0f)
                ySpeed = 25.0f;

            // Testing if the lava man gets to the ground
            if (onGround) {
                Handlung = GEGNER::LAUFEN;
                yAcc = 0.0f;
                ySpeed = 0.0f;
            }
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the lava man
    if (Handlung != GEGNER::WATSCHELN && Handlung != GEGNER::SPRINGEN)
        TestDamagePlayers(35.0f, true);
}

// --------------------------------------------------------------------------------------
// Lavaman Explodes
// --------------------------------------------------------------------------------------

void GegnerLavamann::GegnerExplode() {
    for (int i = 0; i < 8; i++) {
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(40)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(50)), SMOKEBIG);

        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(40)),
                                    yPos - 10.0f + static_cast<float>(GetRandom(50)), SMOKE3);

        PartikelSystem.PushPartikel(xPos - 60.0f + static_cast<float>(GetRandom(80)),
                                    yPos - 50.0f + static_cast<float>(GetRandom(60)), EXPLOSIONFLARE);

        PartikelSystem.PushPartikel(xPos - 40.0f + static_cast<float>(GetRandom(40)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(50)), EXPLOSION_MEDIUM2);

        PartikelSystem.PushPartikel(xPos - 20.0f + static_cast<float>(GetRandom(50)),
                                    yPos - 20.0f + static_cast<float>(GetRandom(50)), MINIFLARE);
    }

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 350;
}
