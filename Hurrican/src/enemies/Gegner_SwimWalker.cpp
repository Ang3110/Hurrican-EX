// --------------------------------------------------------------------------------------
// The Floating Walker
//
// Swimming in the water and ballooning torpedoes on the hurri
// --------------------------------------------------------------------------------------

#include "Gegner_SwimWalker.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSwimWalker::GegnerSwimWalker(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 25;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    xSpeed = 7.0f;
    ySpeed = 0.0f;
    yAcc = 2.0f;
    AnimSpeed = 1.5f;
    AnimEnde = 10;
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSwimWalker::DoKI() {
    SimpleAnimation();

    // Reverse direction on a wall collision
    if (BlickRichtung == DirectionEnum::LINKS)
        if (blockl & BLOCKWERT_WAND || blockl & BLOCKWERT_GEGNERWAND) {
            BlickRichtung = DirectionEnum::RECHTS;
            xSpeed = 7.0f;
        }

    if (BlickRichtung == DirectionEnum::RECHTS)
        if (blockr & BLOCKWERT_WAND || blockr & BLOCKWERT_GEGNERWAND) {
            BlickRichtung = DirectionEnum::LINKS;
            xSpeed = -7.0f;
        }

    // Swimming up and down
    if (ySpeed > 9.0f)
        yAcc = -2.0f;
    if (ySpeed < -9.0f)
        yAcc = 2.0f;

    // Update the current action
    switch (Handlung) {
        case GEGNER::LAUFEN:  // Run normally and shoot every now and then
        {
            // Shooting at a certain minimum distance
            if (PlayerAbstand() <= 250 && GetRandom(200) == 0 &&
                ((BlickRichtung == DirectionEnum::LINKS && pAim->xpos + 45 <= xPos) ||
                 (BlickRichtung == DirectionEnum::RECHTS && pAim->xpos - 45 >= xPos))) {
                SoundManager.PlayWave(100, 128, 11025, SOUND::ROCKET);

                if (BlickRichtung == DirectionEnum::LINKS)
                    Projectiles.PushProjectile(xPos - 25.0f, yPos + 10.0f, TORPEDO, pAim);
                else
                    Projectiles.PushProjectile(xPos + 55.0f, yPos + 10.0f, TORPEDO, pAim);

                Handlung = GEGNER::SCHIESSEN;
            }
        } break;

        case GEGNER::SCHIESSEN: {
            if (AnimPhase > AnimEnde - 2)
                Handlung = GEGNER::LAUFEN;
        } break;

        default:
            break;
    }  // switch

    // Test whether the player has touched the walker
    TestDamagePlayers(Timer.sync(4.0f));
}

// --------------------------------------------------------------------------------------
// Explode
// --------------------------------------------------------------------------------------

void GegnerSwimWalker::GegnerExplode() {
    // Bubbers
    PartikelSystem.PushPartikel(xPos + static_cast<float>(GetRandom(20)),
                                yPos + static_cast<float>(GetRandom(20)), EXPLOSION_MEDIUM3);

    PartikelSystem.PushPartikel(xPos, yPos, EXPLOSION_MEDIUM2);

    for (int i = 0; i < 30; i++) {
        PartikelSystem.PushPartikel(xPos - 10.0f + static_cast<float>(GetRandom(85)),
                                    yPos - 10.0f + static_cast<float>(GetRandom(65)), BUBBLE);
    }

    SoundManager.PlayWave(100, 128, 11025 + SDL_rand(2000), SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 100;
}
