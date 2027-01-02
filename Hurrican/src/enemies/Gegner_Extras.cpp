// --------------------------------------------------------------------------------------
// The Extras
//
// Flying around, waiting to be collected
// Value1 specifies the respective type of extra
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// The Extras
// Value1 indicates in each case which extra is involved, wherein
// 0  : Spreadshot
// 1  : Laser
// 2  : Bounceshot
// 3 : flash beam
// 4 : Protective shield
// 5 : Energy
// 6  : Rad-Power
// 7  : Powerline
// 8  : Grenade
// 9  : SmartBomb
// 10 : Autofire
// 11 : large Boller
// 12 : Bonus Points
// --------------------------------------------------------------------------------------

#include "Gegner_Extras.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerExtras::GegnerExtras(int Wert1, int Wert2, bool Light) {
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 1.0f;
    Value1 = Wert1;
    Value2 = Wert2;
    AnimPhase = Value1;
    ChangeLight = false;

    // Flying out?
    if (Value2 == 0) {
        Handlung = GEGNER::SPRINGEN;
        ySpeed = static_cast<float>(GetRandom(40)) / 10.0f - 20.0f;
        yAcc = 5.0f;

        if (Value1 == 0)
            xSpeed = 9.0f;
        else if (Value1 == 1)
            xSpeed = -9.0f;
        else if (Value1 == 2)
            xSpeed = 0.0f;
        else {
            xSpeed = static_cast<float>(GetRandom(80) + 20) / 8.0f;
            if (GetRandom(2) == 0)
                xSpeed *= -1;
        }

        xSpeed += static_cast<float>(GetRandom(20) - 10) / 5.0f;
    }

    // Otherwise remain
    else
        Handlung = GEGNER::SPECIAL;

    Destroyable = false;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerExtras::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;

    switch (Handlung) {
        case GEGNER::SPRINGEN:  // Extra still falls out in the arc
        {
            // bounce off the ceiling
            /*if (blocko & BLOCKWERT_WAND &&
                ySpeed < 0.0f)
                ySpeed = -ySpeed;*/

            // ricochet on the wall
            if (blockl & BLOCKWERT_WAND || blockr & BLOCKWERT_WAND)
                xSpeed = -xSpeed;

            // Fall ended or come to the ground
            if (ySpeed >= 25.0f) {
                ySpeed = -1.0f;
                xSpeed = 0;
                yAcc = 0;
                Handlung = GEGNER::STEHEN;

                // In the tutorial, the grenades fly faster up =
                if (RunningTutorial == true && Value1 == 8)
                    ySpeed = -3.0f;
            }

        } break;

        case GEGNER::STEHEN:  // The extra is slowly floating up
        {
            // Stop at the ceiling
            if (blocko & BLOCKWERT_WAND)
                ySpeed = 0;

            // Slowing down speed
            if (xSpeed > 0.0f) {
                xSpeed -= Timer.sync(0.5f);

                if (xSpeed < 0.0f)
                    xSpeed = 0.0f;
            }

            if (xSpeed < 0.0f) {
                xSpeed += Timer.sync(0.5f);

                if (xSpeed > 0.0f)
                    xSpeed = 0.0f;
            }
        } break;

    }  // switch

    // Test whether the player has collected the extra
    PlayerClass *pCollector = nullptr;

    for (int i = 0; i < NUMPLAYERS; i++)
        if (SpriteCollision(xPos, yPos, GegnerRect[GegnerArt], Player[i].xpos, Player[i].ypos, Player[i].CollideRect) ==
            true)
            pCollector = &Player[i];

    if (pCollector != nullptr)  // &&
                             // Handlung != GEGNER::SPRINGEN)
    {
        // Give points for extras
        pCollector->Score += 10;

        // Show "Collection" effect
        PartikelSystem.PushPartikel(xPos - 4.0f, yPos - 4.0f, EXTRACOLLECTED);

        // Weapons upgrade collected?
        if (Value1 < 3) {
            // Are upgrades still necessary?
            if (pCollector->CurrentWeaponLevel[Value1] < 8) {
                // Increase the number of powerups collected
                // pCollector->CollectedPowerUps[Value1]++;

                // Maximum achieved? then set new weapons level
                // if (pCollector->CollectedPowerUps[Value1] >= pCollector->NextWeaponLevel[Value1])
                {
                    // pCollector->CollectedPowerUps [Value1] = 0;
                    pCollector->CurrentWeaponLevel[Value1]++;
                    // pCollector->CalcWeaponLevels();

                    // Creating PowerUp Effect
                    //
                    PartikelSystem.ClearPowerUpEffects();

                    // DKS - Original code, entirely rewritten below
                    // for (int i = 0; i < 300; i++)
                    //{
                    //    int p = rand ()%360;
                    //    int r = rand ()%30+100;
                    //
                    //    //DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                    //    //DKS BUGFIX - why did the original code use radian sin/cos with random numbers within
                    //    //       huge ranges.. above values look like they were meant to be degrees - switched to
                    //    deg.
                    //    // ORIGINAL LINE:
                    //    //PartikelSystem.PushPartikel (float (pCollector->xpos + 40 - 6 + sin ((float)p)*r),
                    //    //	      float (pCollector->ypos + 40 - 6 + cos ((float)p)*r), KRINGELR + Value1,
                    //    pCollector);
                    //    // FIXED LINE:
                    //    PartikelSystem.PushPartikel (pCollector->xpos + 40.0f - 6.0f + sin_deg(p)*r,
                    //            pCollector->ypos + 40.0f - 6.0f + cos_deg(p)*r, KRINGELR + Value1, pCollector);
                    //}
                    // DKS-Rewrote the above to use radians directly and allow bitwise ops to replace mod operator.
                    for (int i = 0; i < 300; i++) {
                        float ang = TWO_PI * (1.0f / 512.0f) * static_cast<float>(GetRandom(512));
                        float r = static_cast<float>(GetRandom(32) + 98);
                        PartikelSystem.PushPartikel(pCollector->xpos + (40.0f - 6.0f) + sin_rad(ang) * r,
                                                    pCollector->ypos + (40.0f - 6.0f) + cos_rad(ang) * r,
                                                    KRINGELR + Value1, pCollector);
                    }

                    SoundManager.PlayWave(100, 128, 11025, SOUND::UPGRADE);
                    pCollector->BlinkCounter = 9.5f;
                    pCollector->BlinkColor = Value1 + 1;
                }
            }

            // Put current weapon on last collected extra if the weapon becomes stronger as a result
            //
            if (pCollector->CurrentWeaponLevel[Value1] > pCollector->CurrentWeaponLevel[pCollector->SelectedWeapon] ||
                RunningTutorial == true)
                pCollector->SelectedWeapon = Value1;
        }

        // Lightning upgrade collected?
        if (Value1 == 3) {
            // Are upgrades still necessary?
            if (pCollector->CurrentWeaponLevel[Value1] < 16) {
                // Increase the number of powerups collected
                // pCollector->CollectedPowerUps[Value1]++;

                // Maximum achieved? then set new weapons level
                // if (pCollector->CollectedPowerUps[Value1] >= pCollector->NextWeaponLevel[Value1])
                {
                    // pCollector->CollectedPowerUps [Value1] = 0;
                    pCollector->CurrentWeaponLevel[Value1]++;
                    // pCollector->NextWeaponLevel   [Value1] = 3;

                    // Creating PowerUp Effect
                    //
                    PartikelSystem.ClearPowerUpEffects();

                    for (int i = 0; i < 300; i++) {
                        float p = static_cast<float>(GetRandom(360));
                        float r = static_cast<float>(GetRandom(30) + 100);

                        // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                        // DKS BUGFIX - why did the original code use radian sin/cos with random numbers within
                        //       huge ranges.. above values look like they were meant to be degrees - switched to deg..
                        // PartikelSystem.PushPartikel (float (pCollector->xpos + 40 - 6 + sin ((float)p)*r),
                        //                               float (pCollector->ypos + 40 - 6 + cos ((float)p)*r),
                        //                               KRINGELHB, pCollector);
                        PartikelSystem.PushPartikel(pCollector->xpos + 40.0f - 6.0f + sin_deg(p) * r,
                                                    pCollector->ypos + 40.0f - 6.0f + cos_deg(p) * r, KRINGELHB,
                                                    pCollector);
                    }

                    SoundManager.PlayWave(100, 128, 11025, SOUND::UPGRADE);
                    pCollector->BlinkCounter = 9.5f;
                    pCollector->BlinkColor = 4;
                }
            }
        }

        // Protective shield
        if (Value1 == 4)
            pCollector->GiveShield();

        // Refreshing energy
        if (Value1 == 5)
            pCollector->Energy = MAX_ENERGY;

        // Refreshing wheel energy
        if (Value1 == 6)
            pCollector->Armour = MAX_ARMOUR;

        // Powerline
        if (Value1 == 7 && pCollector->PowerLines < PLAYER_MAXEXTRAS)
            pCollector->PowerLines++;

        // Grenades
        if (Value1 == 8 && pCollector->Grenades < PLAYER_MAXEXTRAS)
            pCollector->Grenades++;

        // SmartBomb
        if (Value1 == 9 && pCollector->SmartBombs < 1)
            pCollector->SmartBombs++;

        // Autofire
        if (Value1 == 10)
            pCollector->AutoFireExtra += 120;

        // Supershot
        if (Value1 == 11)
            pCollector->RiesenShotExtra += 120;

        // Score
        if (Value1 == 12)
            Player[0].Score += 100;

        Energy = 0.0f;

        SoundManager.PlayWave(100, 128, 11025, SOUND::VOICE_SPREAD + Value1);  // Play the sound

        switch (Value1) {
            case 0:
            case 1:
            case 2:
            case 4:
                SoundManager.PlayWave(100, 128, 11025, SOUND::COLLECT);  // Play the sound
                break;

            case 8:
            case 9:
            case 10:
                SoundManager.PlayWave(100, 128, 11000 + SDL_rand(1000), SOUND::AMMO);  // Play the sound
                break;

            default:
                SoundManager.PlayWave(100, 128, 11025, SOUND::COLLECT);  // Play the sound
                break;
        }

        SoundManager.PlayWave(100, 128, 11025, SOUND::COLLECT);  // Play the sound
    }
}

// --------------------------------------------------------------------------------------
// The extra disappears
// --------------------------------------------------------------------------------------

void GegnerExtras::GegnerExplode() {}
