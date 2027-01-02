// --------------------------------------------------------------------------------------
// The little wasp
//
// flies a little more confused through the area than the wasp
// --------------------------------------------------------------------------------------

#include "Gegner_SmallWespe.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSmallWespe::GegnerSmallWespe(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    AnimStart = 0;
    AnimEnde = 4;
    AnimSpeed = 0.5f;
    xSpeed = 0.0f;
    ySpeed = 0.0f;
    xAcc = 0.0f;
    yAcc = 0.0f;
    Energy = 50;
    Value1 = static_cast<int>(pAim->xpos) - 100 + GetRandom(200);  // Pick a random destination toward the player
    Value2 = static_cast<int>(pAim->ypos) - 100 + GetRandom(50);   // with a small random offset
    ChangeLight = Light;
    Destroyable = true;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSmallWespe::DoKI() {
    static float MAXSPEED = 15.0f;

    SimpleAnimation();

    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Wait until the player gets close enough
        {
            if (PlayerAbstand() < 500) {
                Value1 =
                    static_cast<int>(pAim->xpos) + 35 - 50 + GetRandom(100);  // Pick a random destination toward the player
                Value2 = static_cast<int>(pAim->ypos) + 40 - 50 + GetRandom(30);  // with a small random offset
                Handlung = GEGNER::VERFOLGEN;
            }
        } break;

        case GEGNER::VERFOLGEN:  // Wasp tracks the player
        {
            // Point to the left of the wasp
            if (Value1 < xPos) {
                if (!(blockl & BLOCKWERT_WAND)) {
                    xAcc = -3.0;
                    BlickRichtung = DirectionEnum::LINKS;
                }
            }

            // Point to the right of the wasp
            if (Value1 > xPos) {
                if (!(blockr & BLOCKWERT_WAND)) {
                    xAcc = 3.0;
                    BlickRichtung = DirectionEnum::RECHTS;
                }
            }

            // Point above the wasp
            if (Value2 < yPos) {
                if (!(blocko & BLOCKWERT_WAND))
                    yAcc = -3.0;
                else {
                    Handlung = GEGNER::VERFOLGEN;
                    ySpeed = 20;
                }
            }

            // Point below the wasp
            if (Value2 > yPos) {
                if (!(blocku & BLOCKWERT_WAND))
                    yAcc = 3.0;
                else {
                    ySpeed = -10.0f;
                    yAcc = 0.0f;
                }
            }

            xSpeed = std::clamp(xSpeed, -MAXSPEED, MAXSPEED);
            ySpeed = std::clamp(ySpeed, -MAXSPEED, MAXSPEED);

            int dx = abs(static_cast<int>(xPos) - Value1);
            int dy = abs(static_cast<int>(yPos) - Value2);

            // Close to the player "strike"?
            if (PlayerAbstand() < 200)
                MAXSPEED = 20.0f;
            else
                MAXSPEED = 8.0f;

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
                Value2 = static_cast<int>(pAim->ypos) + 40 - 50 + GetRandom(30);  // with a small random offset
            }
        } break;

        // Wasp crashes
        case GEGNER::FALLEN: {
            // Hit a wall?
            if (blockl & BLOCKWERT_WAND || blockr & BLOCKWERT_WAND || blocko & BLOCKWERT_WAND ||
                blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)
                Energy = 0.0f;

            // Maximum falling speed
            if (ySpeed > 35.0f)
                yAcc = 0.0f;

            // Smoke the wasp
            if (AnimCount == 0.0f && AnimPhase % 2 == 0)
                PartikelSystem.PushPartikel(xPos + 12, yPos + 5, SMOKE);
        } break;

        default:
            break;
    }  // switch

    // Test if the wasp has touched a player, and if it does, it bounces off and throws the player back a little.
    if (Handlung != GEGNER::FALLEN)
        for (int p = 0; p < NUMPLAYERS; p++)
            if (SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], Player[p].xpos, Player[p].ypos,
                                Player[p].CollideRect) == true) {
                // Wegschieben(GegnerRect[GegnerArt], 0.0f);
                if (xPos + 25 > Player[p].xpos + 35 && BlickRichtung == DirectionEnum::LINKS && xSpeed < -4.0f) {
                    xSpeed = 16.0f;
                    Player[p].DamagePlayer(8.0f);
                } else if (xPos + 25 < Player[p].xpos + 35 && BlickRichtung == DirectionEnum::RECHTS && xSpeed > 4.0f) {
                    xSpeed = -16.0f;
                    Player[p].DamagePlayer(8.0f);
                }
            }

    // When falling red
    //
    if (Handlung == GEGNER::FALLEN)
        DamageTaken = 192.0f;

    // Lost so much energy that the wasp crashes?
    if (Energy <= 0.0f && Handlung != GEGNER::FALLEN) {
        Handlung = GEGNER::FALLEN;
        Energy = 30.0f;
        ySpeed = 3.0f;
        xAcc = 0.0f;
        yAcc = 2.0f;

        PartikelSystem.PushPartikel(xPos + 2.0f,
                                    yPos - 10.0f, EXPLOSION_MEDIUM);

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

void GegnerSmallWespe::GegnerExplode() {
    // Explosion
    PartikelSystem.PushPartikel(xPos + 2.0f, yPos - 10.0f, EXPLOSION_MEDIUM);

    // Smoking splitters
    for (int i = 0; i < 3; i++)
        PartikelSystem.PushPartikel(xPos + 15.0f, yPos + 20.0f, SPLITTER);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 200;
}
