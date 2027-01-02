// --------------------------------------------------------------------------------------
// The Flying large Bag
//
// Flying around, is large and balls on the hurri
// --------------------------------------------------------------------------------------

#include "Gegner_Flugsack.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFlugsack::GegnerFlugsack(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 50;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    xSpeed = 0.0f;
    ySpeed = 0.0f;
    xAcc = 2.0f;
    yAcc = 2.0f;
    AnimSpeed = 1.5f;
    AnimEnde = 10;
    ShotCount = 1.0f;
    SmokeCount = 0.2f;

    if (Value1 == 99)
        Energy = 0.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFlugsack::DoKI() {
    SimpleAnimation();

    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Fly normally and shoot every now and then
        {
            if (pAim->xpos + 45 < xPos + GegnerRect[GegnerArt].left)
                BlickRichtung = DirectionEnum::LINKS;

            if (pAim->xpos + 45 > xPos + GegnerRect[GegnerArt].right)
                BlickRichtung = DirectionEnum::RECHTS;

            // Flying around
            if (ySpeed > 6.0f)
                yAcc = -2.0f;
            if (ySpeed < -6.0f)
                yAcc = 2.0f;
            if (xSpeed > 5.0f)
                xAcc = -2.0f;
            if (xSpeed < -5.0f)
                xAcc = 2.0f;

            // Follow the player
            if (pAim->xpos + 45 < xPos + 40 && !(blockl & BLOCKWERT_WAND))
                xPos -= Timer.sync(4.0f);
            if (pAim->xpos + 45 > xPos + 40 && !(blockr & BLOCKWERT_WAND))
                xPos += Timer.sync(4.0f);
            if (pAim->ypos + 45 < yPos + 45 && !(blocko & BLOCKWERT_WAND))
                yPos -= Timer.sync(4.0f);
            if (pAim->ypos + 45 > yPos + 45 && !(blocku & BLOCKWERT_WAND))
                yPos += Timer.sync(4.0f);

            if (blocko & BLOCKWERT_WAND || blocko & BLOCKWERT_GEGNERWAND)
                ySpeed = 4.0f;
            if (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_GEGNERWAND)
                ySpeed = -4.0f;
            if (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND)
                xSpeed = 4.0f;
            if (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND)
                xSpeed = -4.0f;

            // Smoke issuing
            SmokeCount -= Timer.sync(1.0f);
            if (SmokeCount < 0.0f) {
                SmokeCount += 0.1f;

                if (BlickRichtung == DirectionEnum::LINKS)
                    PartikelSystem.PushPartikel(xPos + 66.0f, yPos + 50.0f, FLUGSACKSMOKE2);
                else
                    PartikelSystem.PushPartikel(xPos, yPos + 50.0f, FLUGSACKSMOKE);
            }

            // Shooting at a certain minimum distance
            if (PlayerAbstand() <= 400 && ((BlickRichtung == DirectionEnum::LINKS && pAim->xpos + 45 <= xPos) ||
                                           (BlickRichtung == DirectionEnum::RECHTS && pAim->xpos - 45 >= xPos))) {
                ShotCount -= Timer.sync(1.0f);
                if (ShotCount < 0.0f) {
                    SoundManager.PlayWave(100, 128, 11025, SOUND::CANON);

                    if (BlickRichtung == DirectionEnum::LINKS) {
                        PartikelSystem.PushPartikel(xPos + 10.0f, yPos + 2.0f, SMOKE);
                        Projectiles.PushProjectile(xPos + 17.0f, yPos + 10.0f, SUCHSCHUSS);
                    } else {
                        PartikelSystem.PushPartikel(xPos + 45.0f, yPos + 2.0f, SMOKE);
                        Projectiles.PushProjectile(xPos + 53.0f, yPos + 10.0f, SUCHSCHUSS);
                    }

                    switch (Skill) {
                        case SKILL_EASY:     ShotCount += 20.0f; break;
                        case SKILL_MEDIUM:   ShotCount += 15.0f; break;
                        case SKILL_HARD:     ShotCount += 12.0f; break;
                        case SKILL_HURRICAN: ShotCount +=  8.0f; break;
                    }
                }
            }
        } break;

        // The sack falls
        case GEGNER::FALLEN: {
            // Hit a wall?
            if (blockl & BLOCKWERT_WAND || blockr & BLOCKWERT_WAND || blocko & BLOCKWERT_WAND ||
                blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM)
                Energy = 0.0f;

            // Maximum falling speed
            if (ySpeed > 35.0f)
                yAcc = 0.0f;

            // Smoking a flight drone
            if (AnimCount == 0.0f) {
                PartikelSystem.PushPartikel(xPos + 20.0f + static_cast<float>(GetRandom(40)),
                                            yPos + 20.0f + static_cast<float>(GetRandom(30)), SMOKE);
            }

            if (PlayerAbstand() <= 600 && AnimCount == 0.0f && AnimPhase % 2 == 0 && GetRandom(2) == 0) {
                PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(80)),
                                            yPos - 30.0f + static_cast<float>(GetRandom(70)), EXPLOSION_MEDIUM2);
                SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::EXPLOSION1);
            }
        } break;

        default:
            break;
    }  // switch

    // So much energy lost that the Spacko crashes?
    if (Energy <= 0.0f && Handlung != GEGNER::FALLEN) {
        Handlung = GEGNER::FALLEN;
        Energy = 40.0f;
        ySpeed = 3.0f;
        yAcc = 2.0f;
        xAcc = 0.0f;
        AnimSpeed = 0.5f;

        if (BlickRichtung == DirectionEnum::LINKS)
            xSpeed = -5.0f;
        else
            xSpeed = 5.0f;

        if (Value1 == 99)
            xSpeed = 0.0f;
    }

    // Check for contact with the player
    if (Handlung != GEGNER::FALLEN)
        TestDamagePlayers(Timer.sync(4.0f));
}

// --------------------------------------------------------------------------------------
// Explode
// --------------------------------------------------------------------------------------

void GegnerFlugsack::GegnerExplode() {
    for (int i = 0; i < 10; i++)
        PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(80)),
                                    yPos - 30.0f + static_cast<float>(GetRandom(70)), EXPLOSION_MEDIUM2);

    for (int i = 0; i < 5; i++)
        PartikelSystem.PushPartikel(xPos + 20.0f + static_cast<float>(GetRandom(40)),
                                    yPos + 20.0f + static_cast<float>(GetRandom(30)), SPLITTER);

    SoundManager.PlayWave(75, 128, 11025 + SDL_rand(2000), SOUND::EXPLOSION4);  // Play the sound

    Player[0].Score += 225;
}
