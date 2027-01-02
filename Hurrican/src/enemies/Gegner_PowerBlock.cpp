// --------------------------------------------------------------------------------------
// The Bonus Block
//
// If you shoot at him and his energy drops to 0, then an extra jumps out,
// Value 1 is reduced and the energy reset until Value1 == 0
// --------------------------------------------------------------------------------------

#include "Gegner_PowerBlock.hpp"
#include "stdafx.hpp"

//					    	Spread Laser Bounce	Blitz Shield Energy	Rad	Powerline Granate Smartbomb Autofire Supershot
//Score
int WaffenVerteilung[14] = {100, 200, 300, 500, 505, 530, 550, 600, 650, 675, 680, 685, 1000, 1000};

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerPowerBlock::GegnerPowerBlock(int Wert1, int Wert2, bool Light) :
    ExtraType(Wert2),
    WeaponSpawned(NUMPLAYERS)
{
    Handlung = GEGNER::STEHEN;
    AnimPhase = 0;
    Energy = 100.0f;

    for (int i = 0; i < 16; i++)
        AlreadySpawned[i] = false;
#if 0
    // Set item number standard to 16 if there are no items in it (because Turri always forgets that in the
    // editor)
    if (Wert1 == 0)
        Value1 = 10;
    else
        Value1 = Wert1;

    // You do less skill.
    //
    if (Skill == SKILL_EASY)
        Value1 = static_cast<int>(Value1 * 1.0f);
    if (Skill == SKILL_MEDIUM)
        Value1 = static_cast<int>(Value1 * 0.7f);
    if (Skill == SKILL_HARD)
        Value1 = static_cast<int>(Value1 * 0.5f);
    if (Skill == SKILL_HURRICAN)
        Value1 = static_cast<int>(Value1 * 0.3f);
#else
    // NOTE why has this been hardcoded?
    Value1 = 4;
#endif
    ChangeLight = Light;
    Destroyable = true;
    OwnDraw = true;
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerPowerBlock::DoDraw() {
    DirectGraphics.SetColorKeyMode();

    // normal
    if (AnimPhase > 0) {
        pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                               yPos - TileEngine.YOffset,
                                               1 + TileEngine.GetUsedPowerBlock() * 2, 0xFFFFFFFF);
    }

    // Then again, the light is shining.
    if (AnimPhase == 2) {
        D3DCOLOR col = D3DCOLOR_RGBA(255, 255, 255, static_cast<int>(DamageTaken));
        pGegnerGrafix[GegnerArt]->RenderSprite(xPos - TileEngine.XOffset,
                                               yPos - TileEngine.YOffset,
                                               AnimPhase + TileEngine.GetUsedPowerBlock() * 2, col);
    }
}

// --------------------------------------------------------------------------------------
// Movement "AI"
// --------------------------------------------------------------------------------------

void GegnerPowerBlock::DoKI() {
    if (AnimPhase == 0)
        Value2 = static_cast<int>(yPos);  // Safeguarding yPos

    if (AnimPhase > 0)
        PlattformTest(GegnerRect[GegnerArt]);

    // Then they appear to be hit.
    if (DamageTaken != 0.0f && AnimPhase == 0) {
        AnimPhase = 1;
        RecordPowerBlock(firstAttacker);
        Energy = 12.0f;
    }

    // Set other animphases when hitting
    //
    if (AnimPhase != 0) {
        if (AnimPhase == 2 && DamageTaken == 0.0f)
            AnimPhase = 1;
    }

    // The player jumped against it
    //
    for (int i = 0; i < NUMPLAYERS; i++)
        if (AnimPhase == 1 && Player[i].yspeed < 0.0f &&
            Player[i].ypos + Player[i].CollideRect.top <= yPos + GegnerRect[GegnerArt].bottom &&
            Player[i].ypos + Player[i].CollideRect.top >= yPos &&
            Player[i].xpos + Player[i].CollideRect.left <= xPos + GegnerRect[GegnerArt].right &&
            Player[i].xpos + Player[i].CollideRect.right >= xPos) {
            Energy = 0;  // Extra Losses
            AnimPhase = 2;
            Handlung = GEGNER::SPRINGEN;  // Allowing block to spin

            yAcc = 4.0f;

            // Set jump speed
            if (ySpeed == 0.0f)
                ySpeed = -8.0f;
            else if (ySpeed > 0.0f)
                ySpeed *= -1.0f;

            Player[i].yspeed = -Player[i].yspeed * 2 / 3;  // Player bounces off
        }

    // Block after jumping back down?
    if (ySpeed != 0.0f) {
        if (yPos > Value2)  // Reached the old position?
        {
            yPos = static_cast<float>(Value2);
            ySpeed = 0.0f;
            yAcc = 0.0f;
            Handlung = GEGNER::STEHEN;
        }
    }

    if (Energy <= 0.0f)  // Losing an extra?
    {
        AnimPhase = 2;
        Player[0].Score += 10;  // Award points

        int extra;

        // Spitting out special items?
        //
        if (ExtraType != 0)
            extra = ExtraType;

        // Otherwise by chance
        //
        else {
            // First Powerup Always Energy
            extra = 5;
            if (Value1 != 4) {
                while (AlreadySpawned[extra]) {
                    // Set the corresponding extra by random distribution
                    int r;
                    if (WeaponSpawned > 0)
                        r = GetRandom(675);
                    else
                        r = GetRandom(175) + 500;

                    for (int i = 0; i < 12; i++)
                        if (r < WaffenVerteilung[i]) {
                            if (i <= 2)
                                WeaponSpawned--;

                            extra = i;
                            break;
                        }
                }
            }

            AlreadySpawned[extra] = true;
        }

        Gegner.PushGegner(xPos + 10, yPos, EXTRAS, extra, 0, true);

        Value1--;            // Reduce extra storage one
        if (Value1 > 0)      // And if there's one more in it,
            Energy = 12.0f;  // Then restart the energy.
        else
            Energy = 0.0f;  // Otherwise breaking =
    }
}

// --------------------------------------------------------------------------------------
// Explosion
// --------------------------------------------------------------------------------------

void GegnerPowerBlock::GegnerExplode() {
    for (int i = 0; i < NUMPLAYERS; i++)
        if (Player[i].AufPlattform == this) {
            Player[i].AufPlattform = nullptr;
            Player[i].JumpPossible = false;
            Player[i].Handlung = PlayerActionEnum::SPRINGEN;
            Player[i].AnimPhase = 0;
            Player[i].yspeed = 0.5f;
            Player[i].JumpAdd = PLAYER_JUMPADDSPEED;
        }

    // Award points
    Player[0].Score += 100;

    // Creating an explosion
    PartikelSystem.PushPartikel(xPos - 30.0f, yPos - 30.0f, EXPLOSION_BIG);

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 11025, SOUND::EXPLOSION1);  // Play the sound
}
