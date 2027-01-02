// --------------------------------------------------------------------------------------
// The Stahlmecke
//
// Fly towards the player as soon as she enters the picture
// If hit, it crashes smoking and explodes on the next wall/floor
// --------------------------------------------------------------------------------------

#include "Gegner_Stahlmuecke.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerStahlmuecke::GegnerStahlmuecke(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    AnimStart = 0;
    AnimEnde = 8;
    AnimSpeed = 0.5f;
    xSpeed = 0.0f;
    ySpeed = 0.0f;
    xAcc = 0.0f;
    yAcc = 0.0f;
    Energy = 10;
    Value1 = static_cast<int>(pAim->xpos) - 100 + GetRandom(200);  // Pick a random destination toward the player
    Value2 = static_cast<int>(pAim->ypos) - 100 + GetRandom(200);  // with a small random offset
    ChangeLight = Light;
    Destroyable = true;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Render
// --------------------------------------------------------------------------------------

void GegnerStahlmuecke::DoDraw() {
    bool mirrored = BlickRichtung == DirectionEnum::RECHTS;

    if (Handlung != GEGNER::FALLEN)
        pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                               yPos - TileEngine.YOffset, AnimPhase, 0xFFFFFFFF,
                                               mirrored);
    else
        pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                               yPos - TileEngine.YOffset, AnimPhase, 0xFFFF0000,
                                               mirrored);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerStahlmuecke::DoKI() {
    SimpleAnimation();

    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Wait until the player gets close enough
        {
            if ((xSpeed < 0.0f && blockl & BLOCKWERT_WAND) || (xSpeed > 0.0f && blockr & BLOCKWERT_WAND))
                xSpeed *= -1.0f;

            if (PlayerAbstand() < 500) {
                Value1 =
                    static_cast<int>(pAim->xpos) + 35 - 50 + GetRandom(100);  // Pick a random destination toward the player
                Value2 = static_cast<int>(pAim->ypos) + 40 - 50 + GetRandom(100);  // with a small random offset
                Handlung = GEGNER::VERFOLGEN;
            }
        } break;

        case GEGNER::VERFOLGEN:  // Mosquitoes chasing the player
        {
            // Point left of the mosquito
            if (Value1 < xPos) {
                if (!(blockl & BLOCKWERT_WAND)) {
                    xAcc = -3.0;
                    BlickRichtung = DirectionEnum::LINKS;
                }
            }

            // Point to the right of the mosquito
            if (Value1 > xPos) {
                if (!(blockr & BLOCKWERT_WAND)) {
                    xAcc = 3.0;
                    BlickRichtung = DirectionEnum::RECHTS;
                }
            }

            // Point above the mosquito
            if (Value2 < yPos) {
                if (!(blocko & BLOCKWERT_WAND))
                    yAcc = -3.0;
                else {
                    Handlung = GEGNER::VERFOLGEN;
                    ySpeed = 20;
                }
            }

            // Point below the mosquito
            if (Value2 > yPos) {
                if (!(blocku & BLOCKWERT_WAND))
                    yAcc = 3.0;
                else {
                    ySpeed = -10.0f;
                    yAcc = 0.0f;
                }
            }

            xSpeed = std::clamp(xSpeed, -10.0f, 10.0f);
            ySpeed = std::clamp(ySpeed, -10.0f, 10.0f);

            int dx = abs(static_cast<int>(xPos) - Value1);
            int dy = abs(static_cast<int>(yPos) - Value2);

            // Point reached or distance too large? then set new goal
            if (PlayerAbstand() > 400 || (dx * dx + dy * dy) < 20 * 20)

            {
                Value1 = static_cast<int>(pAim->xpos) - 50 + GetRandom(100);  // Pick a random destination toward the player
                Value2 = static_cast<int>(pAim->ypos) - 50 + GetRandom(100);  // with a small random offset
            }

            // Come to the wall? Then also set a new goal
            if (blockl & BLOCKWERT_WAND || blockr & BLOCKWERT_WAND || blocko & BLOCKWERT_WAND ||
                blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM) {
                Value1 =
                    static_cast<int>(pAim->xpos) + 35 - 50 + GetRandom(100);  // Pick a random destination toward the player
                Value2 = static_cast<int>(pAim->ypos) + 40 - 50 + GetRandom(100);  // with a small random offset
            }

            // Do not fly into the water
            if (blockl & BLOCKWERT_WASSER || blockr & BLOCKWERT_WASSER || blocko & BLOCKWERT_WASSER ||
                blocku & BLOCKWERT_WASSER) {
                Handlung = GEGNER::LAUFEN;

                if (ySpeed > 0.0f)
                    ySpeed *= -1.0f;

                xAcc = 0.0f;
                yAcc = 0.0f;
            }
        } break;

        // Mosquito crashes
        case GEGNER::FALLEN: {
            // Hit a wall?
            if (blockl & BLOCKWERT_WAND || blockr & BLOCKWERT_WAND || blocko & BLOCKWERT_WAND ||
                blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)
                Energy = 0.0f;

            // Maximum falling speed
            if (ySpeed > 35.0f)
                yAcc = 0.0f;

            // Smoking mosquitoes
            if (AnimCount == 0.0f && AnimPhase % 2 == 0)
                PartikelSystem.PushPartikel(xPos + 12, yPos + 5, SMOKE);
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the mosquito
    if (Handlung != GEGNER::FALLEN)
        TestDamagePlayers(Timer.sync(1.5f));

    // So much energy lost that the mosquito crashes?
    if (Energy <= 0.0f && Handlung != GEGNER::FALLEN) {
        Handlung = GEGNER::FALLEN;
        Energy = 30.0f;
        ySpeed = 3.0f;
        xAcc = 0.0f;
        yAcc = 2.0f;

        PartikelSystem.PushPartikel(xPos + 2.0f, yPos - 10.0f, EXPLOSION_MEDIUM3);

        for (int i = 0; i < 5; i++)
            PartikelSystem.PushPartikel(xPos + 2.0f + static_cast<float>(GetRandom(20)),
                                        yPos - 10.0f + static_cast<float>(GetRandom(10)), SMOKE2);

        if (BlickRichtung == DirectionEnum::LINKS)
            xSpeed = -5.0f;
        else
            xSpeed = 5.0f;
    }
}

// --------------------------------------------------------------------------------------
// Explode
// --------------------------------------------------------------------------------------

void GegnerStahlmuecke::GegnerExplode() {
    // Explosion
    PartikelSystem.PushPartikel(xPos + 2.0f, yPos - 10.0f, EXPLOSION_MEDIUM3);

    // Smoking splitters
    for (int i = 0; i < 3; i++)
        PartikelSystem.PushPartikel(xPos + 15.0f, yPos + 20.0f, SPLITTER);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 200;
}
