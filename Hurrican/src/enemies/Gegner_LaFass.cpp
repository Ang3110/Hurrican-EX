// --------------------------------------------------------------------------------------
// The barrel
//
// Gondola back and forth, and lets the player shoot
// --------------------------------------------------------------------------------------

#include "Gegner_LaFass.hpp"
#include "stdafx.hpp"

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerLaFass::GegnerLaFass(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::INIT;
    Energy = 1.0f;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    AnimPhase = GetRandom(15);
    AnimSpeed = 1.2f;
    AnimEnde = 16;
    Active = true;
    TestBlock = true;

    xSpeed = static_cast<float>(Value1);
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerLaFass::DoKI() {
    SimpleAnimation();
    BlickRichtung = DirectionEnum::LINKS;

    switch (Handlung) {
        case GEGNER::LAUFEN: {
            if ((blockl & BLOCKWERT_WAND) || (blockr & BLOCKWERT_WAND)) {
                Energy = 0.0f;
                Value2 = 99;
            }

        } break;

        case GEGNER::INIT:
            Handlung = GEGNER::LAUFEN;
            break;
    }
}

// --------------------------------------------------------------------------------------
// LaFass Explodes (Not)
// --------------------------------------------------------------------------------------

void GegnerLaFass::GegnerExplode() {
    // was shot down? then barrel dropped
    //
    if (Value2 != 99) {
        WinkelUebergabe = xSpeed;

        // Chain parts
        PartikelSystem.PushPartikel(xPos, yPos + 78.0f, KETTENTEILE);
        PartikelSystem.PushPartikel(xPos + 39.0f, yPos + 78.0f, KETTENTEILE2);
        PartikelSystem.PushPartikel(xPos + 16.0f, yPos + 43.0f, KETTENTEILE3);

        for (int i = 0; i < 3; i++)
            PartikelSystem.PushPartikel(xPos + 33.0f,
                                        yPos + static_cast<float>(i * 18), KETTENTEILE4);

        // Barrel
        Projectiles.PushProjectile(xPos + 7.0f, yPos + 90.0f, LAFASSSHOT);
    }
}
