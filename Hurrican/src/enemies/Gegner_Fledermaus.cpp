// --------------------------------------------------------------------------------------
// The bat
//
// Hangs on the ceiling and flies towards the Hurrican when it comes close, or when she is shot
// --------------------------------------------------------------------------------------

#include "Gegner_Fledermaus.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerFledermaus::GegnerFledermaus(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::STEHEN;
    Energy = 35;
    AnimSpeed = 0.75f;
    ChangeLight = Light;
    Destroyable = true;
    AnimPhase = 15;
    AnimStart = 15;
    AnimEnde = 21;
    Value1 = Wert1;
    Value2 = Wert2;

    // Flying off right away? (Cave "Boss" T.R. Schmidt Orgien Quark)
    //
    if (Value2 == 1)
        Handlung = GEGNER::LAUFEN;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerFledermaus::DoKI() {
    SimpleAnimation();

    if ((blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM) && ySpeed > 0.0f)
        ySpeed = -ySpeed;
    if (blocko & BLOCKWERT_WAND && ySpeed < 0.0f)
        ySpeed = -ySpeed;
    if (blockr & BLOCKWERT_WAND && xSpeed > 0.0f) {
        xSpeed = -xSpeed;
        BlickRichtung = DirectionEnum::LINKS;
    }
    if (blockl & BLOCKWERT_WAND && xSpeed < 0.0f) {
        xSpeed = -xSpeed;
        BlickRichtung = DirectionEnum::RECHTS;
    }

    // Correct depending on the action
    switch (Handlung) {
        case GEGNER::STEHEN: {
            // Hurrican hit near or by a projectile?
            // Then fly away.
            //
            if ((PlayerAbstandHoriz() < 240 && pAim->ypos > yPos) || DamageTaken > 0)
                Handlung = GEGNER::LAUFEN;
        } break;

        case GEGNER::LAUFEN:  // Wait until the player gets close enough
        {
            AnimSpeed = 0.5f;
            AnimEnde = 14;
            AnimStart = 0;
            Value1 = static_cast<int>(pAim->xpos) + GetRandom(80) - 30;   // Pick a random destination toward the player
            Value2 = static_cast<int>(pAim->ypos) - 50 + GetRandom(100);  // with a small random offset
            Handlung = GEGNER::VERFOLGEN;
        } break;

        case GEGNER::VERFOLGEN:  // Mosquitoes chasing the player
        {
            // Point left
            if (Value1 < xPos) {
                if (!(blockl & BLOCKWERT_WAND)) {
                    xAcc = -3.0;
                    BlickRichtung = DirectionEnum::LINKS;
                }
            }

            // Point right
            if (Value1 > xPos) {
                if (!(blockr & BLOCKWERT_WAND)) {
                    xAcc = 3.0;
                    BlickRichtung = DirectionEnum::RECHTS;
                }
            }

            // Point above
            if (Value2 < yPos) {
                if (!(blocko & BLOCKWERT_WAND))
                    yAcc = -3.0;
                else
                    ySpeed = 20;
            }

            // Point below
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

            int dx = abs(static_cast<int>(xPos - Value1));
            int dy = abs(static_cast<int>(yPos - Value2));

            // Point reached or distance too large? then set new goal
            //
            if (PlayerAbstand() > 300 || (dx * dx + dy * dy) < 20 * 20)
                Handlung = GEGNER::LAUFEN;

            // Come to the wall? Then also set a new goal
            //
            if (blockl & BLOCKWERT_WAND || blockr & BLOCKWERT_WAND || blocko & BLOCKWERT_WAND ||
                blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM) {
                Handlung = GEGNER::LAUFEN;
                AnimPhase = 0;
            }

            // Back on the ceiling?
            //
            static float DeckenCount = 0.0f;

            if (DeckenCount > 0.0f)
                DeckenCount -= Timer.sync(1.0f);

            if (DeckenCount <= 0.0f && blocko & BLOCKWERT_WAND) {
                DeckenCount = 10.0f;
                Handlung = GEGNER::STEHEN;
                AnimPhase = 15;
                AnimStart = 15;
                AnimEnde = 21;
                AnimSpeed = 0.75f;
                xSpeed = 0.0f;
                ySpeed = 0.0f;
                xAcc = 0.0f;
                yAcc = 0.0f;
            }
        } break;
    }

    // Touching the player?
    TestDamagePlayers(Timer.sync(4.0f));
}

// --------------------------------------------------------------------------------------
// Bat Explodes
// --------------------------------------------------------------------------------------

void GegnerFledermaus::GegnerExplode() {
    for (int i = 0; i < 100; i++)
        PartikelSystem.PushPartikel(xPos + 10.0f + static_cast<float>(GetRandom(35)),
                                    yPos + 10.0f + static_cast<float>(GetRandom(25)), FUNKE);

    PartikelSystem.PushPartikel(xPos - 5.0f, yPos - 5.0f, EXPLOSION_MEDIUM2);

    SoundManager.PlayWave(100, 128, 8000 + SDL_rand(4000), SOUND::EXPLOSION1);

    Player[0].Score += 100;
}
