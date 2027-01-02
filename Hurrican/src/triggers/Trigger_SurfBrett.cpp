// --------------------------------------------------------------------------------------
// The surfboard
//
// Activates as soon as the player jumps on it
// Then it rests, the level scrolls with
// Always stays at player's x-height
// --------------------------------------------------------------------------------------

#include "Trigger_SurfBrett.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSurfBrett::GegnerSurfBrett(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    BlickRichtung = DirectionEnum::RECHTS;
    Energy = 100;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = false;
    SmokeCount = 0.0f;
    yAcc = 0.25f;
}

// --------------------------------------------------------------------------------------
// SurfBrett KI
// --------------------------------------------------------------------------------------

void GegnerSurfBrett::DoKI() {
    /*
    SimpleAnimation();
    BlickRichtung	= DirectionEnum::LINKS;

    // Check for contact with the player
    //
    PlattformTest(GegnerRect[GegnerArt]);

    // Influence level music?
    // Because in stage xx the music only starts when the player jumps on the SurfBrett!
    //
    if (MUSIC::IsPlaying(SoundManager.its_Songs[MUSIC::STAGEMUSIC]->SongData))
        SoundManager.StopSong(MUSIC::STAGEMUSIC, true);

    // Jump up, then go.
    //
    if (pPlayer->AufPlattform == this &&
        Action == GEGNER:STEHEN
    {
        Handlung = GEGNER::LAUFEN;
        pPlayer->Handlung = SURFEN;
        TileEngine.ScrollLevel (xPos - 150, yPos - 350,  ZUSTAND_SCROLLTOLOCK);

        // Shortly leaving
        //
        yPos = float (Value1);
        pPlayer->JumpedOnSurfboard = true;
        SoundManager.PlayWave(100, 128, 11025, SOUND::EXPLOSION1);
        PartikelSystem.PushPartikel (xPos - 20, yPos - 20, EXPLOSION_MEDIUM2);
    }

    // Update the current action
    switch (Handlung)
    {
        // Wait for Hurrican
        //
        case GEGNER:STEHEN:
        {
            // Letting the swings
            //
            if (int (yPos) <= Value1) yAcc =  0.25f;
            if (int (yPos) >  Value1) yAcc = -0.25f;

            if (ySpeed >  1.0f)	ySpeed =  1.0f;
            if (ySpeed < -1.0f)	ySpeed = -1.0f;
        } break;

        case GEGNER::SPRINGEN:
        {
            // Match xPos to and yPos from player pos
            //
            xPos = pPlayer->xpos;

            if (pPlayer->AufPlattform == this)
                pPlayer->ypos = yPos + GegnerRect [GegnerArt].top - 64;

            // lowering again
            if (Value2 - int (pPlayer->ypos) > 50 ||
                pPlayer->Aktion [AKTION_JUMP] == false)
                yAcc = 8.0f;

            // Landed again
            if (int (yPos) > Value1)
            {
                ySpeed = 0.0f;
                yAcc = 0.0f;
                Handlung = GEGNER::LAUFEN;
                pPlayer->Handlung = SURFEN;
            }
        } break;

        case GEGNER::LAUFEN:						// Fly normally and shoot every now and then
        {
            // Letting the swings
            //
            if (int (yPos) <= Value1) yAcc =  0.25f;
            if (int (yPos) >  Value1) yAcc = -0.25f;

            if (ySpeed >  1.0f)	ySpeed =  1.0f;
            if (ySpeed < -1.0f)	ySpeed = -1.0f;

            // Match xPos to and yPos from player pos
            //
            xPos = pPlayer->xpos;

            if (pPlayer->AufPlattform == this)
                pPlayer->ypos = yPos + GegnerRect [GegnerArt].top - 64;

            // Producing splashes
            //
            SmokeCount -= Timer.sync(1.0f);
            if (SmokeCount < 0.0f)
            {
                SmokeCount += 0.5f;

                PartikelSystem.PushPartikel(xPos - 25 + rand()%20, yPos + 12, WATERFLUSH2);

                for (int i = 0; i < 5; i++)
                    PartikelSystem.PushPartikel(xPos  + rand()%50, yPos+30, WASSERTROPFEN);
            }

            // Jumping
            //
            if (pPlayer->Handlung == SURFENJUMP &&
                pPlayer->JumpPossible == true)
            {
                pPlayer->JumpPossible = false;
                Value2 = int (pPlayer->ypos);
                ySpeed = -30;
                yAcc   = 0.0f;
                Handlung = GEGNER::SPRINGEN;
            }
        } break;
    }

    // Go up the jumping hills?
    if (blockr & BLOCKWERT_GEGNERWAND)
    {
        ySpeed = 0.0f;
        yAcc   = 0.0f;
        yPos -= Timer.sync(pPlayer->xadd + pPlayer->AutoScrollspeed);
    }

    // Jumping up the jumps?
    if (blockr & BLOCKWERT_WENDEPUNKT ||
        blocku & BLOCKWERT_WENDEPUNK ||
        blockl & BLOCKWERT_WENDEPUNKT
    {
        ySpeed = -30.0f;
        yAcc   = 8.0f;
        Handlung = GEGNER::SPRINGEN;
    }
    */
}

// --------------------------------------------------------------------------------------
// SurfBrett Explodes (Doesn't)
// --------------------------------------------------------------------------------------

void GegnerSurfBrett::GegnerExplode() {}
