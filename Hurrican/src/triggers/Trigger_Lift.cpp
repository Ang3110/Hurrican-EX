// --------------------------------------------------------------------------------------
// The lift
//
// Ride up as soon as the Hurrican is on it and explode when the countdown has expired or when the Hurrican
// jumps down
// Value1 indicates how fast the countdown counts down
// Value2 stores the origin y position
// --------------------------------------------------------------------------------------

#include "Trigger_Lift.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerLift::GegnerLift(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::LINKS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    TestBlock = false;
    SmokeDelay = 0.0f;
    AnimSpeed = Value1 / 10.0f;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerLift::DoKI() {
    BlickRichtung = DirectionEnum::LINKS;

    // Animate
    if (AnimEnde > 0)  // Should I be animated at all?
    {
        AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;              // Reset the counter
            AnimPhase++;                // Advance to the next animation frame
            if (AnimPhase >= AnimEnde)  // Has the animation finished?
            {
                for (int i = 0; i < 10; i++)
                    PartikelSystem.PushPartikel(xPos - 30.0f + static_cast<float>(GetRandom(80)),
                                                yPos - 20.0f + static_cast<float>(GetRandom(20)), EXPLOSION_MEDIUM2);

                Handlung = GEGNER::STEHEN;
                AnimPhase = 0;
                AnimEnde = 0;
                yPos = static_cast<float>(Value2);
                ySpeed = 0.0f;
                yAcc = 0.0f;

                for (int p = 0; p < NUMPLAYERS; p++)
                    if (Player[p].AufPlattform == this)
                        Player[p].AufPlattform = nullptr;

                SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);
            }
        }
    }  // Animate

    PlattformTest(GegnerRect[GegnerArt]);

    switch (Handlung) {
        // Lift waiting for the Hurrican
        case GEGNER::STEHEN: {
            Value2 = static_cast<int>(yPos);

            for (int p = 0; p < NUMPLAYERS; p++)
                if (Player[p].AufPlattform == this) {
                    Handlung = GEGNER::LAUFEN;
                    ySpeed = -3.0f;
                    yAcc = -3.0f;
                    AnimPhase = 0;
                    AnimEnde = 10;
                    AnimStart = 0;
                }
        } break;

        // Lift goes up
        case GEGNER::LAUFEN: {
            // Max Speed
            if (ySpeed < -30.0f) {
                yAcc = 0.0f;
                ySpeed = -30.0f;
            }
        } break;
    }
}

// --------------------------------------------------------------------------------------
// Lift Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerLift::GegnerExplode() {}
