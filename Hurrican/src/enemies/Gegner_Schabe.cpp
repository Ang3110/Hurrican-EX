// --------------------------------------------------------------------------------------
// The cockroach
//
// Crab on all the walls
// --------------------------------------------------------------------------------------

#include "Gegner_Schabe.hpp"
#include "stdafx.hpp"

constexpr float SPEED = 5.0f;

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

GegnerSchabe::GegnerSchabe(int Wert1, int Wert2, bool Light) {
    Handlung = GEGNER::LAUFEN;
    Energy = 10;
    Value1 = Wert1;
    Value2 = Wert2;
    ChangeLight = Light;
    Destroyable = true;
    AnimSpeed = 0.5f;
    AnimEnde = 10;
    ySpeed = 0.0f;
    winkel = 0.0f;
    TestBlock = false;
    OwnDraw = true;
    ShotDelay = 5.0f + GetRandom(5);

    if (Value1 != 0) {
        xSpeed = -SPEED;
        mirror = true;
    } else {
        xSpeed = SPEED;
        mirror = false;
    }
}

// --------------------------------------------------------------------------------------
// Movement logic
// --------------------------------------------------------------------------------------

void GegnerSchabe::DoKI() {
    // Fire
    if (PlayerAbstand() < 600)
        ShotDelay -= Timer.sync(1.0f);

    if (ShotDelay < 0.0f) {
        ShotDelay = 8.0f + (4.0f - Skill) * 2;

        SoundManager.PlayWave(50, 128, 10000 + SDL_rand(4000), SOUND::CANON);
        Projectiles.PushProjectile(xPos + 5.0f, yPos + 5.0f, SUCHSCHUSS);
    }

    // Animate
    //
    SimpleAnimation();

    // Crawling on the wall

    int xl = static_cast<int>(xPos + 10.0f) / TILESIZE_X;
    int yl = static_cast<int>(yPos + 10.0f) / TILESIZE_X;

    // The cockroach runs to the left
    if (xSpeed < 0.0f) {
        // ....
        // .o..
        // ..xx
        // ..xx

        if (!(TileEngine.TileAt(xl - 0, yl + 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND) &&
            (TileEngine.TileAt(xl + 1, yl + 1).Block & BLOCKWERT_WAND)) {
            xSpeed = 0.0f;
            ySpeed = SPEED;

            xPos = static_cast<float>(xl) * 20.0f;
            yPos = static_cast<float>(yl) * 20.0f;
        }

        // ..xx
        // ..xx
        // .o..
        // ....

        if (!(TileEngine.TileAt(xl - 0, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl - 1).Block & BLOCKWERT_WAND) &&
            (TileEngine.TileAt(xl + 1, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl + 1).Block & BLOCKWERT_WAND)) {
            xSpeed = 0.0f;
            ySpeed = -SPEED;

            xPos = static_cast<float>(xl) * 20.0f;
            yPos = static_cast<float>(yl) * 20.0f;
        }
    }

    // The cockroach runs to the right
    if (xSpeed > 0.0f) {
        // ....
        // ..o.
        // xx..
        // xx..

        if (!(TileEngine.TileAt(xl + 0, yl + 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl - 1).Block & BLOCKWERT_WAND) &&
            (TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl + 1).Block & BLOCKWERT_WAND)) {
            xSpeed = 0.0f;
            ySpeed = SPEED;

            xPos = static_cast<float>(xl) * 20.0f;
            yPos = static_cast<float>(yl) * 20.0f;
        }

        // xx..
        // xx..
        // ..o.
        // ....

        if (!(TileEngine.TileAt(xl + 0, yl - 1).Block & BLOCKWERT_WAND) &&
            (TileEngine.TileAt(xl - 1, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl + 1).Block & BLOCKWERT_WAND)) {
            xSpeed = 0.0f;
            ySpeed = -SPEED;

            xPos = static_cast<float>(xl) * 20.0f;
            yPos = static_cast<float>(yl) * 20.0f;
        }
    }

    // The cockroach runs up
    if (ySpeed < 0.0f) {
        // ....
        // .o..
        // ..xx
        // ..xx

        if (!(TileEngine.TileAt(xl + 1, yl + 0).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl - 1).Block & BLOCKWERT_WAND) &&
            (TileEngine.TileAt(xl + 1, yl + 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl - 1).Block & BLOCKWERT_WAND)) {
            xSpeed = SPEED;
            ySpeed = 0.0f;

            xPos = static_cast<float>(xl) * 20.0f;
            yPos = static_cast<float>(yl) * 20.0f;
        }

        // ....
        // ..o.
        // xx..
        // xx..

        if (!(TileEngine.TileAt(xl - 1, yl + 0).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl - 1).Block & BLOCKWERT_WAND) &&
            (TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl + 1).Block & BLOCKWERT_WAND)) {
            xSpeed = -SPEED;
            ySpeed = 0.0f;

            xPos = static_cast<float>(xl) * 20.0f;
            yPos = static_cast<float>(yl) * 20.0f;
        }
    }

    // The cockroach runs down
    if (ySpeed > 0.0f) {
        // ..xx
        // ..xx
        // .o..
        // ....

        if (!(TileEngine.TileAt(xl + 1, yl + 0).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl - 1).Block & BLOCKWERT_WAND) &&
            (TileEngine.TileAt(xl + 1, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl + 1).Block & BLOCKWERT_WAND)) {
            xSpeed = SPEED;
            ySpeed = 0.0f;

            xPos = static_cast<float>(xl) * 20.0f;
            yPos = static_cast<float>(yl) * 20.0f;
        }

        // xx..
        // xx..
        // ..o.
        // ....

        if (!(TileEngine.TileAt(xl - 1, yl + 0).Block & BLOCKWERT_WAND) &&
            (TileEngine.TileAt(xl - 1, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl - 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND) &&
            !(TileEngine.TileAt(xl + 1, yl + 1).Block & BLOCKWERT_WAND)) {
            xSpeed = -SPEED;
            ySpeed = 0.0f;

            xPos = static_cast<float>(xl) * 20.0f;
            yPos = static_cast<float>(yl) * 20.0f;
        }
    }

    //
    //----- Bumped into the wall?
    //
    if ((xSpeed < 0.0f && TileEngine.TileAt(xl - 1, yl - 0).Block & BLOCKWERT_WAND) ||

        (xSpeed > 0.0f && TileEngine.TileAt(xl + 1, yl - 0).Block & BLOCKWERT_WAND)) {
        xSpeed = 0.0f;

        xPos = static_cast<float>(xl) * 20.0f;
        yPos = static_cast<float>(yl) * 20.0f;

        if (TileEngine.TileAt(xl - 0, yl - 1).Block & BLOCKWERT_WAND)
            ySpeed = SPEED;
        else
            ySpeed = -SPEED;
    }

    //
    //----- Bumped to the ceiling/floor?
    //
    else if ((ySpeed > 0.0f && TileEngine.TileAt(xl + 0, yl + 1).Block & BLOCKWERT_WAND) ||

             (ySpeed < 0.0f && TileEngine.TileAt(xl + 0, yl - 1).Block & BLOCKWERT_WAND)) {
        ySpeed = 0.0f;

        xPos = static_cast<float>(xl) * 20.0f;
        yPos = static_cast<float>(yl) * 20.0f;

        if (TileEngine.TileAt(xl - 1, yl - 0).Block & BLOCKWERT_WAND)
            xSpeed = SPEED;
        else
            xSpeed = -SPEED;
    }

    //
    //----- Find out direction of rotation
    //
    if (ySpeed < 0.0f) {
        winkel = 90.0f;

        if (TileEngine.TileAt(xl - 1, yl - 1).Block & BLOCKWERT_WAND ||
            TileEngine.TileAt(xl - 1, yl - 0).Block & BLOCKWERT_WAND ||
            TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND)
            mirror = true;
        else
            mirror = false;

        // Turn around?
        if (TileEngine.TileAt(xl - 0, yl - 1).Block & BLOCKWERT_WENDEPUNKT)
            ySpeed = SPEED;
    }

    else if (ySpeed > 0.0f) {
        winkel = 270.0f;

        if (TileEngine.TileAt(xl - 1, yl - 1).Block & BLOCKWERT_WAND ||
            TileEngine.TileAt(xl - 1, yl - 0).Block & BLOCKWERT_WAND ||
            TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND)
            mirror = false;
        else
            mirror = true;

        // Turn around?
        if (TileEngine.TileAt(xl - 0, yl + 1).Block & BLOCKWERT_WENDEPUNKT)
            ySpeed = -SPEED;
    }

    if (xSpeed > 0.0f) {
        if (TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND ||
            TileEngine.TileAt(xl + 0, yl + 1).Block & BLOCKWERT_WAND ||
            TileEngine.TileAt(xl + 1, yl + 1).Block & BLOCKWERT_WAND) {
            winkel = 0.0f;
            mirror = false;
        } else {
            winkel = 180.0f;
            mirror = true;
        }

        // Turn around?
        if (TileEngine.TileAt(xl + 1, yl + 0).Block & BLOCKWERT_WENDEPUNKT)
            xSpeed = -SPEED;
    } else if (xSpeed < 0.0f) {
        if (TileEngine.TileAt(xl - 1, yl + 1).Block & BLOCKWERT_WAND ||
            TileEngine.TileAt(xl + 0, yl + 1).Block & BLOCKWERT_WAND ||
            TileEngine.TileAt(xl + 1, yl + 1).Block & BLOCKWERT_WAND) {
            winkel = 0.0f;
            mirror = true;
        } else {
            winkel = 180.0f;
            mirror = false;
        }

        // Turn around?
        if (TileEngine.TileAt(xl - 1, yl + 0).Block & BLOCKWERT_WENDEPUNKT)
            xSpeed = SPEED;
    }

    TestDamagePlayers(Timer.sync(2.0f));
}

// --------------------------------------------------------------------------------------
// Custom rendering
// --------------------------------------------------------------------------------------

void GegnerSchabe::DoDraw() {
    pGegnerGrafix[GegnerArt]->RenderSpriteRotated(xPos - TileEngine.XOffset,
                                                  yPos - TileEngine.YOffset, winkel, AnimPhase,
                                                  0xFFFFFFFF, mirror);
}

// --------------------------------------------------------------------------------------
// Cockroach Explodes
// --------------------------------------------------------------------------------------

void GegnerSchabe::GegnerExplode() {
    // Explosion
    for (int i = 0; i < 2; i++) {
        PartikelSystem.PushPartikel(xPos - 20.0f + static_cast<float>(GetRandom(10)),
                                    yPos - 20.0f + static_cast<float>(GetRandom(10)), EXPLOSION_MEDIUM2);

        PartikelSystem.PushPartikel(xPos + 5.0f + static_cast<float>(GetRandom(10)),
                                    yPos + 5.0f + static_cast<float>(GetRandom(10)), FUNKE);

        PartikelSystem.PushPartikel(xPos + 5.0f + static_cast<float>(GetRandom(10)),
                                    yPos + 5.0f + static_cast<float>(GetRandom(10)), SPIDERSPLITTER);
    }

    SoundManager.PlayWave(100, 128, -SDL_rand(2000) + 13000, SOUND::EXPLOSION1);  // Play the sound

    Player[0].Score += 10;
}
