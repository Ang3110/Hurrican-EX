// File : Partikelsystem.cpp

// --------------------------------------------------------------------------------------
//
// Particle system for Hurrican's for sparks, clouds of smoke, cartridge cases, etc.
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------

#include "Partikelsystem.hpp"
#include "Console.hpp"
#include "DX8Font.hpp"
#include "DX8Graphics.hpp"
#include "DX8Sound.hpp"
#include "Gameplay.hpp"
#include "Globals.hpp"
#include "Logdatei.hpp"
#include "Player.hpp"
#include "Projectiles.hpp"
#include "Tileengine.hpp"
#include "Timer.hpp"

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

enum class DrawModeEnum {
  NORMAL,
  ROTATED
};

// --------------------------------------------------------------------------------------
// External variables
// --------------------------------------------------------------------------------------

extern Logdatei Protokoll;
extern DirectGraphicsFont *pFont;
extern PartikelsystemClass PartikelSystem;
extern TileEngineClass TileEngine;
extern ProjectileListClass Projectiles;
extern ConsoleClass Console;
extern LPDIRECT3DDEVICE8 lpD3DDevice;  // Direct3D Device Object

// --------------------------------------------------------------------------------------
// Variables
// --------------------------------------------------------------------------------------

DirectGraphicsSprite PartikelGrafix[MAX_PARTIKELGFX];  // Graphs of the Particles
RECT_struct PartikelRect[MAX_PARTIKELGFX];             // Rectangles for Level Collision
DrawModeEnum DrawMode;                                 // Normal or Rotated Particles?

// --------------------------------------------------------------------------------------
// Particulate class functions
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Constructor
// --------------------------------------------------------------------------------------

// DKS - Moved construction duties into CreatePartikel(), since all partikels are
//      created there anyway and constructor was doing unnecessary work.
//      NOTE: The primary reason construction has been eliminated is to support the new
//      pooled memory manager (see DataStructures.h), which stores an array of
//      pre-constructed objects from which it assigns new ones.
#if 0
PartikelClass::PartikelClass()
{
    // Set particulate values to zero (for safety)
    red = green = blue = 255;
    AnimCount = 0.0f;
    xPos	= 0.0f;
    yPos	= 0.0f;
    xPosOld = 0.0f;
    yPosOld = 0.0f;
    xSpeed	= 0.0f;
    ySpeed	= 0.0f;
    xAcc	= 0.0f;
    yAcc	= 0.0f;
    OwnDraw				= false;
    Rotate				= false;
    Rot					= 0.0f;
    RemoveWhenOffScreen = true;
    m_pParent = nullptr;

    (rand()%2 == 0) ? (RotDir = 1) : (RotDir = -1);
}
#endif  // 0

// --------------------------------------------------------------------------------------
// Create particles of type "Art"
// --------------------------------------------------------------------------------------

void PartikelClass::CreatePartikel(float x, float y, int Art, PlayerClass *pParent) {
// display light particles only in the glow mode, i.e., in the non-glow mode immediately disengage as soon
// as such a particle is to be generated
//
// DKS - Moved this check to PushPartikel() to fix potential memory leak there:
//      (CreatePartikel() function now has void return type, not bool)
#if 0
    if (options_Detail < DETAIL_HIGH &&
            (Art == GRENADEFLARE ||
             Art == SHOTFLARE    ||
             Art == SHOTFLARE2   ||
             Art == EXPLOSIONFLARE))
        return false;
#endif  // 0

    // DKS - Added initializer for colors to their most commonly-set values,
    //      (code de-duplication in rest of function)
    red = green = blue = alpha = 255;

    // DKS - Added initializer for lebensdauer to its most commonly-set value,
    //      (code de-duplication in rest of function)
    Lebensdauer = 255.0f;

    // DKS - Moved parts of class constructor that weren't redundant here, and made
    //      class constructor empty, since all particles are created through this
    //      function anyway:
    xSpeed = 0.0f;
    ySpeed = 0.0f;
    xAcc = 0.0f;
    yAcc = 0.0f;
    OwnDraw = false;
    Rotate = false;
    Rot = 0.0f;
    RemoveWhenOffScreen = true;
    RotDir = (GetRandom(2) == 0) ? 1 : -1;

    m_pParent = pParent;
    xPos = x;
    yPos = y;
    xPosOld = x;
    yPosOld = y;
    PartikelArt = Art;
    AnimPhase = 0;
    AnimCount = 0.0f;
    AnimEnde = 0;  // Standardly starting from a non-animated particle
    AnimSpeed = 0.0f;
    BounceWalls = false;

    // Two case instructions, once for non-additive and once for additive particles
    // This will hopefully be twice as fast on average ;
    if (Art < ADDITIV_GRENZE)
        switch (Art) {
            case BULLET:  // Empty cartridge case
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(40) + 20) / 5) *
                          static_cast<float>(Direction::asInt(Direction::invert(m_pParent->Blickrichtung)));
                ySpeed = -static_cast<float>(GetRandom(40) + 20) / 5;
                xAcc = 0.0f;
                yAcc = 5.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = false;
                // DKS - This was commented out in original source:
                // AnimEnde	= 8;
                AnimSpeed = 0.0f;

                Rotate = true;

            } break;

            case BULLET_SKELETOR:  // Empty cartridge case from the skeletor
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(40) - 20) / 3);
                ySpeed = -static_cast<float>(GetRandom(8) + 14);
                xAcc = 0.0f;
                yAcc = 10.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = true;
                AnimSpeed = 0.0f;

                Rotate = true;

            } break;

            case GLASSPLITTER: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(40) - 20)) / 2;
                ySpeed = -static_cast<float>(GetRandom(10) + 20) / 2;
                xAcc = 0.0f;
                yAcc = 5.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = true;
                AnimPhase = GetRandom(20);

                Rotate = true;
            } break;

            case EXPLOSION_MEDIUM:  // Medium-sized explosion
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 192;
                AnimEnde = 19;
                AnimSpeed = (GetRandom(6) + 3) / 20.0f;

                PartikelSystem.PushPartikel(x - 30, y - 30, EXPLOSIONFLARE);

                Rotate = true;

                if (GetRandom(2) == 0)
                    PartikelArt = EXPLOSION_MEDIUM2_ADD;

            } break;

            case EXPLOSION_MEDIUM2:  // Medium-sized explosion No. 2
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 192;
                AnimEnde = 19;
                AnimSpeed = (GetRandom(6) + 3) / 20.0f;

                PartikelSystem.PushPartikel(x - 30, y - 30, EXPLOSIONFLARE);

                Rotate = true;

                if (GetRandom(2) == 0)
                    PartikelArt = EXPLOSION_MEDIUM2_ADD;

            } break;

            case EXPLOSION_MEDIUM3:  // Medium-sized explosion No. 2
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 192;
                AnimEnde = 19;
                AnimSpeed = (GetRandom(6) + 3) / 20.0f;

                PartikelSystem.PushPartikel(x - 30, y - 30, EXPLOSIONFLARE);

                if (GetRandom(2) == 0)
                    PartikelArt = EXPLOSION_MEDIUM3_ADD;

                Rotate = true;

            } break;

            case EXPLOSION_GIGA:  // Huge large explosion
            {
                x -= 10;
                y -= 10;
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 192;
                AnimEnde = 19;
                AnimSpeed = (GetRandom(2) + 5) / 10.0f;

                PartikelSystem.PushPartikel(x + 30, y + 30, EXPLOSIONFLARE);

                for (int i = 0; i < 20; i++) {
                    PartikelSystem.PushPartikel(x + 60 + GetRandom(40), y + 60 + GetRandom(40), FUNKE);
                    PartikelSystem.PushPartikel(x + 60 + GetRandom(40), y + 60 + GetRandom(40), LONGFUNKE);
                }

            } break;

            case EXPLOSION_GREEN:  // Green explosion
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 192;
                // DKS - This sprite actually has 25 frames, so increased this to 24:
                // AnimEnde	= 22;
                AnimEnde = 24;
                AnimSpeed = (GetRandom(10) + 5) / 15.0f;

            } break;

            case EXPLOSION_ALIEN:  // Lilane Alien Explosion
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 224;
                // DKS - This sprite actually has 25 frames, so increased this to 24:
                // AnimEnde	= 22;
                AnimEnde = 24;
                AnimSpeed = (GetRandom(5) + 10) / 80.0f;

                PartikelSystem.PushPartikel(x - 30, y - 30, EXPLOSIONFLARE);

            } break;

            case EXPLOSION_BIG:  // Large explosion
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 224;
                AnimEnde = 19;
                AnimSpeed = (GetRandom(5) + 10) / 30.0f;
                PartikelSystem.PushPartikel(x + 32, y + 32, EXPLOSION_KRINGEL);

                if (options_Detail >= DETAIL_MAXIMUM)
                    for (int i = 0; i < 10; i++)
                        PartikelSystem.PushPartikel(x + 32, y + 32, SMOKEBIG2);

                PartikelSystem.PushPartikel(x - 10, y - 10, EXPLOSIONFLARE);
            } break;

            case EXPLOSION_GIANT:  // Giant Explosion
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 192;
                AnimEnde = 15;
                AnimSpeed = (GetRandom(5) + 10) / 15.0f;

            } break;

            case BLUE_EXPLOSION:  // Small blue explosion
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 224;
                // DKS - Changed value to 11 ( it has 12 frames of animation)
                //      This was glitching after switching to using the sprites' itsPreCalcedRects[]
                // AnimEnde	= 12;
                AnimEnde = 11;
                AnimSpeed = (GetRandom(10) + 5) / 15.0f;

            } break;

            case SPLITTER:  // Small animated splitter
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 200;
                AnimEnde = 15;
                AnimSpeed = 0.3f;
                xSpeed = (static_cast<float>(GetRandom(160) - 80) / 4);
                ySpeed = -((GetRandom(20) + 50) / 2.0f);
                yAcc = 3.0f;
                BounceWalls = true;

            } break;

            case PIRANHATEILE:   // Scraps of a Broken Piranha
            case PIRANHATEILE2:  // Scraps of a broken giant piranha
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                // Lebensdauer = 255;      //DKS - now redundant
                AnimPhase = GetRandom(5);
                if (GetRandom(2) == 0) {
                    xSpeed = -(static_cast<float>(GetRandom(20) + 4) / 5);
                    xAcc = 0.1f;
                } else {
                    xSpeed = (static_cast<float>(GetRandom(20) + 4) / 5);
                    xAcc = -0.1f;
                }

                yAcc = -static_cast<float>(GetRandom(10) + 20) / 100;

            } break;

            case PIRANHABLUT:  // Blood of a Broken Piranha
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 192;

                Lebensdauer = 192;
                AnimEnde = 3;
                AnimSpeed = 2.0f;
                ySpeed = -static_cast<float>(GetRandom(10) + 20) / 20;
                Rotate = true;
            } break;

            case MADEBLUT:  // Blood of the maggot
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 192;

                Lebensdauer = 128;
                AnimEnde = 3;
                AnimSpeed = 1.0f;
            } break;

            case SPAWNDROP:  // Water drops spewed out by the spawner
            {
                red = 230;
                green = 240;
                blue = 255;
                alpha = 128;

                Lebensdauer = 128;
                ySpeed = static_cast<float>(GetRandom(10)) + 5;
                yAcc = 4.0f;
                RemoveWhenOffScreen = false;
            } break;

            case BLATT:  // Leaves of broken plant
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                // Lebensdauer = 255;      //DKS - now redundant
                ySpeed = -static_cast<float>((GetRandom(40)) + 25) / 3.0f;
                yAcc = 5.0f;
                xSpeed = static_cast<float>((GetRandom(40)) - 20) / 2.0f;

                Rotate = true;

                AnimPhase = GetRandom(2);

            } break;

            case BLATT2:  // Leaf from the Spawner
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                // Lebensdauer = 255;      //DKS - now redundant
                ySpeed = -static_cast<float>((GetRandom(20)) - 10) / 10.0f;
                yAcc = -static_cast<float>((GetRandom(20)) - 10) / 20.0f;
                xSpeed = -static_cast<float>(GetRandom(50) + 30);

                if (WinkelUebergabe != 0.0f)
                    xSpeed *= -1;

                Rotate = true;

                AnimPhase = GetRandom(2);

            } break;

            case NESTLUFT:  // Wasp nest after shooting
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                // Lebensdauer = 255;      //DKS - now redundant
                yAcc = 5.0f;
                xSpeed = static_cast<float>((GetRandom(40)) - 20) / 2.0f;
                ySpeed = -static_cast<float>((GetRandom(10)) + 20);
                AnimSpeed = 1.5f;

                BounceWalls = true;
                Rotate = true;

                RotDir = 2.0f;

            } break;

            case FOG:  // Fog in the air
            {
                red = 64;
                green = 255;
                blue = 80;
                alpha = 0;

                xSpeed = static_cast<float>(GetRandom(30) + 10) / 50.0f;
                ySpeed = -3.0f * (AnimPhase + 1);

                if (GetRandom(2) == 0)
                    xSpeed *= -1.0f;

                // Lebensdauer = 255;      //DKS - now redundant
                AnimPhase = GetRandom(2);

                RemoveWhenOffScreen = false;
                AnimCount = 0.0f;
            } break;

            case HALSWIRBEL:  // Cervical vertebrae of the MetalHead Boss
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 0;
                xSpeed = static_cast<float>(GetRandom(20) + 20) / 2.0f;
                ySpeed = -static_cast<float>(GetRandom(20) + 30);
                yAcc = 5.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                AnimCount = static_cast<float>(GetRandom(100));
                OwnDraw = true;
            } break;

            case KAPUTTETURBINE:  // Broken Turbine of MetalHead Boss
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 0;
                xSpeed = 18.0f;
                ySpeed = -30.0f;
                yAcc = 5.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                AnimCount = 0.0f;
                OwnDraw = true;
            } break;

            case ROCKSPLITTER:  // Splitter of a boulder
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 4);
                ySpeed = -static_cast<float>(GetRandom(30) + 15) / 4;
                xAcc = 0.0f;
                yAcc = 2.8f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = true;
                AnimEnde = 7;
                AnimSpeed = (GetRandom(10) + 5) / 12.0f;
            } break;

            case ROCKSPLITTERSMALL:  // Small fragments of a boulder
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 4);
                ySpeed = -static_cast<float>(GetRandom(40) + 20) / 3;
                xAcc = 0.0f;
                yAcc = 2.8f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = true;
                AnimEnde = 7;
                AnimSpeed = (GetRandom(10) + 5) / 8.0f;
            } break;

            case ROCKSPLITTERSMALLBLUE:  // small fragments of a stalagtite
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 4);
                ySpeed = -static_cast<float>(GetRandom(40) + 20) / 3;
                xAcc = 0.0f;
                yAcc = 2.8f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = true;
                AnimEnde = 7;
                AnimSpeed = (GetRandom(10) + 5) / 8.0f;
            } break;

            case SPIDERSPLITTER:  // Sliver of spider
            case SPIDERSPLITTER2: {
                if (PartikelArt == SPIDERSPLITTER)
                    PartikelArt += GetRandom(2);
                int r = GetRandom(128) + 128;
                red = green = blue = r;
                alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 3.0f);
                ySpeed = -static_cast<float>(GetRandom(30) + 15) / 2.0f;
                xAcc = 0.0f;
                yAcc = 3.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = true;
                AnimEnde = 15;
                AnimSpeed = (GetRandom(10) + 5) / 12.0f;
            } break;

            case SPIDERGRENADE:  // Spider grenade
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = -14.0f;
                ySpeed = -15.0f;
                yAcc = 5.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = false;
                AnimEnde = 3;
                AnimSpeed = (GetRandom(10) + 5) / 12.0f;
            } break;

            case EVILSMOKE:  // Shadow of EvilHurrican left
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 128;

                Lebensdauer = 200;
                BounceWalls = false;
            } break;

            case EVILSMOKE2:  // Shadow of EvilHurrican on the right
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 128;

                Lebensdauer = 200;
                BounceWalls = false;
            } break;

            case STELZE:  // Steals of a stilt walker
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                // Lebensdauer = 255;      //DKS - now redundant
                xSpeed = (static_cast<float>(GetRandom(40) - 20) / 3.0f);
                ySpeed = -static_cast<float>(GetRandom(80) + 40) / 3.0f;
                yAcc = 5.0f;

                Rotate = true;
            } break;

            case STELZHEAD:  // Head of a stilt walker
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                // Lebensdauer = 255;      //DKS - now redundant
                xSpeed = (static_cast<float>(GetRandom(40) - 20) / 5.0f);
                ySpeed = -static_cast<float>(GetRandom(80) + 40) / 4.0f;
                yAcc = 4.0f;
                AnimCount = 1.0f;
            } break;

            case SMOKE:  // Smoke cloud
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                ySpeed = -static_cast<float>(GetRandom(10)) / 10.0f;
                yAcc = -0.1f;

                // Lebensdauer = 255;      //DKS - now redundant
                Rotate = true;
                Rot = static_cast<float>(GetRandom(360));

            } break;

            case SMOKE2:  // Smoke at eg lava balls
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 128;

                Lebensdauer = 80;
                xSpeed = (static_cast<float>(GetRandom(40) - 20) / 10.0f);
                ySpeed = -static_cast<float>(GetRandom(40) - 20) / 6.0f;

                // Graphics has changed from 20x20 to 24x24 pixels :P
                xPos -= 2;
                yPos -= 2;

                Rotate = true;

            } break;

            case SMOKE3:     // Rising steam
            case SMOKE3_RO:  // top right
            case SMOKE3_R:   // right
            case SMOKE3_RU:  // bottom right
            case SMOKE3_U:   // bottom
            case SMOKE3_LU:  // left-hand bottom
            case SMOKE3_L:   // left
            case SMOKE3_LO:  // top left
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 64;

                Lebensdauer = 128;

                switch (Art) {
                    case SMOKE3: {
                        xSpeed = (static_cast<float>(GetRandom(40) - 20) / 15.0f);
                        ySpeed = -static_cast<float>(GetRandom(10) + 20) / 2.0f;
                    } break;

                    case SMOKE3_RO:  // top right
                    {
                        xSpeed = static_cast<float>(GetRandom(10) + 20) / 3.0f;
                        ySpeed = -xSpeed - (static_cast<float>(GetRandom(40) - 20) / 15.0f);
                    } break;

                    case SMOKE3_R:  // right
                    {
                        xSpeed = static_cast<float>(GetRandom(10) + 20) / 2.0f;
                        ySpeed = -(static_cast<float>(GetRandom(40) - 20) / 15.0f);
                    } break;

                    case SMOKE3_RU:  // top right
                    {
                        xSpeed = static_cast<float>(GetRandom(10) + 20) / 3.0f;
                        ySpeed = xSpeed - (static_cast<float>(GetRandom(40) - 20) / 15.0f);
                    } break;

                    case SMOKE3_U:  // bottom
                    {
                        xSpeed = (static_cast<float>(GetRandom(40) - 20) / 15.0f);
                        ySpeed = static_cast<float>(GetRandom(10) + 20) / 2.0f;
                    } break;

                    case SMOKE3_LU:  // top left
                    {
                        xSpeed = -static_cast<float>(GetRandom(10) + 20) / 3.0f;
                        ySpeed = -xSpeed - (static_cast<float>(GetRandom(40) - 20) / 15.0f);
                    } break;

                    case SMOKE3_L:  // left
                    {
                        xSpeed = -static_cast<float>(GetRandom(10) + 20) / 2.0f;
                        ySpeed = -(static_cast<float>(GetRandom(40) - 20) / 15.0f);
                    } break;

                    case SMOKE3_LO:  // top left
                    {
                        xSpeed = -static_cast<float>(GetRandom(10) + 20) / 3.0f;
                        ySpeed = xSpeed - (static_cast<float>(GetRandom(40) - 20) / 15.0f);
                    } break;
                }

                PartikelArt = SMOKE3;
                RemoveWhenOffScreen = false;
                Rotate = true;

            } break;

            case SMOKEBIG_OUTTRO:  // Giant smoke cloud
            {
                red = 128;
                green = 128;
                blue = 128;
                alpha = 255;

                Lebensdauer = 90;
                xSpeed = (static_cast<float>(GetRandom(40) - 20) / 6.0f);
                ySpeed = -static_cast<float>(GetRandom(10) + 10) / 5.0f;

                AnimPhase = GetRandom(4);
                Rotate = true;

            } break;

            case SMOKEBIG:  // Giant smoke cloud
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 140;

                Lebensdauer = 140;
                xSpeed = (static_cast<float>(GetRandom(40) - 20) / 10.0f);
                ySpeed = -static_cast<float>(GetRandom(20) + 10) / 10.0f;

                AnimPhase = GetRandom(4);
                Rotate = true;

            } break;

            case SMOKEBIG2:  // Giant smoke cloud
            {
                red = 128;
                green = 128;
                blue = 128;
                alpha = 200;

                Lebensdauer = 200;
                xSpeed = static_cast<float>(GetRandom(6) - 3) * 6.0f;
                ySpeed = static_cast<float>(GetRandom(10) - 5) * 2.0f;
                yAcc = -1.0f;

                AnimPhase = GetRandom(4);
                Rotate = true;

            } break;

            case FLOATSMOKE:  // Smoke of the small floating platform
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 144;
                xSpeed = static_cast<float>(GetRandom(40) - 20) / 40.0f;
                ySpeed = static_cast<float>(GetRandom(10) + 40) / 5.0f;
                Lebensdauer = static_cast<float>(180 + GetRandom(10));
                PartikelArt = ROCKETSMOKE;

            } break;

            case DUST: {
                if (GetRandom(2) == 0) {
                    red = 255;
                    green = 224;
                    blue = 128;
                    alpha = 255;
                    yAcc = -0.8f;
                } else {
                    red = 255;
                    green = 192;
                    blue = 64;
                    alpha = 255;
                    yAcc = 0.8f;
                }

                // Lebensdauer = 255;      //DKS - now redundant
                AnimPhase = GetRandom(3);

                xSpeed = -5.0f * (AnimPhase + 1);
            } break;

            case SCHROTT1: {
                // DKS - off-by-one error:
                // AnimEnde = 20;
                AnimEnde = 19;
                AnimSpeed = (GetRandom(10) + 10) / 20.0f;

                xSpeed = static_cast<float>(GetRandom(80) - 40) / 4.0f;
                ySpeed = -static_cast<float>(GetRandom(10) + 8);
                xAcc = 0.0f;
                yAcc = 3.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = true;

                if (GetRandom(2) == 0)
                    PartikelArt = SCHROTT2;
            } break;

            case SCHNEEFLOCKE:  // Snowflakes
            case SCHNEEFLOCKE_END: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 60;
                xSpeed = 0.0f;

                if (GetRandom(2) == 0)  // By chance to the left
                    xAcc = 0.2f;
                else  // or right
                    xAcc = -0.2f;

                AnimPhase = GetRandom(3);
                ySpeed = static_cast<float>(GetRandom(10) + 15) / 10.0f;
                ySpeed *= (AnimPhase + 1);

                if (PartikelArt == SCHNEEFLOCKE_END) {
                    xSpeed /= 2.0f;
                    ySpeed /= 2.0f;
                }

                Lebensdauer = 60;
                RemoveWhenOffScreen = false;
            } break;

            case BOULDER_SMALL:  // Small blue boulder
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = static_cast<float>(GetRandom(80) - 40) / 3.0f;
                ySpeed = -(static_cast<float>(GetRandom(80) - 20) / 3.0f);
                xAcc = 0.0f;
                yAcc = 5.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = true;
                // DKS - off-by-one error:
                // AnimEnde	= 15;
                AnimEnde = 14;
                AnimSpeed = static_cast<float>(GetRandom(10) + 5) / 20.0f;

            } break;

            case LAVAKRABBE_KOPF:  // Head of lava crab
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = static_cast<float>(GetRandom(80) - 40) / 3.0f;
                ySpeed = -(static_cast<float>(GetRandom(60) + 20) / 2.0f);
                xAcc = 0.0f;
                yAcc = 5.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = true;
                Rotate = true;
                Rot = static_cast<float>(GetRandom(360));

            } break;

            case LAVAKRABBE_BEIN:  // Leg of the lava crab
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = static_cast<float>(GetRandom(80) - 40) / 3.0f;
                ySpeed = -(static_cast<float>(GetRandom(60) + 20) / 2.0f);
                xAcc = 0.0f;
                yAcc = 5.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = true;
                Rotate = true;
                Rot = static_cast<float>(GetRandom(360));
                AnimPhase = 1;
                PartikelArt = LAVAKRABBE_KOPF;

            } break;

            case SPIDERPARTS:  // Spider-pieces on the assembly line
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
                AnimPhase = GetRandom(4);
                RemoveWhenOffScreen = false;

            } break;

            case KETTENTEILE: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
                AnimPhase = 0;

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 3.0f);
                ySpeed = -(static_cast<float>(GetRandom(30) + 10) / 2.0f);
                xAcc = 0.0f;
                yAcc = 5.0f;
                BounceWalls = true;
                Rotate = true;
                Rot = static_cast<float>(GetRandom(360));

            } break;

            case KETTENTEILE2: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
                AnimPhase = 1;

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 3.0f);
                ySpeed = -(static_cast<float>(GetRandom(30) + 10) / 2.0f);
                xAcc = 0.0f;
                yAcc = 5.0f;
                BounceWalls = true;
                Rotate = true;
                Rot = static_cast<float>(GetRandom(360));

                PartikelArt = KETTENTEILE;

            } break;

            case KETTENTEILE3: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
                AnimPhase = 2;

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 3.0f);
                ySpeed = -(static_cast<float>(GetRandom(30) + 10) / 2.0f);
                xAcc = 0.0f;
                yAcc = 5.0f;
                BounceWalls = true;
                Rotate = true;
                Rot = static_cast<float>(GetRandom(360));

                PartikelArt = KETTENTEILE;

            } break;

            case KETTENTEILE4: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 3.0f);
                ySpeed = -(static_cast<float>(GetRandom(30) + 10) / 2.0f);
                xAcc = 0.0f;
                yAcc = 5.0f;
                BounceWalls = true;
                Rotate = true;
                Rot = static_cast<float>(GetRandom(360));

            } break;

            case WASSER_SPRITZER:  // Water splash when the player hops out of the water
            {
                static int count = 0;

                if (count == 0) {
                    red = 255;
                    green = 255;
                    blue = 255;
                    count++;
                } else {
                    count = 0;
                    red = TileEngine.ColR3;
                    green = TileEngine.ColG3;
                    blue = TileEngine.ColB3;
                }

                if (GetRandom(2) == 0)
                    Lebensdauer = static_cast<float>(GetRandom(128) + 128);
                else
                    Lebensdauer = static_cast<float>(GetRandom(32) + 224);

                AnimSpeed = static_cast<float>(GetRandom(20) + 30);
                AnimCount = static_cast<float>(GetRandom(25) + 5) / 10.0f;

            } break;

            case WASSER_SPRITZER2:  // Water splash when the player hops into the water
            {
                static int count = 0;

                if (count == 0) {
                    red = 255;
                    green = 255;
                    blue = 255;
                    count++;
                } else {
                    count = 0;
                    red = TileEngine.ColR3;
                    green = TileEngine.ColG3;
                    blue = TileEngine.ColB3;
                }

                if (GetRandom(2) == 0)
                    Lebensdauer = static_cast<float>(GetRandom(128) + 128);
                else
                    Lebensdauer = static_cast<float>(GetRandom(32) + 224);

                AnimSpeed = static_cast<float>(GetRandom(15) + 25);
                AnimCount = static_cast<float>(GetRandom(25) + 5) / 8.0f;

            } break;

            case LAVA_SPRITZER:  // Lavasprayer when jumping out
            {
                if (GetRandom(3) == 0) {
                    red = 255;
                    green = 80;
                    blue = 32;
                    alpha = 255;
                } else {
                    red = 255;
                    green = 180;
                    blue = 64;
                    alpha = 255;
                }

                // Lebensdauer = 255;      //DKS - now redundant

                AnimSpeed = static_cast<float>(GetRandom(20) + 30);
                AnimCount = static_cast<float>(GetRandom(25) + 5) / 10.0f;

                PartikelArt = WASSER_SPRITZER;

            } break;

            case LAVA_SPRITZER2:  // Lavasprayer when hopped in
            {
                if (GetRandom(3) == 0) {
                    red = 255;
                    green = 80;
                    blue = 32;
                    alpha = 255;
                } else {
                    red = 255;
                    green = 180;
                    blue = 64;
                    alpha = 255;
                }

                // Lebensdauer = 255;      //DKS - now redundant

                AnimSpeed = static_cast<float>(GetRandom(15) + 25);
                AnimCount = static_cast<float>(GetRandom(25) + 5) / 8.0f;

                PartikelArt = WASSER_SPRITZER2;

            } break;

            case HURRITEILE_ARM1:
            case HURRITEILE_ARM2:
            case HURRITEILE_BEIN1:
            case HURRITEILE_BEIN2:
            case HURRITEILE_KOPF:
            case HURRITEILE_WAFFE:
            case HURRITEILE_TORSO: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                // Lebensdauer = 255;      //DKS - now redundant
                AnimPhase = PartikelArt - HURRITEILE_ARM1;
                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 4.0f);
                ySpeed = -15.0f * (AnimPhase + 2) / 6.0f;
                yAcc = 2.0f;
                BounceWalls = true;
                PartikelArt = HURRITEILE;

                Rotate = true;

            } break;

            // DKS - Player 2 sprite is blue, so I added separate particles and particle art for them
            //      that are colored blue, using some unused space between particles 86-100
            case HURRITEILE_P2_ARM1:
            case HURRITEILE_P2_ARM2:
            case HURRITEILE_P2_BEIN1:
            case HURRITEILE_P2_BEIN2:
            case HURRITEILE_P2_KOPF:
            case HURRITEILE_P2_WAFFE:
            case HURRITEILE_P2_TORSO: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                // Lebensdauer = 255;      //DKS - now redundant
                AnimPhase = PartikelArt - HURRITEILE_P2_ARM1;
                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 4.0f);
                ySpeed = -15.0f * (AnimPhase + 2) / 6.0f;
                yAcc = 2.0f;
                BounceWalls = true;
                PartikelArt = HURRITEILE_P2;

                Rotate = true;

            } break;

            case REGENTROPFEN:  // Raindrops
            {
                red = 220;
                green = 240;
                blue = 255;
                alpha = 192;
                xSpeed = -24.0f;
                ySpeed = 44.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                RemoveWhenOffScreen = false;
            } break;

            default:
                break;

        }  // switch < Additive limit

    else

        switch (Art) {
            case EVILROUNDSMOKE:  // Smoke of the All-Round Shot of Evil Hurrican
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(60) - 30) / 10.0f);
                ySpeed = (static_cast<float>(GetRandom(60) - 30) / 10.0f);

                Lebensdauer = 180;
                BounceWalls = false;
            } break;

            case BEAMSMOKE:  // Lightning beam smoke
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(20) - 10) / 20.0f);
                ySpeed = (static_cast<float>(GetRandom(20) - 10) / 20.0f);

                AnimCount = 30.0f;
                Lebensdauer = 140;
                BounceWalls = false;

                OwnDraw = true;  // own draw routine as it changes size
                Rotate = true;
                RotDir = 10.0f;
                Rot = static_cast<float>(GetRandom(360));
            } break;

            case BEAMSMOKE2:  // Smoke when charging the flash beam
            {
                // DKS - converted to float:
                float absx, absy, speed;  // Speed variables

                AnimPhase = GetRandom(3);

                if (m_pParent != nullptr) {
                    // calculation
                    absx = m_pParent->BeamX - xPos;  // Horizontal displacement
                    absy = m_pParent->BeamY - yPos;  // Vertical displacement

                    // DKS - converted to float:
                    speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
                    speed = speed * static_cast<float>(4 + AnimPhase * 2);           // Speed

                    absx = speed * absx;  // Set both velocity components
                    absy = speed * absy;  // (xSpeed*ySpeed is 4)

                    xSpeed = absx;
                    ySpeed = absy;
                } else {
                    xSpeed = static_cast<float>(GetRandom(20) - 10) / 2.0f;
                    ySpeed = static_cast<float>(GetRandom(20) - 10) / 2.0f;
                }

                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                // Lebensdauer = 255;      //DKS - now redundant
            } break;

            case BEAMSMOKE3:  // Smoke of the flash beam when exploding
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                AnimPhase = GetRandom(3);

                float mul = static_cast<float>(GetRandom(100) + 10) / 10.0f;

                // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                // float arc = static_cast<float>(rand()%360) * PI / 180.0f;
                // xSpeed		= static_cast<float>(sin(arc) * mul);
                // ySpeed		= static_cast<float>(cos(arc) * mul);
                int arc = GetRandom(360);
                xSpeed = sin_deg(arc) * mul;
                ySpeed = cos_deg(arc) * mul;

                Lebensdauer = static_cast<float>(GetRandom(200) + 55);
            } break;

            case BEAMSMOKE4:  // Lightning beam smoke
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                float mul = static_cast<float>(GetRandom(50) + 10) / 10.0f;

                // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                // float arc = static_cast<float>(rand()%360) * PI / 180.0f;
                // xSpeed		= static_cast<float>(sin(arc) * mul);
                // ySpeed		= static_cast<float>(cos(arc) * mul);
                int arc = GetRandom(360);
                xSpeed = sin_deg(arc) * mul;
                ySpeed = cos_deg(arc) * mul;

                Rotate = true;
                RotDir = static_cast<float>(GetRandom(10) + 15);
                Lebensdauer = static_cast<float>(GetRandom(200) + 55);
            } break;

            case BEAMSMOKE5:  // Pressure wave when beam exploded
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                if (static_cast<int>(xPos) % 2 == 0)
                    AnimPhase = 20;
                else
                    AnimPhase = 40;

                // Lebensdauer = 255;      //DKS - now redundant
                OwnDraw = true;
            } break;

            case SNOWFLUSH:  // Snowstorm and Waterfall Smoke
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(60) - 30) / 20.0f);
                ySpeed = (static_cast<float>(GetRandom(60) - 30) / 20.0f);
                yAcc = 0.5f;

                Lebensdauer = 140;
                BounceWalls = false;
                Rotate = true;

            } break;

            case WATERFLUSH:  // Waterfall Steam Clouds
            {
                static int count = 0;

                if (count == 0) {
                    red = 255;
                    green = 255;
                    blue = 255;
                    count++;
                } else {
                    count = 0;
                    red = TileEngine.ColR3;
                    green = TileEngine.ColG3;
                    blue = TileEngine.ColB3;
                }

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 20);
                ySpeed = (static_cast<float>(GetRandom(60) - 10) / 20);
                yAcc = 0.5f;

                Lebensdauer = 75;
                Rotate = true;

            } break;

            case WATERFLUSH2:  // Surfing steam clouds
            {
                static int count = 0;

                if (count == 0) {
                    red = 255;
                    green = 255;
                    blue = 255;
                    count++;
                } else {
                    count = 0;
                    red = TileEngine.ColR3;
                    green = TileEngine.ColG3;
                    blue = TileEngine.ColB3;
                }

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 20.0f);
                ySpeed = -(static_cast<float>(GetRandom(40) + 40) / 20.0f);
                yAcc = 1.0f;

                BounceWalls = true;
                Lebensdauer = 75;
                PartikelArt = WATERFLUSH;
                Rotate = true;

            } break;

            case WATERFLUSH_HIGH:  // Water mines Steam clouds
            {
                static int count = 0;

                if (count == 0) {
                    red = 255;
                    green = 255;
                    blue = 255;
                    count++;
                } else {
                    count = 0;
                    red = TileEngine.ColR3;
                    green = TileEngine.ColG3;
                    blue = TileEngine.ColB3;
                }

                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 2.0f);
                ySpeed = -(static_cast<float>(GetRandom(100) + 100) / 5.0f);
                yAcc = 4.0f;

                Lebensdauer = 128;
                PartikelArt = SNOWFLUSH;
                Rotate = true;

            } break;

            case WATERFLUSH_HIGH2:  // Water splashing steam clouds
            {
                static int count = 0;

                if (count == 0) {
                    red = 255;
                    green = 255;
                    blue = 255;
                    count++;
                } else {
                    count = 0;
                    red = TileEngine.ColR3;
                    green = TileEngine.ColG3;
                    blue = TileEngine.ColB3;
                }

                xSpeed = (static_cast<float>(GetRandom(40) - 20) / 4.0f);
                ySpeed = -(static_cast<float>(GetRandom(50) + 50) / 3.0f);
                yAcc = 6.0f;

                Lebensdauer = 128;
                PartikelArt = SNOWFLUSH;
                Rotate = true;

            } break;

            case UFOLASERFLARE:  // Flare of the UFO Laser
            {
                red = 255;
                green = 64;
                blue = 224;
                alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
            } break;

            case FUNKE:  // Red spark
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 5.0f);
                ySpeed = -static_cast<float>(GetRandom(40) + 20) / 5.0f;
                yAcc = 5.0f;
                BounceWalls = true;

                // Lebensdauer = 255;      //DKS - now redundant

            } break;

            case FUNKE2:  // Green spark
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 5.0f);
                ySpeed = -static_cast<float>(GetRandom(40) + 20) / 5.0f;
                yAcc = 5.0f;
                BounceWalls = true;

                // Lebensdauer = 255;      //DKS - now redundant

            } break;

            case LASERFUNKE:  // Laser spark blue
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 2.0f);
                ySpeed = -static_cast<float>(GetRandom(40) + 20) / 5.0f;
                yAcc = 5.0f;
                BounceWalls = true;

                // Lebensdauer = 255;      //DKS - now redundant

            } break;

            case LASERFUNKE2:  // Laser spark red
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                xSpeed = (static_cast<float>(GetRandom(20) - 10) / 2.0f);
                ySpeed = -static_cast<float>(GetRandom(40) + 20) / 5.0f;
                yAcc = 5.0f;
                BounceWalls = true;
                // DKS - off-by-one error:
                // AnimEnde	= 3;
                AnimEnde = 2;
                AnimSpeed = 0.75f;

                // Lebensdauer = 255;      //DKS - now redundant

            } break;

            case PHARAOSMOKE:  // Red smoke shot for the pharaoh's head
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 40.0f);
                ySpeed = -static_cast<float>(GetRandom(80) - 40) / 40.0f;
                // Lebensdauer = 255;      //DKS - now redundant

            } break;

            case ROCKETSMOKE:       // Smoke from a rocket
            case ROCKETSMOKEBLUE:   // Also in blue =
            case ROCKETSMOKEGREEN:  // And the same thing in green :D
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 150;
                xSpeed = (static_cast<float>(GetRandom(40) - 20) * 0.025f);
                ySpeed = -static_cast<float>(GetRandom(40) - 20) * 0.025f;
                Lebensdauer = 200;

            } break;

            case FLUGSACKSMOKE:  // Smoke of the flight drones left
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 128;
                xSpeed = -(8.0f + (static_cast<float>(GetRandom(20)) / 10.0f));
                ySpeed = 15.0f;
                Lebensdauer = static_cast<float>(150 + GetRandom(10));

                AnimSpeed = 0.8f;
                // DKS - off-by-one error:
                // AnimEnde  = 16;
                AnimEnde = 15;

                BounceWalls = true;
            } break;

            case FLUGSACKSMOKE2:  // Smoke of the flight drones right
            {
                PartikelArt = FLUGSACKSMOKE;
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 128;
                xSpeed = 8.0f + (static_cast<float>(GetRandom(20)) / 10.0f);
                ySpeed = 15.0f;
                Lebensdauer = static_cast<float>(150 + GetRandom(10));

                AnimSpeed = 0.8f;
                // DKS - off-by-one error:
                // AnimEnde  = 16;
                AnimEnde = 15;
                BounceWalls = true;
            } break;

            case ROBOMANSMOKE:  // Smoke from RoboMan
            {
                PartikelArt = FLUGSACKSMOKE;
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 128;
                ySpeed = 15.0f + (static_cast<float>(GetRandom(20)) / 5.0f);
                Lebensdauer = static_cast<float>(150 + GetRandom(10));

                AnimSpeed = 0.8f;
                // DKS - off-by-one error:
                // AnimEnde  = 16;
                AnimEnde = 15;
                BounceWalls = true;
            } break;

            case STELZFLARE:  // Flare of the stilt-sack smoke
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = false;
            } break;

            case TEXTSECRET: {
                // Lebensdauer = 255;      //DKS - now redundant
                OwnDraw = true;
                ySpeed = -1.0f;
            } break;

            case KRINGELSECRET:  // Secret Kringel
            {
                red = 255;
                green = 224;
                blue = 32;
                alpha = 255;
                AnimPhase = GetRandom(4);
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = false;

                float mul = static_cast<float>(GetRandom(60) + 40) / 8.0f;

                // DKS - Support new trig sin/cos lookup table and use deg/rad versions of sin/cos:
                // float arc = static_cast<float>(rand()%360) * PI / 180.0f;
                // xSpeed		= static_cast<float>(sin(arc) * mul);
                // ySpeed		= static_cast<float>(cos(arc) * mul);
                int arc = GetRandom(360);
                xSpeed = sin_deg(arc) * mul;
                ySpeed = cos_deg(arc) * mul;

                xPos += xSpeed;
                yPos += ySpeed;
            } break;

            case KRINGELR:  // Red ring
            {
                red = 255;
                green = 64;
                blue = 0;
                alpha = 255;
                AnimPhase = GetRandom(4);
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = false;
                PartikelArt = KRINGEL;

                // DKS - converted to float:
                // calculation
                float absx = m_pParent->xpos + 35 - (xPos + 4);  // Horizontal displacement
                float absy = m_pParent->ypos + 40 - (yPos + 4);  // Vertical displacement

                // DKS - converted to float:
                float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
                speed = speed * static_cast<float>(8 + AnimPhase);                  // Use four times the speed

                absx = speed * absx;  // Set both velocity components
                absy = speed * absy;  // (xSpeed*ySpeed is 4)

                xSpeed = absx;
                ySpeed = absy;
            } break;

            case KRINGELG:  // Green ring
            {
                red = 64;
                green = 255;
                blue = 0;
                alpha = 255;
                AnimPhase = GetRandom(4);
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = false;
                PartikelArt = KRINGEL;

                // DKS - converted to float:
                // calculation
                float absx = m_pParent->xpos + 35 - (xPos + 4);  // Horizontal displacement
                float absy = m_pParent->ypos + 40 - (yPos + 4);  // Vertical displacement

                // DKS - converted to float:
                float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
                speed = speed * static_cast<float>(8 + AnimPhase);                  // Use four times the speed

                absx = speed * absx;  // Set both velocity components
                absy = speed * absy;  // (xSpeed*ySpeed is 4)

                xSpeed = absx;
                ySpeed = absy;
            } break;

            case KRINGELB:  // Blue ring
            {
                red = 24;
                green = 48;
                blue = 255;
                alpha = 255;
                AnimPhase = GetRandom(4);
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = false;
                PartikelArt = KRINGEL;

                // DKS - converted to float:
                // calculation
                float absx = m_pParent->xpos + 35 - (xPos + 4);  // Horizontal displacement
                float absy = m_pParent->ypos + 40 - (yPos + 4);  // Vertical displacement

                // DKS - converted to float:
                float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
                speed = speed * (8 + AnimPhase);                  // Use four times the speed

                absx = speed * absx;  // Set both velocity components
                absy = speed * absy;  // (xSpeed*ySpeed is 4)

                xSpeed = absx;
                ySpeed = absy;
            } break;

            case KRINGELHB:  // Light blue ring
            {
                red = 64;
                green = 192;
                blue = 255;
                alpha = 255;
                AnimPhase = GetRandom(4);
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = false;
                PartikelArt = KRINGEL;

                // DKS - converted to float:
                // calculation
                float absx = m_pParent->xpos + 35 - (xPos + 4);  // Horizontal displacement
                float absy = m_pParent->ypos + 40 - (yPos + 4);  // Vertical displacement

                // DKS - converted to float:
                float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
                speed = speed * (8 + AnimPhase);                  // Use four times the speed

                absx = speed * absx;  // Set both velocity components
                absy = speed * absy;  // (xSpeed*ySpeed is 4)

                xSpeed = absx;
                ySpeed = absy;
            } break;

            case LONGFUNKE:  // Long red spark
            {
                red = 255;
                green = 192;
                blue = 24;
                alpha = 255;
                xSpeed = (static_cast<float>(GetRandom(100) - 50) / 2.0f);
                ySpeed = -static_cast<float>(GetRandom(40) + 40) / 2.0f;
                yAcc = 5.0f;
                BounceWalls = true;
                OwnDraw = true;

                // Lebensdauer = 255;      //DKS - now redundant

            } break;

            case WATERFUNKE:  // Water splashes
            {
                red = 255;
                green = 192;
                blue = 24;
                alpha = 255;

                xSpeed = (static_cast<float>(GetRandom(50) - 25) * 0.4f);
                ySpeed = -static_cast<float>(GetRandom(30) + 60) * 0.15f;
                yAcc = 5.0f;
                BounceWalls = true;
                OwnDraw = true;

                // Lebensdauer = 255;      //DKS - now redundant

            } break;

            case EVILFUNKE:  // Spark of Evil Blitz
            {
                red = 255;
                green = 255;
                blue = 255;
                alpha = 128;
                ySpeed = 8.0f + (static_cast<float>(GetRandom(20)) / 10.0f);
                Lebensdauer = static_cast<float>(150 + GetRandom(10));

                BounceWalls = true;
            } break;

            case WASSERTROPFEN:  // Drops
            {
                red = 230;
                green = 240;
                blue = 255;
                alpha = 128;

                Lebensdauer = 128;
                ySpeed = -static_cast<float>(GetRandom(10) + 2) / 2.0f;
                xSpeed = static_cast<float>(GetRandom(20) - 10) / 2.0f;
                yAcc = 4.0f;
            } break;

            case BUBBLE:  // Air bubbles in water
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                xSpeed = 0.0f;

                if (GetRandom(2) == 0)
                    xAcc = 0.1f;
                else
                    xAcc = -0.1f;

                AnimCount = static_cast<float>(GetRandom(10) + 10) / 10.0f;

                ySpeed = -static_cast<float>(GetRandom(10) + 20) / 10.0f;

                if (WinkelUebergabe == -1.0f) {
                    ySpeed *= -3.0f;
                    yAcc = -1.0f;
                }

                // Lebensdauer = 255;      //DKS - now redundant
                RemoveWhenOffScreen = false;
            } break;

            case LASERFLAME:  // Luminous effect for the crawler
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant

            } break;

            case LASERFLAMEPHARAO:  // The Pharaoh’s glory
            {
                red = 255;
                green = 64;
                blue = 64;
                alpha = 255;
                Lebensdauer = 192.0f;
                PartikelArt = LASERFLAME;

            } break;

            case SHIELD:  // Protective shield
            {
                // Sign color adjust to the current strength
                // Sign full == light blue, sign empty == red
                float amount = m_pParent->Shield;

                if (amount > 100.0f)
                    amount = 100.0f;

                // DKS - Use new color-setting functions to check range:
                // red   = 255 - static_cast<int>(amount*2.55f);
                // blue  = 	  static_cast<int>(amount*2.55f);
                // if (red < 0)	 red = 0;
                // if (red > 255)	 red = 255;
                // if (blue < 0)    blue = 0;
                // if (blue > 255)  blue = 255;
                SetRed(255 - static_cast<int>(amount * 2.55f));
                SetBlue(amount * 2.55f);
                green = static_cast<int>(blue / 2);

                alpha = 128;
                Lebensdauer = 128.0f;

                // Note offset to the player
                xSpeed = m_pParent->xpos - xPos;
                ySpeed = m_pParent->ypos - yPos;

            } break;

            case TURBINESMOKE:  // Particles for the turbine of the Metalhead Boss
            {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                AnimPhase = GetRandom(3);
                // Lebensdauer = 255;      //DKS - now redundant
                BounceWalls = false;

                // DKS - converted to float:
                // calculation
                float absx = PartikelSystem.xtarget - xPos;  // Horizontal displacement
                float absy = PartikelSystem.ytarget - yPos;  // Vertical displacement

                // DKS - converted to float:
                float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
                speed = speed * (8 + AnimPhase);                  // Use four times the speed

                absx = speed * absx;  // Set both velocity components
                absy = speed * absy;  // (xSpeed*ySpeed is 4)

                xSpeed = absx;
                ySpeed = absy;
            } break;

            case MINIFLARE:  // Flare from the Lava Ball
            {
                red = 255;
                green = 224;
                blue = 192;
                alpha = 192;
                Lebensdauer = 192;
                BounceWalls = false;

                ySpeed = 2.0f;
                yAcc = 2.0f;
                xSpeed = static_cast<float>(GetRandom(10) + 10) / 2.0f;
                ySpeed = -static_cast<float>(GetRandom(10) + 10);

                if (GetRandom(2) == 0)
                    xSpeed *= -1;
            } break;

            case GRENADEFLARE:  // Lighting up on grenades
            {
                red = 255;
                green = 224;
                blue = 192;
                alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
                Rotate = true;
            } break;

            case EXPLOSIONFLARE:  // Lighting up in case of explosion
            {
                red = 255;
                green = 224;
                blue = 112;
                alpha = 192;
                Lebensdauer = 192;
            } break;

            case EXPLOSIONFLARE2:  // Lighting up in the Purple Explosion
            {
                red = 255;
                green = 128;
                blue = 255;
                alpha = 192;
                Lebensdauer = 192;
            } break;

            case SCHLEIM:  // Small slime balls
            case SCHLEIM2: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 224;
                xSpeed = (static_cast<float>(GetRandom(80) - 40) / 3.0f);
                ySpeed = -static_cast<float>(GetRandom(40) + 40) / 3.0f;
                yAcc = 5.0f;
                BounceWalls = true;
                // DKS - off-by-one error:
                // AnimEnde    = 4;
                AnimEnde = 3;
                AnimSpeed = static_cast<float>((GetRandom(2) + 3) / 10.0f);

                // Lebensdauer = 255;      //DKS - now redundant
            } break;

            case SHOCKEXPLOSION: {
                red = 255;
                green = 192;
                blue = 64;
                alpha = 255;
                AnimCount = 4.0f;
                // Lebensdauer = 255;      //DKS - now redundant
                OwnDraw = true;
            } break;

            case SHOTFLARE: {
                red = 255;
                green = 128;
                blue = 32;
                alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
            } break;

            case SHOTFLARE2: {
                red = 32;
                green = 255;
                blue = 32;
                alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
            } break;

            case EXTRACOLLECTED: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant

                OwnDraw = true;
                AnimCount = 1.0f;
                AnimPhase = 1;

            } break;

            case EXPLOSION_KRINGEL:  // Kringle/pressure wave in case of explosion
            {
                red = 255;
                green = 240;
                blue = 128;
                alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant

                OwnDraw = true;
                AnimCount = 5.0f;
                AnimPhase = 2;

                if (WinkelUebergabe == -1.0f)
                    AnimPhase = 2;

                PartikelArt = EXTRACOLLECTED;

            } break;

            case DIAMANTCOLLECTED: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant

                OwnDraw = true;
                AnimCount = 16.0f;

            } break;

            case LILA: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
            } break;

            case LILA2: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant

                ySpeed = -static_cast<float>(GetRandom(30) + 10) / 2.0f;
                xSpeed = static_cast<float>(GetRandom(40) - 20) / 2.0f;
                yAcc = 5.0f;
                PartikelArt = LILA;
            } break;

            case LILA3: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant

                xSpeed = -static_cast<float>(GetRandom(20) + 120);
                PartikelArt = LILA;
            } break;

            case DRACHE_SMOKE: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 128;
                // Lebensdauer = 255;      //DKS - now redundant
                xSpeed = -static_cast<float>(GetRandom(20) + 120) / 4.0f;
                ySpeed = static_cast<float>(GetRandom(20) - 10) / 5.0f;

                if (WinkelUebergabe != 0.0f)
                    xSpeed *= -1;

                Rotate = true;
            } break;

            case FIREBALL_SMOKE: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255;
                alpha = 128;
                // Lebensdauer = 255;      //DKS - now redundant
                xSpeed = static_cast<float>(GetRandom(10) - 5) / 10.0f;
                ySpeed = static_cast<float>(GetRandom(10) - 5) / 10.0f;

                Rotate = true;
            } break;

            case LASERFLARE: {
                red = 32;
                green = 192;
                blue = 255;
                alpha = 255;
                // Lebensdauer = 255;      //DKS - now redundant
            } break;

            case EXPLOSION_TRACE_END: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 150;
                AnimEnde = 17;
                AnimPhase = 5;
                AnimSpeed = 3.0f;

                // DKS - Use new range-checked SetBlue() function:
                // blue = static_cast<int>(WinkelUebergabe);
                SetBlue(static_cast<int>(WinkelUebergabe));
                OwnDraw = true;

                Rotate = true;

            } break;

            case LAVADUST: {
                red = 255;
                green = 128;
                blue = 64;
                alpha = 255;

                // ???
                if (GetRandom(2) == 0)
                    xAcc = -0.4f;
                else
                    xAcc = -0.4f;

                // Lebensdauer = 255;      //DKS - now redundant
                AnimPhase = GetRandom(3);

                ySpeed = -3.0f * (AnimPhase + 1);
                RemoveWhenOffScreen = false;
            } break;

            case EXPLOSION_TRACE: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                // Lebensdauer = 255;      //DKS - now redundant

                xPos -= 60;
                yPos -= 60;

                xSpeed = (static_cast<float>(GetRandom(80) - 40));
                ySpeed = -static_cast<float>(GetRandom(10) + 50);
                yAcc = 8.0f;

            } break;

            case EXPLOSION_REGULAR: {
                // DKS - now redundant:
                // red	= 255; green = 255; blue = 255; alpha = 255;

                Lebensdauer = 128;
                AnimEnde = 17;
                AnimSpeed = 0.75f;

                Rotate = true;
            } break;

            default:
                break;
        }  // switch >= Additive limit

    // return true;  //DKS - Function now has void return type
}

// --------------------------------------------------------------------------------------
// Animate and move particles
// --------------------------------------------------------------------------------------

void PartikelClass::Run() {

    // DKS - alpha color was getting set outside its range, so set
    //      a temp value and fix at the end:
    int tmp_alpha = alpha;

    // Leaving screen or leaving it anyway because of the life span?
    //
    if (RemoveWhenOffScreen) {
        if (!TileEngine.IsInPlayerViews(xPos - 20.0f, yPos - 20.0f,
                                        xPos + PartikelRect[PartikelArt].right - 20.0f,
                                        yPos + PartikelRect[PartikelArt].bottom - 20.0f))
            Lebensdauer = 0.0f;
    }

    // And then you're going to delete that frame, and stop animating and rendering.
    //
    if (Lebensdauer <= 0.0f)
        return;

    // Move only while visible
    if (alpha > 0) {
        xSpeed += Timer.sync(xAcc);
        ySpeed += Timer.sync(yAcc);
        xPos += Timer.sync(xSpeed);
        yPos += Timer.sync(ySpeed);
    }

    uint32_t bo, bu, bl, br;

    if (BounceWalls) {
        bo = TileEngine.BlockOben(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
        bl = TileEngine.BlockLinks(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
        br = TileEngine.BlockRechts(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
        bu = TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
    }

    else {
        bo = bl = br = 0;
        bu = TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
    }

    // Collision with Level Testing
    if (BounceWalls) {
        // Test whether the particle has got caught in a wall, if yes then disappear

        if ((bo & BLOCKWERT_WAND && bu & BLOCKWERT_WAND && bl & BLOCKWERT_WAND) ||
            (bo & BLOCKWERT_WAND && bu & BLOCKWERT_WAND && br & BLOCKWERT_WAND))
            Lebensdauer = 0.0f;

        // Built on the ceiling?
        if (ySpeed < 0.0f && bo & BLOCKWERT_WAND)
            ySpeed *= -1.0f;

        // Jumped off on the ground?
        if (ySpeed > 0.0f && (bu & BLOCKWERT_WAND || bu & BLOCKWERT_PLATTFORM)) {
            ySpeed = -ySpeed / 2.0f;

            if (ySpeed > -0.5f) {
                ySpeed = 0.0f;
                xSpeed *= 0.99f;
            }
        }

        if ((xSpeed > 0.0f && br & BLOCKWERT_WAND) || (xSpeed < 0.0f && bl & BLOCKWERT_WAND))
            xSpeed *= -1.0f;
    }

    // Animate
    if (AnimEnde > 0)  // Is animation enabled?
    {
        AnimCount += Timer.getSpeedFactor();   // Advance the animation timer
        if (AnimCount > AnimSpeed)  // Reached the limit?
        {
            AnimCount = 0;  // Reset the counter
            AnimPhase++;    // Advance to the next animation frame
        }
    }

    //----- Treat different particles differently
    // Two case instructions, once for non-additive and once for additive particles
    // This will hopefully be twice as fast on average ;

    if (PartikelArt < ADDITIV_GRENZE)
        switch (PartikelArt) {
            case GLASSPLITTER: {
                Rot += Timer.sync(xSpeed * 10.0f);

                Lebensdauer -= Timer.sync(20.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case BULLET_SKELETOR:
            case BULLET:  // Cartridge case
            {
                bo = TileEngine.BlockOben(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
                bl = TileEngine.BlockLinks(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
                br = TileEngine.BlockRechts(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
                bu = TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);

                // Test whether the particle has got caught in a wall, if yes then disappear

                if ((bo & BLOCKWERT_WAND && bu & BLOCKWERT_WAND && bl & BLOCKWERT_WAND) ||
                    (bo & BLOCKWERT_WAND && bu & BLOCKWERT_WAND && br & BLOCKWERT_WAND))
                    Lebensdauer = 0.0f;

                // Built on the ceiling?
                if (ySpeed < 0.0f && bo & BLOCKWERT_WAND)
                    ySpeed *= -1.0f;

                // Jumped off on the ground?
                if (ySpeed > 0.0f && (bu & BLOCKWERT_WAND || bu & BLOCKWERT_PLATTFORM)) {
                    ySpeed = -ySpeed / 2.0f;
                    xSpeed *= 0.5f;

                    if (ySpeed > -0.5f) {
                        yAcc = 0.0f;
                        ySpeed = 0.0f;
                        xSpeed = 0.0f;
                    }
                }

                if ((xSpeed > 0.0f && br & BLOCKWERT_WAND) || (xSpeed < 0.0f && bl & BLOCKWERT_WAND))
                    xSpeed *= -1.0f;

                Rot += Timer.sync(xSpeed * 10.0f);

                Lebensdauer -= Timer.sync(5.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

            } break;

            case EXPLOSION_GREEN:    // Medium green explosion
            case EXPLOSION_ALIEN:    // Medium alien explosion
            case EXPLOSION_MEDIUM:   // Medium explosion
            case EXPLOSION_MEDIUM2:  // Mean explosion No. 2
            case EXPLOSION_MEDIUM3:  // Mean explosion No. 3
            case EXPLOSION_GIGA:     // Giant large explosion
            case EXPLOSION_BIG:      // Large explosion
            case EXPLOSION_GIANT:    // Large explosion
            {
                Lebensdauer -= Timer.sync(5.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
                if (AnimPhase > AnimEnde)  // Has the animation finished?
                    Lebensdauer = 0;       // Then the explosion disappears.

                if (Rotate)
                    Rot += Timer.sync(RotDir * AnimSpeed * 10.0f);

            } break;

            case BLUE_EXPLOSION:  // Small blue explosion
            {
                Lebensdauer -= Timer.sync(12.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
                if (AnimPhase > AnimEnde)  // Has the animation finished?
                    Lebensdauer = 0;       // Then the explosion disappears.

            } break;

            case SPLITTER:  // Small animated splitter
            {
                Lebensdauer -= Timer.sync(7.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
                if (AnimPhase > AnimEnde)  // Has the animation finished?
                    AnimPhase = 0;         // Then start from scratch.

                if (AnimCount == 0.0f)
                    PartikelSystem.PushPartikel(xPos - 12, yPos - 14, SMOKE);

            } break;

            case HURRITEILE:     // Parts of the exploded hurris
            case HURRITEILE_P2:  // DKS - Added blue-colored hurrican piece particles for player 2
            {
                Lebensdauer -= Timer.sync(5.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                // Particles rotate
                Rot += Timer.sync(static_cast<float>(AnimPhase + 1) * 8.0f);

            } break;

            case LAVAKRABBE_KOPF:  // Parts of the exploded lava crab
            {
                Lebensdauer -= Timer.sync(10.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                // Particles rotate
                Rot += Timer.sync(32.0f);

            } break;

            case KETTENTEILE:
            case KETTENTEILE2:
            case KETTENTEILE3:
            case KETTENTEILE4: {
                Lebensdauer -= Timer.sync(10.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                // Particles rotate
                Rot += Timer.sync(40.0f);

            } break;

            case SPIDERPARTS:  // Spider-pieces on the assembly line
            {
                bo = TileEngine.BlockOben(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
                bl = TileEngine.BlockLinks(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
                br = TileEngine.BlockRechts(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);
                bu = TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);

                // ricochet on the wall or stop and disappear
                if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND) {
                    // Bouncing off
                    if (ySpeed > 0.0f) {
                        if (bl & BLOCKWERT_WAND)
                            xSpeed = 11.0f;
                        else
                            xSpeed = -11.0f;
                    }

                    // or disappear
                    else
                        Lebensdauer = 0.0f;
                }

                // Move on the assembly line
                if (bu & BLOCKWERT_FLIESSBANDL)
                    xSpeed = -11.0f;

                if (bu & BLOCKWERT_FLIESSBANDR)
                    xSpeed = 11.0f;

                // Falling down?
                if (!(bu & BLOCKWERT_WAND))
                    yAcc = 5.0f;
                else {
                    yAcc = 0.0f;
                    ySpeed = 0.0f;
                }

                // Get out of the screen at the bottom?
                if (yPos > TileEngine.YOffset + 500)
                    Lebensdauer = 0.0f;

            } break;

            case PIRANHATEILE:   // Parts of a Broken Piranha
            case PIRANHATEILE2:  // Parts of a broken giant piranha
            {
                bo = TileEngine.BlockOben(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);

                if (ySpeed < -2.0f)
                    ySpeed = -2.0f;

                if (ySpeed == 0.0f)  // Slowly spread out on the surface
                    Lebensdauer -= Timer.sync(7.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);

                if ((xAcc > 0.0f && xSpeed > 0.0f) || (xAcc < 0.0f && xSpeed < 0.0f)) {
                    xAcc = 0.0f;
                    xSpeed = 0.0f;
                }

                // Setting on the wall sideways movement
                if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND) {
                    xSpeed = 0.0f;
                    xAcc = 0.0f;
                }

                // Adjust to the ceiling or surface upward movement
                if (!(bo & BLOCKWERT_LIQUID)) {
                    xSpeed = 0.0f;
                    ySpeed = 0.0f;
                    yAcc = 0.0f;
                }

            } break;

            case PIRANHABLUT:  // Blood of a Broken Piranha
            {
                bo = TileEngine.BlockOben(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);

                Lebensdauer -= Timer.sync(5.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                // No more in the water? then disappear immediately
                if (!(bo & BLOCKWERT_LIQUID))
                    Lebensdauer = 0;

                // Start animation from scratch
                if (AnimPhase > AnimEnde)
                    AnimPhase = 0;

                Rot += Timer.sync(5.0f);
            } break;

            case MADEBLUT:  // Blood of a Broken Made
            {
                Lebensdauer -= Timer.sync(15.0f);  // Fade out
                tmp_alpha = static_cast<int>(Lebensdauer);

                // Start animation from scratch
                if (AnimPhase > AnimEnde)
                    AnimPhase = 0;
            } break;

            case SPAWNDROP:  // Water Drops from the Spawner
            {
                if (ySpeed > 30.0f)
                    yAcc = 0.0f;

                // Landed in the water or on the ground?
                //
                uint32_t blocku = TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);

                if (blocku & BLOCKWERT_WAND || blocku & BLOCKWERT_PLATTFORM || blocku & BLOCKWERT_LIQUID) {
                    Lebensdauer = 0;

                    for (int i = 0; i < 3; i++)
                        PartikelSystem.PushPartikel(xPos, yPos, WATERFUNKE);

                    // Platching in water
                    //

                    float xdiff = ((m_pParent->xpos + 45) - xPos);
                    float ydiff = ((m_pParent->ypos + 45) - yPos);

                    // DKS - converted to float:
                    float Abstand = sqrtf((xdiff * xdiff) + (ydiff * ydiff));

                    // Keep nearby drips below the volume of the player's splash.
                    const int vol = static_cast<int>(45.0f * (1.0f - Abstand / 600.0f));
                    if (vol > 0 && !SoundManager.WaveIsPlaying(SOUND::DROP))
                        SoundManager.PlayWave(vol, 128, 6000 + SDL_rand(6000), SOUND::DROP);
                }

            } break;

            case BLATT: {
                if (ySpeed > 6.0f)
                    ySpeed = 6.0f;

                uint32_t bu2 = TileEngine.BlockUntenNormal(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);

                if (bu2 & BLOCKWERT_WAND || bu2 & BLOCKWERT_PLATTFORM) {
                    xSpeed = 0.0f;
                    xAcc = 0.0f;

                    Lebensdauer -= Timer.sync(10.0f);
                }

                if (xSpeed > 0.0f)
                    xAcc = -0.5f;
                else
                    xAcc = 0.5f;

                Rot += Timer.sync(RotDir * ySpeed * 8.0f);

                Lebensdauer -= Timer.sync(5.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);

            } break;

            case BLATT2: {
                Rot += Timer.sync(-xSpeed / 10.0f * RotDir * ySpeed * 8.0f);
            } break;

            case NESTLUFT: {
                Lebensdauer -= Timer.sync(5.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                // Turns
                if (yAcc != 0.0f)
                    Rot += Timer.sync(RotDir);

                while (Rot > 360.0f)
                    Rot -= 360.0f;

                uint32_t bu2 = TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]);

                if (yAcc != 0.0f && (bu2 & BLOCKWERT_WAND || bu2 & BLOCKWERT_PLATTFORM)) {
                    ySpeed = -ySpeed / 1.5f;

                    if (ySpeed > -1.0f) {
                        xSpeed = 0.0f;
                        ySpeed = 0.0f;
                        yAcc = 0.0f;
                    }
                }

            } break;

            case FOG:  // Fog fades in and out
            {
                // Fog fade
                //
                AnimCount += Timer.sync(4.0f);

                // Fading in?
                //
                if (AnimCount < 128.0f)
                    tmp_alpha = static_cast<int>(AnimCount);

                // Or from?
                else
                    tmp_alpha = 256 - static_cast<int>(AnimCount);

                if (AnimCount >= 256.0f)
                    Lebensdauer = 0;
            } break;

            case ROCKSPLITTER:  // Splitter of a boulder
            case ROCKSPLITTERSMALL:
            case ROCKSPLITTERSMALLBLUE:
            case BOULDER_SMALL: {
                if (AnimPhase > AnimEnde)  // Has the animation finished?
                    AnimPhase = 0;         // Restart the animation

                Lebensdauer -= Timer.sync(6.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case WASSER_SPRITZER: {
                Lebensdauer -= Timer.sync(AnimSpeed);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
                OwnDraw = true;
            } break;

            case WASSER_SPRITZER2: {
                Lebensdauer -= Timer.sync(AnimSpeed);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
                OwnDraw = true;
            } break;

            case SPIDERSPLITTER:
            case SPIDERSPLITTER2: {
                if (AnimPhase > AnimEnde)  // Has the animation finished?
                    AnimPhase = 0;         // Restart the animation

                Lebensdauer -= Timer.sync(6.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case SPIDERGRENADE: {
                // DKS - we weren't getting our full animation
                // if (AnimPhase == AnimEnde)		// Has the animation finished?
                if (AnimPhase > AnimEnde)  // Has the animation finished?
                    AnimPhase = 0;         // Restart the animation

                // Then you have a fireroller.
                if (bu & BLOCKWERT_WAND) {
                    Lebensdauer = 0;
                    //				Projectiles.PushProjectile(xPos - 30, yPos, FLAMEWALL);
                }
            } break;

            case EVILSMOKE:
            case EVILSMOKE2:
            case EVILROUNDSMOKE: {
                Lebensdauer -= Timer.sync(25.0f);  // Fade out quickly
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case STELZE:  // Stelt of a stilt walker
            {
                if (AnimPhase > AnimEnde)  // Has the animation finished?
                    AnimPhase = 0;

                Rot += Timer.sync(xSpeed * 2.0f);
            } break;

            case STELZHEAD: {
                AnimCount -= Timer.sync(1.0f);

                if (AnimCount < 0.0f) {
                    AnimCount = 0.5f;
                    PartikelSystem.PushPartikel(xPos - 20 + GetRandom(40), yPos - 20 + GetRandom(40), EXPLOSION_MEDIUM2);
                }
            } break;

            case SMOKEBIG:  // Large smoke plume
            {
                Lebensdauer -= Timer.sync(4.5f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                Rot += Timer.sync(RotDir * ySpeed * 3.0f);

            } break;

            case SMOKEBIG2:  // Large smoke plume
            {
                Lebensdauer -= Timer.sync(4.5f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                Rot += Timer.sync(RotDir * ySpeed);

                if (ySpeed < -5.0f) {
                    yAcc = 0.0f;
                    ySpeed = -5.0f;
                }

                if (xSpeed > 0.0f)
                    xSpeed -= Timer.sync(3.0f);

                if (xSpeed < 0.0f)
                    xSpeed += Timer.sync(3.0f);

            } break;

            case SMOKEBIG_OUTTRO:  // Large smoke plume
            {
                Lebensdauer -= Timer.sync(1.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                Rot += Timer.sync(RotDir * ySpeed * 1.0f);

            } break;

            case SMOKE:  // Smoke cloud
            {
                Lebensdauer -= Timer.sync(30.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                Rot += Timer.sync(RotDir * ySpeed * 5.0f);
            } break;

            case SMOKE2:  // Smoke cloud at LavaBall zb
            case SMOKE3: {
                Lebensdauer -= Timer.sync(4.5f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                Rot += Timer.sync(RotDir * ySpeed * 3.0f);

                // Smoke in the water? Then turn it into a blubber bubble
                // DKS - Fixed out-of-bounds access to Tiles[][] array here when particle rises to top of screen
                //      at the top of a level (level 7, eis.map will crash when firing laser weapon at beginning)
                // ORIGINAL LINE:
                // if (TileEngine.TileAt(static_cast<int>((xPos + 5) / TILESIZE_X), static_cast<int>((yPos + 5) /
                // TILESIZE_Y).Block & BLOCKWERT_LIQUID
                // ADDED CHECK AND CONVERTED TO float DIV-BY-RECIPROCAL:
                int const tmp_x = static_cast<int>((xPos + 5.0f) * (1.0f / TILESIZE_X));
                int const tmp_y = static_cast<int>((yPos + 5.0f) * (1.0f / TILESIZE_Y));
                if (tmp_x >= 0 && tmp_x < TileEngine.LEVELSIZE_X && tmp_y >= 0 && tmp_y < TileEngine.LEVELSIZE_Y &&
                    TileEngine.TileAt(tmp_x, tmp_y).Block & BLOCKWERT_LIQUID) {
                    float off = 0;

                    if (PartikelArt == SMOKE2)
                        off = 7;

                    Lebensdauer = 0;
                    PartikelSystem.PushPartikel(xPos + 5, yPos + off, BUBBLE);
                }
            } break;

            case REGENTROPFEN:  // Disappears when wall or floor hit
            {
                // Flying out of the level?
                if (yPos > TileEngine.LEVELPIXELSIZE_Y)
                    Lebensdauer = 0;

                // Come up on the floor or clapped to the wall? Then disappear burst
                if (bl & BLOCKWERT_WAND || br & BLOCKWERT_WAND || bu & BLOCKWERT_WAND || bu & BLOCKWERT_LIQUID ||
                    bu & BLOCKWERT_PLATTFORM) {
                    Lebensdauer = 0;

                    // Create a few splashes
                    if (options_Detail >= DETAIL_HIGH)
                        for (int i = 0; i < 2; i++)
                            PartikelSystem.PushPartikel(xPos + 8, yPos + 16, WASSERTROPFEN);
                }

            } break;

            case HALSWIRBEL:
            case KAPUTTETURBINE: {
                Lebensdauer -= Timer.sync(5.0f);  // Fade out quickly
                tmp_alpha = static_cast<int>(Lebensdauer);
                AnimCount += Timer.sync(0.8f);

                while (AnimCount > TWO_PI)
                    AnimCount -= TWO_PI;
            } break;

            case DUST: {
                Lebensdauer -= Timer.sync(1.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                // Reverse direction?
                if (ySpeed < -4.0f)
                    yAcc = 0.8f;

                if (ySpeed > 4.0f)
                    yAcc = -0.8f;
            } break;

            case SCHROTT1:
            case SCHROTT2: {
                Lebensdauer -= Timer.sync(5.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                // DKS - we weren't getting our full animation
                // if (AnimPhase >= AnimEnde)
                if (AnimPhase > AnimEnde)
                    AnimPhase = 0;
            } break;

            case SCHNEEFLOCKE:  // Disappears at the lower level edge
            {
                // Reverse direction?
                if (xSpeed < -2.0f)
                    xAcc = 0.2f;

                if (xSpeed > 2.0f)
                    xAcc = -0.2f;

                // Flying out of the level?
                if (yPos > TileEngine.LEVELPIXELSIZE_Y)
                    Lebensdauer = 0;

                // Come to the ground? Then slowly sprinkle
                if (bu & BLOCKWERT_WAND || bu & BLOCKWERT_LIQUID || bu & BLOCKWERT_PLATTFORM) {
                    xSpeed = 0.0f;
                    ySpeed = 0.0f;
                    xAcc = 0.0f;
                    yAcc = 0.0f;
                }

                // Floor threads
                if (ySpeed == 0.0f) {
                    Lebensdauer -= Timer.sync(10.0f);
                    tmp_alpha = static_cast<int>(Lebensdauer);
                }

            } break;

            case SCHNEEFLOCKE_END:  // Disappears at the lower level edge
            {
                // Reverse direction?
                if (xSpeed < -2.0f)
                    xAcc = 0.1f;

                if (xSpeed > 2.0f)
                    xAcc = -0.1f;

                // Get out of the screen at the bottom?
                if (yPos > RENDERHEIGHT)
                    Lebensdauer = 0.0f;
            } break;

            default:
                break;
        }  // switch < Additive limit

    else

        switch (PartikelArt) {
                // Smoke of the flash beam, slowly getting bigger

            case BEAMSMOKE: {
                Lebensdauer -= Timer.sync(15.0f);  // Slow
                tmp_alpha = static_cast<int>(Lebensdauer);

                AnimCount += Timer.sync(3.0f);

            } break;

            case BEAMSMOKE3:
            case BEAMSMOKE4: {
                Rot += Timer.sync(RotDir);
                Lebensdauer -= Timer.sync(10.0f);  // Slow
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case BEAMSMOKE5: {
                Lebensdauer -= Timer.sync(AnimPhase);  // Slow
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case BEAMSMOKE2: {
                Lebensdauer -= Timer.sync(20.0f);  // Slow
                tmp_alpha = static_cast<int>(Lebensdauer);

                if (m_pParent != nullptr) {
                    // Adapting movement direction
                    // DKS - converted to float:
                    float absx = m_pParent->BeamX - xPos;  // Horizontal displacement
                    float absy = m_pParent->BeamY - yPos;  // Vertical displacement

                    // DKS - converted to float:
                    float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
                    speed = speed * (4 + AnimPhase * 2);                    // Speed

                    absx = speed * absx;  // Set both velocity components
                    absy = speed * absy;  // (xSpeed*ySpeed is 4)

                    xSpeed = absx;
                    ySpeed = absy;
                }
            } break;

            case SNOWFLUSH: {
                Lebensdauer -= Timer.sync(8.0f);

                // Landed in the water?
                if (TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]) & BLOCKWERT_LIQUID)
                    Lebensdauer -= Timer.sync(20.0f);

                tmp_alpha = static_cast<int>(Lebensdauer);

                Rot += Timer.sync(RotDir * 10.0f);
            } break;

            case WATERFLUSH: {
                Lebensdauer -= Timer.sync(1.5f);

                // Landed in the water?
                if (TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]) & BLOCKWERT_LIQUID ||
                    TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]) &
                        BLOCKWERT_PLATTFORM ||
                    TileEngine.BlockUnten(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt]) & BLOCKWERT_WAND)
                    Lebensdauer -= Timer.sync(4.0f);

                tmp_alpha = static_cast<int>(Lebensdauer);

                Rot += Timer.sync(RotDir * 10.0f);
            } break;

            case UFOLASERFLARE: {
                Lebensdauer -= Timer.sync(20.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case FUNKE:  // Red spark
            {
                Lebensdauer -= Timer.sync(14.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case FUNKE2:  // Green spark
            {
                Lebensdauer -= Timer.sync(16.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case LONGFUNKE: {
                Lebensdauer -= Timer.sync(12.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                // Is it in the wall?
                //
                if (yPosOld == yPos)
                    Lebensdauer -= Timer.sync(100.0f);

                if (Lebensdauer < 0.0f)
                    Lebensdauer = 0.0f;

            } break;

            case WATERFUNKE: {
                // In liquid? Then you just disappear
                if (bu & BLOCKWERT_LIQUID)
                    Lebensdauer = 0.0f;

                // Fade out gradually
                Lebensdauer -= Timer.sync(18.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case LASERFUNKE:  // Laser sparks
            {
                Lebensdauer -= Timer.sync(16.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case LASERFUNKE2:  // Laser sparks
            {
                Lebensdauer -= Timer.sync(16.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
                if (AnimPhase > AnimEnde)
                    AnimPhase = 0;
            } break;

            case PHARAOSMOKE:  // Smoke of the Pharaoh's Projectile
            {
                Lebensdauer -= Timer.sync(20.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case ROCKETSMOKE:      // Smoke from a rocket
            case ROCKETSMOKEBLUE:  // In blue
            {
                Lebensdauer -= Timer.sync(50.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case ROCKETSMOKEGREEN:  // in green
            {
                Lebensdauer -= Timer.sync(20.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case FLUGSACKSMOKE: {
                Lebensdauer -= Timer.sync(30.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case EVILFUNKE: {
                Lebensdauer -= Timer.sync(30.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case WASSERTROPFEN:  // Moving on the water surface
            {
                Lebensdauer -= Timer.sync(16.0f);  // Fade out gradually

                if (Lebensdauer > 255.0f)
                    tmp_alpha = 0;
                else
                    tmp_alpha = static_cast<int>(Lebensdauer);

                if (bu & BLOCKWERT_LIQUID && ySpeed > 0.0f)
                    Lebensdauer = 0;
            } break;

            case BUBBLE:  // Burst at the surface of the water
            {
                // Reverse direction?
                if ((xSpeed < -AnimCount && xAcc < 0.0f) || (xSpeed > AnimCount && xAcc > 0.0f))
                    xAcc *= -1;

                if (ySpeed < 0.0f) {
                    bo = TileEngine.BlockOben(xPos, yPos, xPosOld, yPosOld, PartikelRect[PartikelArt], false);
                    if (!(bo & BLOCKWERT_LIQUID) || (bo & BLOCKWERT_WAND))

                    {
                        for (int i = 0; i < 3; i++)
                            PartikelSystem.PushPartikel(xPos, yPos, WATERFUNKE);

                        // And the air bubble disappears.
                        Lebensdauer = 0;
                    }
                }
            } break;

            case LASERFLAME:  // Increasingly transparent
            case STELZFLARE: {
                Lebensdauer -= Timer.sync(50.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);

            } break;

            case SHIELD:  // Disappears after the animation has expired
            {
                Lebensdauer -= Timer.sync(20.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);

                // Adapting to Players
                xPos = m_pParent->xpos + xSpeed + 37;
                yPos = m_pParent->ypos + ySpeed + 57;

                if (m_pParent->Handlung == PlayerActionEnum::RADELN ||
                        m_pParent->Handlung == PlayerActionEnum::RADELN_FALL)
                    yPos += 30;
            } break;

            case TEXTSECRET: {
                Lebensdauer -= Timer.sync(10.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case KRINGELSECRET: {
                Lebensdauer -= Timer.sync(10.0f) + static_cast<float>(AnimPhase);
                tmp_alpha = static_cast<int>(Lebensdauer);

                xSpeed -= Timer.sync(xSpeed * 0.1f);
                ySpeed -= Timer.sync(ySpeed * 0.1f);
            } break;

            case KRINGEL: {
                Lebensdauer -= Timer.sync(20.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);

                xPos += Timer.sync(m_pParent->xspeed);
                yPos += Timer.sync(m_pParent->yspeed);

                // Recalculate direction
                //
                // DKS - converted to float:
                // calculation
                float absx = m_pParent->xpos + 35 - (xPos + 4);  // Horizontal displacement
                float absy = m_pParent->ypos + 40 - (yPos + 4);  // Vertical displacement

                // DKS - converted to float:
                float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
                speed = speed * (8 + AnimPhase);                  // Use four times the speed

                absx = speed * absx;  // Set both velocity components
                absy = speed * absy;  // (xSpeed*ySpeed is 4)

                xSpeed = absx;
                ySpeed = absy;
            } break;

            case TURBINESMOKE:  // Particles sucked into the turbine of the Metalhead Boss
            {
                Lebensdauer -= Timer.sync(10.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);

                // Recalculate direction
                //
                // DKS - converted to float:
                // calculation
                float absx = PartikelSystem.xtarget - xPos;  // Horizontal displacement
                float absy = PartikelSystem.ytarget - yPos;  // Vertical displacement

                // DKS - converted to float:
                float speed = 1.0f / sqrtf(absx * absx + absy * absy);  // Compute the distance
                speed = speed * (15 + AnimPhase * 2);             // Use four times the speed

                absx = speed * absx;  // Set both velocity components
                absy = speed * absy;  // (xSpeed*ySpeed is 4)

                xSpeed = absx;
                ySpeed = absy;
            } break;

            case MINIFLARE:  // Flare at the Lava Ball
            {
                Lebensdauer -= Timer.sync(5.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);

                if (xSpeed > 2.0f)
                    xAcc = -1.0f;
                if (xSpeed < -2.0f)
                    xAcc = 1.0f;

                if (ySpeed > 20.0f)
                    ySpeed = 20.0f;

            } break;

            case GRENADEFLARE:  // Flare hit on the grenade
            {
                Lebensdauer -= Timer.sync(20.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);
                Rot += Timer.sync(RotDir * 20.0f);

            } break;

            case EXPLOSIONFLARE:   // Flare in case of explosion
            case EXPLOSIONFLARE2:  // Flare in case of explosion
            {
                Lebensdauer -= Timer.sync(50.0f);
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case SCHLEIM:   // Small slime balls
            case SCHLEIM2:  // Smaller alien slime balls
            {
                Lebensdauer -= Timer.sync(18.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                if (AnimPhase > AnimEnde)
                    AnimPhase = 0;
            } break;

            case SHOCKEXPLOSION:  // Shock wave in player explosion
            {
                Lebensdauer -= Timer.sync(10.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
                AnimCount += Timer.sync(130.0f);
            } break;

            case SHOTFLARE:  // Lamps in the event of projectile impact
            case SHOTFLARE2: {
                Lebensdauer -= Timer.sync(100.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case EXTRACOLLECTED: {
                Lebensdauer -= Timer.sync(100.0f - static_cast<float>(AnimPhase) * 20.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                AnimCount += Timer.sync(static_cast<float>(AnimPhase) * 40.0f);
            } break;

            case DIAMANTCOLLECTED: {
                Lebensdauer -= Timer.sync(120.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                AnimCount += Timer.sync(40.0f);
            } break;

            case DRACHE_SMOKE: {
                Lebensdauer -= Timer.sync(25.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                Rot += RotDir * Timer.sync(10.0f);
            } break;

            case FIREBALL_SMOKE: {
                Lebensdauer -= Timer.sync(150.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                Rot += RotDir * Timer.sync(10.0f);
            } break;

            case LILA: {
                Lebensdauer -= Timer.sync(30.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case LASERFLARE: {
                Lebensdauer -= Timer.sync(150.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
            } break;

            case EXPLOSION_TRACE_END: {
                Lebensdauer -= Timer.sync(4.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
                if (AnimPhase > AnimEnde)  // Has the animation finished?
                    Lebensdauer = 0;       // Then the explosion disappears.

                Rot += Timer.sync(RotDir * AnimSpeed * 3.0f);

            } break;

            case LAVADUST: {
                Lebensdauer -= Timer.sync(1.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);

                // Reverse direction?
                if (xSpeed < -2.0f)
                    xAcc = 0.4f;

                if (xSpeed > 2.0f)
                    xAcc = -0.4f;
            } break;

            case EXPLOSION_MEDIUM2_ADD:
            case EXPLOSION_MEDIUM3_ADD:
            case EXPLOSION_REGULAR: {
                Lebensdauer -= Timer.sync(5.0f);  // Fade out gradually
                tmp_alpha = static_cast<int>(Lebensdauer);
                // DKS - off-by-one error:
                // if (AnimPhase >= AnimEnde)		// Has the animation finished?
                if (AnimPhase > AnimEnde)  // Has the animation finished?
                    Lebensdauer = 0;       // Then the explosion disappears.

                Rot += Timer.sync(RotDir * AnimSpeed * 10.0f);

            } break;

            case EXPLOSION_TRACE: {
                Lebensdauer -= Timer.sync(5.0f);  // Fade out gradually

                // Explosion spawnen
                AnimCount -= Timer.sync(1.0f);
                if (AnimCount < 0.0f) {
                    AnimCount = 0.4f;
                    PartikelSystem.PushPartikel(xPos + 30, yPos + 30, EXPLOSION_REGULAR);
                }
            } break;

        }  // switch >= Additive limit

    // Secure old position for collision query
    xPosOld = xPos;
    yPosOld = yPos;

    // DKS - SetAlpha() below will ensure range 0-255 is ensured
    SetAlpha(tmp_alpha);
}

// --------------------------------------------------------------------------------------
// Display particles, and only set the particle texture if it is not already set, because that brings
// Speeeeeeeeeeed ... hopefully =
// --------------------------------------------------------------------------------------

bool PartikelClass::Render() {

    // Do particles rotate?
    if (Rotate) {
        DrawMode = DrawModeEnum::ROTATED;

        clampAngle(Rot);

        DirectGraphics.SetFilterMode(true);

        int width = PartikelGrafix[PartikelArt].itsXFrameSize;
        int height = PartikelGrafix[PartikelArt].itsYFrameSize;

        // Rotation matrix
        glm::mat4x4 matRot = glm::rotate(glm::mat4x4(1.0f), DegreetoRad[static_cast<int>(Rot)], glm::vec3(0.0f, 0.0f, 1.0f));

        float x = static_cast<float>(xPos - TileEngine.XOffset);
        float y = static_cast<float>(yPos - TileEngine.YOffset);

        glm::mat4x4 matTrans, matTrans2;

        // Translate to the origin
        D3DXMatrixTranslation(&matTrans, -x - (width) / 2, -y - (height) / 2, 0.0f);

        // Undo the transform
        D3DXMatrixTranslation(&matTrans2, x + (width) / 2, y + (height) / 2, 0.0f);

        // Displacement and rotation
        matWorld = matRot * matTrans;

        // Translate back to the original position
        matWorld = matTrans2 * matWorld;
        g_matModelView = matWorld * g_matView;
#if defined(USE_GL1)
        load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif
    } else

        // Do particles not rotate?
        if (!Rotate && DrawMode != DrawModeEnum::NORMAL) {
        DrawMode = DrawModeEnum::NORMAL;

        DirectGraphics.SetFilterMode(false);

        // Restore the projection matrix
        matWorld = glm::mat4x4(1.0f);
        g_matModelView = matWorld * g_matView;
#if defined(USE_GL1)
        load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif
    }

    // Draw normal particles (from graphic)
    // DKS - Added a check to ensure we never draw without a valid animation phase, to ensure
    //      we never step outside itsPreCalcedRects boundaries
    // if (OwnDraw == false)
    if (!OwnDraw && AnimPhase <= AnimEnde) {
        // DKS - There is no need to compute this, it's already in the sprite's itsPreCalcedRects array:
        // int   xfs, yfs, xfc;
        // xfs = PartikelGrafix[PartikelArt].itsXFrameSize;
        // yfs = PartikelGrafix[PartikelArt].itsYFrameSize;
        // xfc = PartikelGrafix[PartikelArt].itsXFrameCount;
        // RECT_struct Rect;
        //// Calculate the section
        // Rect.top	= (AnimPhase/xfc) * yfs;
        // Rect.left	= (AnimPhase%xfc) * xfs;
        // Rect.right  = Rect.left + xfs;
        // Rect.bottom = Rect.top  + yfs;

        RECT_struct &Rect = PartikelGrafix[PartikelArt].itsPreCalcedRects[AnimPhase];

        // Vertex coordinates
        float l = -TileEngine.XOffset + xPos - 0.5f;                                 // Left
        float r = -TileEngine.XOffset + xPos + (Rect.right - Rect.left - 1) + 0.5f;  // Right
        float o = -TileEngine.YOffset + yPos - 0.5f;                                 // Top
        float u = -TileEngine.YOffset + yPos + (Rect.bottom - Rect.top - 1) + 0.5f;  // Bottom

        // Texture coordinates
        const auto [tl, tr, to, tu] = PartikelGrafix[PartikelArt].FrameUV(Rect);

        // DKS - Altered this code to assign to TriangleStrip directly:
        QUAD2D TriangleStrip;
        TriangleStrip.v1.color = TriangleStrip.v2.color = TriangleStrip.v3.color = TriangleStrip.v4.color =
            D3DCOLOR_RGBA(red, green, blue, alpha);

        TriangleStrip.v1.x = l;  // Top left
        TriangleStrip.v1.y = o;
        TriangleStrip.v1.tu = tl;
        TriangleStrip.v1.tv = to;

        TriangleStrip.v2.x = r;  // Top right
        TriangleStrip.v2.y = o;
        TriangleStrip.v2.tu = tr;
        TriangleStrip.v2.tv = to;

        TriangleStrip.v3.x = l;  // Bottom left
        TriangleStrip.v3.y = u;
        TriangleStrip.v3.tu = tl;
        TriangleStrip.v3.tv = tu;

        TriangleStrip.v4.x = r;  // Bottom right
        TriangleStrip.v4.y = u;
        TriangleStrip.v4.tu = tr;
        TriangleStrip.v4.tv = tu;

        if (PartikelArt != PartikelSystem.CurrentPartikelTexture) {
            DirectGraphics.SetTexture(PartikelGrafix[PartikelArt].itsTexIdx);
            PartikelSystem.CurrentPartikelTexture = PartikelArt;
        }

        // Draw the sprite
        // DKS - Altered to match new QUAD2D strips:
        DirectGraphics.RendertoBuffer(GL_TRIANGLE_STRIP, 2, &TriangleStrip);

    } else if (PartikelArt == TEXTSECRET) {
        D3DCOLOR col = D3DCOLOR_RGBA(255, 224, 64, alpha);
        pMenuFont->DrawTextCenterAlign(xPos - TileEngine.XOffset, yPos - TileEngine.YOffset, TextArray[TEXT::SECRET],
                                       col);

        PartikelSystem.CurrentPartikelTexture = -1;
    }

    // Long spark (line)
    // DKS - Added a check to ensure we never draw without a valid animation phase, to ensure
    //      we never step outside itsPreCalcedRects boundaries
    // else if (PartikelArt == EXPLOSION_TRACE_END)
    else if (PartikelArt == EXPLOSION_TRACE_END && AnimPhase <= AnimEnde) {
        D3DCOLOR col = D3DCOLOR_RGBA(255, 255, 255, static_cast<int>(Lebensdauer));
        PartikelGrafix[PartikelArt].itsRect = PartikelGrafix[PartikelArt].itsPreCalcedRects[AnimPhase];
        PartikelGrafix[PartikelArt].RenderSpriteScaledRotated(xPos, yPos, static_cast<float>(blue),
                                                              static_cast<float>(blue), Rot, col);
        PartikelSystem.CurrentPartikelTexture = EXPLOSION_TRACE_END;
    } else if (PartikelArt == LONGFUNKE || PartikelArt == WATERFUNKE) {
        DirectGraphics.SetTexture(-1);

        D3DXVECTOR2 pos, dir;

        pos.x = xPos - TileEngine.XOffset;
        pos.y = yPos - TileEngine.YOffset;
        dir.x = pos.x - xSpeed;
        dir.y = pos.y - ySpeed;

        if (PartikelArt == LONGFUNKE)
            RenderLine(dir, pos, D3DCOLOR_RGBA(255, 64, 16, static_cast<int>(Lebensdauer / 3.0f)),
                       D3DCOLOR_RGBA(255, 192, 32, static_cast<int>(Lebensdauer)));

        else if (PartikelArt == WATERFUNKE) {
            dir.x = pos.x - xSpeed * 0.5f;
            dir.y = pos.y - ySpeed * 0.5f;

            RenderLine(dir, pos,
                       D3DCOLOR_RGBA(TileEngine.ColR1, TileEngine.ColG1, TileEngine.ColB1,
                                     static_cast<int>(Lebensdauer / 3.0f)),
                       D3DCOLOR_RGBA(TileEngine.ColR2, TileEngine.ColG2, TileEngine.ColB2,
                                     static_cast<int>(Lebensdauer)));
        }

        PartikelSystem.CurrentPartikelTexture = -1;
    }

    // Cervical vertebrae or turbine of the Metalhead boss (turns, therefore extrawurred)
    else if (PartikelArt == HALSWIRBEL || PartikelArt == KAPUTTETURBINE) {
        DirectGraphics.SetTexture(PartikelGrafix[PartikelArt].itsTexIdx);

        // DKS-new rad/deg macros:
        // PartikelGrafix[PartikelArt].RenderSpriteRotated (float (xPos - TileEngine.XOffset),
        //        float (yPos - TileEngine.YOffset),
        //        AnimCount / PI * 180.0f, D3DCOLOR_RGBA(red, green, blue, alpha));
        PartikelGrafix[PartikelArt].RenderSpriteRotated(xPos - TileEngine.XOffset, yPos - TileEngine.YOffset,
                                                        RadToDeg(AnimCount), D3DCOLOR_RGBA(red, green, blue, alpha));

        PartikelSystem.CurrentPartikelTexture = PartikelArt;
    }

    // Pressure wave at the explosion of the beam
    else if (PartikelArt == BEAMSMOKE5) {
        float a = static_cast<float>(255 - alpha + 64);

        PartikelGrafix[PartikelArt].RenderSpriteScaledRotated(xPos - a / 2.0f - TileEngine.XOffset + 30,
                                                              yPos - a / 2.0f - TileEngine.YOffset + 30, a, a, Rot,
                                                              D3DCOLOR_RGBA(255, 255, 255, alpha));

        PartikelSystem.CurrentPartikelTexture = PartikelArt;
    }

    // Pressure wave at the explosion of the player
    else if (PartikelArt == SHOCKEXPLOSION) {
        // int a = 255 - alpha + 64;

        PartikelGrafix[PartikelArt].RenderSpriteScaled(
            xPos - AnimCount / 2.0f - TileEngine.XOffset, yPos - AnimCount / 2.0f - TileEngine.YOffset,
            static_cast<int>(AnimCount), static_cast<int>(AnimCount), D3DCOLOR_RGBA(red, green, blue, alpha));

        PartikelSystem.CurrentPartikelTexture = PartikelArt;
    }

    // Lights when extra collecting
    else if (PartikelArt == EXTRACOLLECTED) {
        PartikelGrafix[PartikelArt].RenderSpriteScaled(
            xPos + 16 - AnimCount / 2.0f - TileEngine.XOffset, yPos + 16 - AnimCount / 2.0f - TileEngine.YOffset,
            static_cast<int>(AnimCount), static_cast<int>(AnimCount), D3DCOLOR_RGBA(red, green, blue, alpha));

        PartikelSystem.CurrentPartikelTexture = PartikelArt;
    }

    // Lighting when collecting diamonds
    else if (PartikelArt == DIAMANTCOLLECTED) {
        DirectGraphics.SetAdditiveMode();

        PartikelGrafix[PartikelArt].RenderSpriteScaled(
            xPos + 15 - AnimCount / 2.0f - TileEngine.XOffset, yPos + 15 - AnimCount / 2.0f - TileEngine.YOffset,
            static_cast<int>(AnimCount), static_cast<int>(AnimCount), D3DCOLOR_RGBA(red, green, blue, alpha));

        PartikelSystem.CurrentPartikelTexture = PartikelArt;
    }

    // Long spark/water splash
    else if (PartikelArt == WASSER_SPRITZER || PartikelArt == WASSER_SPRITZER2) {

        int h = 100;
        int b;
        if (PartikelArt == WASSER_SPRITZER)
            b = 200 - alpha / 2;
        else
            b = static_cast<int>(AnimCount * 30.0f);

        PartikelGrafix[PartikelArt].RenderSpriteScaled(xPos - TileEngine.XOffset - b / 4,
                                                       yPos - TileEngine.YOffset - h / 2, b, h,
                                                       D3DCOLOR_RGBA(red, green, blue, alpha));

        PartikelSystem.CurrentPartikelTexture = PartikelArt;
    } else if (PartikelArt == BEAMSMOKE) {
        PartikelGrafix[PartikelArt].RenderSpriteScaledRotated(xPos - TileEngine.XOffset - AnimCount / 2.0f,
                                                              yPos - TileEngine.YOffset - AnimCount / 2.0f, AnimCount,
                                                              AnimCount, Rot, D3DCOLOR_RGBA(red, green, blue, alpha));

        PartikelSystem.CurrentPartikelTexture = PartikelArt;
    }

    return true;
}

// --------------------------------------------------------------------------------------
// Particulate system class functions
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Constructor : loading the particle graphics
// --------------------------------------------------------------------------------------

PartikelsystemClass::PartikelsystemClass() {
    MAX_PARTIKEL = 2000;
    SetParticleCount();

    ThunderAlpha = 0.0f;
    for (unsigned char &i : ThunderColor)
        i = 0;

    DrawMode = DrawModeEnum::NORMAL;
}

// DKS - PartikelsystemClass is now a static global, instead of dynamically allocated
//      pointer, so moved the loading of sprites from its constructor to this new
//      function:
void PartikelsystemClass::LoadSprites() {
    // Cartridge case
    PartikelGrafix[BULLET].LoadImage("bullet.png", 8, 8, 8, 8, 1, 1);
    PartikelRect[BULLET].left = 2;
    PartikelRect[BULLET].right = 6;
    PartikelRect[BULLET].top = 2;
    PartikelRect[BULLET].bottom = 6;

    // Cartridge case from the skeletor
    PartikelGrafix[BULLET_SKELETOR].LoadImage("skeletor_bullet.png", 15, 6, 15, 6, 1, 1);
    PartikelRect[BULLET_SKELETOR].left = 2;
    PartikelRect[BULLET_SKELETOR].right = 13;
    PartikelRect[BULLET_SKELETOR].top = 1;
    PartikelRect[BULLET_SKELETOR].bottom = 5;

    // Glass fragments
    PartikelGrafix[GLASSPLITTER].LoadImage("glassplitter.png", 100, 80, 20, 20, 5, 4);
    PartikelRect[GLASSPLITTER].left = 8;
    PartikelRect[GLASSPLITTER].right = 12;
    PartikelRect[GLASSPLITTER].top = 8;
    PartikelRect[GLASSPLITTER].bottom = 12;

    // Medium explosion
    PartikelGrafix[EXPLOSION_MEDIUM].LoadImage("explosion-medium.png", 300, 240, 60, 60, 5, 4);
    PartikelRect[EXPLOSION_MEDIUM].left = 0;
    PartikelRect[EXPLOSION_MEDIUM].right = 60;
    PartikelRect[EXPLOSION_MEDIUM].top = 0;
    PartikelRect[EXPLOSION_MEDIUM].bottom = 60;

    // Mean explosion2
    PartikelGrafix[EXPLOSION_MEDIUM2].LoadImage("explosion-medium2.png", 300, 240, 60, 60, 5, 4);
    PartikelRect[EXPLOSION_MEDIUM2].left = 0;
    PartikelRect[EXPLOSION_MEDIUM2].right = 60;
    PartikelRect[EXPLOSION_MEDIUM2].top = 0;
    PartikelRect[EXPLOSION_MEDIUM2].bottom = 60;

    // Mean explosion2
    PartikelGrafix[EXPLOSION_MEDIUM2_ADD].LoadImage("explosion-medium2.png", 300, 240, 60, 60, 5, 4);
    PartikelRect[EXPLOSION_MEDIUM2_ADD].left = 0;
    PartikelRect[EXPLOSION_MEDIUM2_ADD].right = 60;
    PartikelRect[EXPLOSION_MEDIUM2_ADD].top = 0;
    PartikelRect[EXPLOSION_MEDIUM2_ADD].bottom = 60;

    // Average explosion3
    // DKS - This now uses explosion-medium.png just like EXPLOSION_MEDIUM does, because their
    //      image files were 100% identical. Saves a bit of VRAM with the new intelligent
    //      TexturesystemClass I added, as it shares identical textures between sprites.
    // PartikelGrafix[EXPLOSION_MEDIUM3].LoadImage("explosion-medium3.png", 300, 240, 60, 60, 5, 4);
    PartikelGrafix[EXPLOSION_MEDIUM3].LoadImage("explosion-medium.png", 300, 240, 60, 60, 5, 4);
    PartikelRect[EXPLOSION_MEDIUM3].left = 0;
    PartikelRect[EXPLOSION_MEDIUM3].right = 60;
    PartikelRect[EXPLOSION_MEDIUM3].top = 0;
    PartikelRect[EXPLOSION_MEDIUM3].bottom = 60;

    // Average explosion3
    // DKS - See note directly above
    // PartikelGrafix[EXPLOSION_MEDIUM3_ADD].LoadImage("explosion-medium3.png", 300, 240, 60, 60, 5, 4);
    PartikelGrafix[EXPLOSION_MEDIUM3_ADD].LoadImage("explosion-medium.png", 300, 240, 60, 60, 5, 4);
    PartikelRect[EXPLOSION_MEDIUM3_ADD].left = 0;
    PartikelRect[EXPLOSION_MEDIUM3_ADD].right = 60;
    PartikelRect[EXPLOSION_MEDIUM3_ADD].top = 0;
    PartikelRect[EXPLOSION_MEDIUM3_ADD].bottom = 60;

    // Green explosion
    PartikelGrafix[EXPLOSION_GREEN].LoadImage("explosion-green.png", 300, 300, 60, 60, 5, 5);
    PartikelRect[EXPLOSION_GREEN].left = 0;
    PartikelRect[EXPLOSION_GREEN].right = 60;
    PartikelRect[EXPLOSION_GREEN].top = 0;
    PartikelRect[EXPLOSION_GREEN].bottom = 60;

    // Alien Explosion
    PartikelGrafix[EXPLOSION_ALIEN].LoadImage("alienexplosion.png", 300, 300, 60, 60, 5, 5);
    PartikelRect[EXPLOSION_ALIEN].left = 0;
    PartikelRect[EXPLOSION_ALIEN].right = 60;
    PartikelRect[EXPLOSION_ALIEN].top = 0;
    PartikelRect[EXPLOSION_ALIEN].bottom = 60;

    // Large explosion
    // DKS - Corrected dimensions from 512x512 to 500x400, to match actual image file:
    //      Also corrected yfc from 5 to 4 here:
    PartikelGrafix[EXPLOSION_BIG].LoadImage("explosion-big.png", 500, 400, 100, 100, 5, 4);
    PartikelRect[EXPLOSION_BIG].left = 0;
    PartikelRect[EXPLOSION_BIG].right = 100;
    PartikelRect[EXPLOSION_BIG].top = 0;
    PartikelRect[EXPLOSION_BIG].bottom = 100;

    // Large explosion
    PartikelGrafix[EXPLOSION_GIANT].LoadImage("explosion-big2.png", 480, 480, 120, 120, 4, 4);
    PartikelRect[EXPLOSION_GIANT].left = 0;
    PartikelRect[EXPLOSION_GIANT].right = 120;
    PartikelRect[EXPLOSION_GIANT].top = 0;
    PartikelRect[EXPLOSION_GIANT].bottom = 120;

    // Explosions Trace
    PartikelGrafix[EXPLOSION_TRACE].LoadImage("explosion-trace.png", 120, 120, 120, 120, 1, 1);
    PartikelRect[EXPLOSION_TRACE].left = 0;
    PartikelRect[EXPLOSION_TRACE].right = 120;
    PartikelRect[EXPLOSION_TRACE].top = 0;
    PartikelRect[EXPLOSION_TRACE].bottom = 120;

    // Small blue explosion
    PartikelGrafix[BLUE_EXPLOSION].LoadImage("blue-explosion.png", 96, 72, 24, 24, 4, 3);
    PartikelRect[BLUE_EXPLOSION].left = 0;
    PartikelRect[BLUE_EXPLOSION].right = 24;
    PartikelRect[BLUE_EXPLOSION].top = 0;
    PartikelRect[BLUE_EXPLOSION].bottom = 24;

    // Giant large explosion
    PartikelGrafix[EXPLOSION_GIGA].LoadImage("explosion-giga.png", 1000, 800, 200, 200, 5, 4);
    PartikelRect[EXPLOSION_GIGA].left = 0;
    PartikelRect[EXPLOSION_GIGA].right = 200;
    PartikelRect[EXPLOSION_GIGA].top = 0;
    PartikelRect[EXPLOSION_GIGA].bottom = 200;

    // Small animated splitter
    PartikelGrafix[SPLITTER].LoadImage("splitter.png", 32, 32, 8, 8, 4, 4);
    PartikelRect[SPLITTER].left = 0;
    PartikelRect[SPLITTER].right = 8;
    PartikelRect[SPLITTER].top = 0;
    PartikelRect[SPLITTER].bottom = 8;

    // Scraps of a Broken Piranha
    PartikelGrafix[PIRANHATEILE].LoadImage("piranhateile.png", 100, 16, 20, 16, 5, 1);
    PartikelRect[PIRANHATEILE].left = 0;
    PartikelRect[PIRANHATEILE].right = 20;
    PartikelRect[PIRANHATEILE].top = 0;
    PartikelRect[PIRANHATEILE].bottom = 16;

    // Scraps of a broken giant piranha
    PartikelGrafix[PIRANHATEILE2].LoadImage("piranhateile2.png", 240, 180, 120, 90, 2, 2);
    PartikelRect[PIRANHATEILE2].left = 0;
    PartikelRect[PIRANHATEILE2].right = 120;
    PartikelRect[PIRANHATEILE2].top = 0;
    PartikelRect[PIRANHATEILE2].bottom = 90;

    // Blood of a Broken Piranha
    PartikelGrafix[PIRANHABLUT].LoadImage("piranhablut.png", 160, 40, 40, 40, 4, 1);
    PartikelRect[PIRANHABLUT].left = 0;
    PartikelRect[PIRANHABLUT].right = 40;
    PartikelRect[PIRANHABLUT].top = 0;
    PartikelRect[PIRANHABLUT].bottom = 40;

    // Blood of a Broken Made
    PartikelGrafix[MADEBLUT].LoadImage("madeblut.png", 48, 12, 12, 12, 4, 1);
    PartikelRect[MADEBLUT].left = 0;
    PartikelRect[MADEBLUT].right = 12;
    PartikelRect[MADEBLUT].top = 0;
    PartikelRect[MADEBLUT].bottom = 12;

    // Water drops coming from the spawner
    PartikelGrafix[SPAWNDROP].LoadImage("tropfen.png", 5, 5, 5, 5, 1, 1);
    PartikelRect[SPAWNDROP].left = 0;
    PartikelRect[SPAWNDROP].right = 5;
    PartikelRect[SPAWNDROP].top = 0;
    PartikelRect[SPAWNDROP].bottom = 5;

    // Sheet
    PartikelGrafix[BLATT].LoadImage("blatt.png", 32, 10, 16, 10, 2, 1);
    PartikelRect[BLATT].left = 0;
    PartikelRect[BLATT].right = 16;
    PartikelRect[BLATT].top = 0;
    PartikelRect[BLATT].bottom = 8;

    // Sheet 2
    PartikelGrafix[BLATT2].LoadImage("blatt.png", 32, 10, 16, 10, 2, 1);
    PartikelRect[BLATT2].left = 0;
    PartikelRect[BLATT2].right = 16;
    PartikelRect[BLATT2].top = 0;
    PartikelRect[BLATT2].bottom = 8;

    // Waspennest after launch
    PartikelGrafix[NESTLUFT].LoadImage("nest.png", 43, 60, 43, 60, 1, 1);
    PartikelRect[NESTLUFT].left = 0;
    PartikelRect[NESTLUFT].right = 43;
    PartikelRect[NESTLUFT].top = 0;
    PartikelRect[NESTLUFT].bottom = 60;

    // Rock splitter
    PartikelGrafix[ROCKSPLITTER].LoadImage("rocksplitter.png", 96, 48, 24, 24, 4, 2);
    PartikelRect[ROCKSPLITTER].left = 0;
    PartikelRect[ROCKSPLITTER].right = 24;
    PartikelRect[ROCKSPLITTER].top = 0;
    PartikelRect[ROCKSPLITTER].bottom = 24;

    // Small rock splinters
    PartikelGrafix[ROCKSPLITTERSMALL].LoadImage("rocksplittersmall.png", 48, 24, 12, 12, 4, 2);
    PartikelRect[ROCKSPLITTERSMALL].left = 0;
    PartikelRect[ROCKSPLITTERSMALL].right = 12;
    PartikelRect[ROCKSPLITTERSMALL].top = 0;
    PartikelRect[ROCKSPLITTERSMALL].bottom = 12;

    // small stalagtite splitters
    PartikelGrafix[ROCKSPLITTERSMALLBLUE].LoadImage("rocksplittersmallblue.png", 48, 24, 12, 12, 4, 2);
    PartikelRect[ROCKSPLITTERSMALLBLUE].left = 0;
    PartikelRect[ROCKSPLITTERSMALLBLUE].right = 12;
    PartikelRect[ROCKSPLITTERSMALLBLUE].top = 0;
    PartikelRect[ROCKSPLITTERSMALLBLUE].bottom = 12;

    // Spinning splinters
    PartikelGrafix[SPIDERSPLITTER].LoadImage("spidersplitter.png", 64, 64, 16, 16, 4, 4);
    PartikelRect[SPIDERSPLITTER].left = 2;
    PartikelRect[SPIDERSPLITTER].right = 14;
    PartikelRect[SPIDERSPLITTER].top = 2;
    PartikelRect[SPIDERSPLITTER].bottom = 14;

    PartikelGrafix[SPIDERSPLITTER2].LoadImage("spidersplitter2.png", 64, 64, 16, 16, 4, 4);
    PartikelRect[SPIDERSPLITTER2].left = 2;
    PartikelRect[SPIDERSPLITTER2].right = 14;
    PartikelRect[SPIDERSPLITTER2].top = 2;
    PartikelRect[SPIDERSPLITTER2].bottom = 14;

    // Spider grenade
    PartikelGrafix[SPIDERGRENADE].LoadImage("spidergrenade.png", 64, 16, 16, 16, 4, 1);
    PartikelRect[SPIDERGRENADE].left = 0;
    PartikelRect[SPIDERGRENADE].right = 16;
    PartikelRect[SPIDERGRENADE].top = 0;
    PartikelRect[SPIDERGRENADE].bottom = 16;

    // Shadow of Evil Hurrican
    PartikelGrafix[EVILSMOKE].LoadImage("evil-smoke.png", 70, 80, 70, 80, 1, 1);
    PartikelRect[EVILSMOKE].left = 0;
    PartikelRect[EVILSMOKE].right = 70;
    PartikelRect[EVILSMOKE].top = 0;
    PartikelRect[EVILSMOKE].bottom = 80;
    PartikelGrafix[EVILSMOKE2].LoadImage("evil-smoke2.png", 70, 80, 70, 80, 1, 1);
    PartikelRect[EVILSMOKE2].left = 0;
    PartikelRect[EVILSMOKE2].right = 70;
    PartikelRect[EVILSMOKE2].top = 0;
    PartikelRect[EVILSMOKE2].bottom = 80;

    // Stelt of a stilt walker
    PartikelGrafix[STELZE].LoadImage("stelze.png", 400, 200, 100, 100, 4, 2);
    PartikelRect[STELZE].left = 30;
    PartikelRect[STELZE].right = 70;
    PartikelRect[STELZE].top = 30;
    PartikelRect[STELZE].bottom = 70;

    // Head of a stilt walker
    PartikelGrafix[STELZHEAD].LoadImage("stelzhead.png", 64, 60, 64, 60, 1, 1);
    PartikelRect[STELZHEAD].left = 0;
    PartikelRect[STELZHEAD].right = 64;
    PartikelRect[STELZHEAD].top = 0;
    PartikelRect[STELZHEAD].bottom = 60;

    // Smoke2
    PartikelGrafix[SMOKE2].LoadImage("smoke2.png", 24, 24, 24, 24, 1, 1);
    PartikelRect[SMOKE2].left = 0;
    PartikelRect[SMOKE2].right = 24;
    PartikelRect[SMOKE2].top = 0;
    PartikelRect[SMOKE2].bottom = 24;

    // Smoke3
    PartikelGrafix[SMOKE3].LoadImage("smoke2.png", 24, 24, 24, 24, 1, 1);
    PartikelRect[SMOKE3].left = 0;
    PartikelRect[SMOKE3].right = 24;
    PartikelRect[SMOKE3].top = 0;
    PartikelRect[SMOKE3].bottom = 24;

    // Large smoke plume
    PartikelGrafix[SMOKEBIG].LoadImage("smokebig.png", 240, 60, 60, 60, 4, 1);
    PartikelRect[SMOKEBIG].left = 0;
    PartikelRect[SMOKEBIG].right = 60;
    PartikelRect[SMOKEBIG].top = 0;
    PartikelRect[SMOKEBIG].bottom = 60;

    // Large smoke plume
    PartikelGrafix[SMOKEBIG2].LoadImage("smokebig.png", 240, 60, 60, 60, 4, 1);
    PartikelRect[SMOKEBIG2].left = 0;
    PartikelRect[SMOKEBIG2].right = 60;
    PartikelRect[SMOKEBIG2].top = 0;
    PartikelRect[SMOKEBIG2].bottom = 60;

    // Large smoke plume
    PartikelGrafix[SMOKEBIG_OUTTRO].LoadImage("smokebig.png", 240, 60, 60, 60, 4, 1);
    PartikelRect[SMOKEBIG_OUTTRO].left = 0;
    PartikelRect[SMOKEBIG_OUTTRO].right = 60;
    PartikelRect[SMOKEBIG_OUTTRO].top = 0;
    PartikelRect[SMOKEBIG_OUTTRO].bottom = 60;

    // Lightning beam smoke
    PartikelGrafix[BEAMSMOKE].LoadImage("beamsmoke.png", 24, 24, 24, 24, 1, 1);
    PartikelRect[BEAMSMOKE].left = 0;
    PartikelRect[BEAMSMOKE].right = 24;
    PartikelRect[BEAMSMOKE].top = 0;
    PartikelRect[BEAMSMOKE].bottom = 24;

    // Lightning beam smoke
    PartikelGrafix[BEAMSMOKE4].LoadImage("beamsmoke.png", 24, 24, 24, 24, 1, 1);
    PartikelRect[BEAMSMOKE4].left = 0;
    PartikelRect[BEAMSMOKE4].right = 24;
    PartikelRect[BEAMSMOKE4].top = 0;
    PartikelRect[BEAMSMOKE4].bottom = 24;

    // Smoke when charging the flash beam
    PartikelGrafix[BEAMSMOKE2].LoadImage("beamsmoke2.png", 24, 8, 8, 8, 3, 1);
    PartikelRect[BEAMSMOKE2].left = 0;
    PartikelRect[BEAMSMOKE2].right = 8;
    PartikelRect[BEAMSMOKE2].top = 0;
    PartikelRect[BEAMSMOKE2].bottom = 8;

    // Smoke when charging the flash beam
    PartikelGrafix[BEAMSMOKE3].LoadImage("beamsmoke2.png", 24, 8, 8, 8, 3, 1);
    PartikelRect[BEAMSMOKE3].left = 0;
    PartikelRect[BEAMSMOKE3].right = 8;
    PartikelRect[BEAMSMOKE3].top = 0;
    PartikelRect[BEAMSMOKE3].bottom = 8;

    // Pressure wave at the explosion of the beam
    PartikelGrafix[BEAMSMOKE5].LoadImage("beamsmoke5.png", 64, 64, 64, 64, 1, 1);
    PartikelRect[BEAMSMOKE5].left = 0;
    PartikelRect[BEAMSMOKE5].right = 64;
    PartikelRect[BEAMSMOKE5].top = 0;
    PartikelRect[BEAMSMOKE5].bottom = 64;

    // Snowstorms
    PartikelGrafix[SNOWFLUSH].LoadImage("snowflush.png", 32, 32, 32, 32, 1, 1);
    PartikelRect[SNOWFLUSH].left = 0;
    PartikelRect[SNOWFLUSH].right = 32;
    PartikelRect[SNOWFLUSH].top = 0;
    PartikelRect[SNOWFLUSH].bottom = 32;

    // Waterfall Steam
    PartikelGrafix[WATERFLUSH].LoadImage("snowflush.png", 32, 32, 32, 32, 1, 1);
    PartikelRect[WATERFLUSH].left = 0;
    PartikelRect[WATERFLUSH].right = 32;
    PartikelRect[WATERFLUSH].top = 0;
    PartikelRect[WATERFLUSH].bottom = 32;

    // Ufo Laser Flare
    PartikelGrafix[UFOLASERFLARE].LoadImage("ufolaserflare.png", 160, 160, 160, 160, 1, 1);
    PartikelRect[UFOLASERFLARE].left = 0;
    PartikelRect[UFOLASERFLARE].right = 160;
    PartikelRect[UFOLASERFLARE].top = 0;
    PartikelRect[UFOLASERFLARE].bottom = 160;

    // Additive particles
    //
    // Red spark
    PartikelGrafix[FUNKE].LoadImage("funke.png", 3, 3, 3, 3, 1, 1);
    PartikelRect[FUNKE].left = 0;
    PartikelRect[FUNKE].right = 3;
    PartikelRect[FUNKE].top = 0;
    PartikelRect[FUNKE].bottom = 2;

    // Long spark
    PartikelGrafix[LONGFUNKE].LoadImage("funke.png", 3, 3, 3, 3, 1, 1);
    PartikelRect[LONGFUNKE].left = 0;
    PartikelRect[LONGFUNKE].right = 3;
    PartikelRect[LONGFUNKE].top = 0;
    PartikelRect[LONGFUNKE].bottom = 2;

    // Water sparks
    PartikelRect[WATERFUNKE].left = 0;
    PartikelRect[WATERFUNKE].right = 3;
    PartikelRect[WATERFUNKE].top = 0;
    PartikelRect[WATERFUNKE].bottom = 2;

    // Green spark
    PartikelGrafix[FUNKE2].LoadImage("funke2.png", 3, 3, 3, 3, 1, 1);
    PartikelRect[FUNKE2].left = 0;
    PartikelRect[FUNKE2].right = 3;
    PartikelRect[FUNKE2].top = 0;
    PartikelRect[FUNKE2].bottom = 2;

    // Laser spark
    PartikelGrafix[LASERFUNKE].LoadImage("laserfunke.png", 9, 9, 9, 9, 1, 1);
    PartikelRect[LASERFUNKE].left = 0;
    PartikelRect[LASERFUNKE].right = 9;
    PartikelRect[LASERFUNKE].top = 0;
    PartikelRect[LASERFUNKE].bottom = 9;

    // Laser spark 2
    PartikelGrafix[LASERFUNKE2].LoadImage("laserfunke2.png", 27, 9, 9, 9, 3, 1);
    PartikelRect[LASERFUNKE2].left = 0;
    PartikelRect[LASERFUNKE2].right = 9;
    PartikelRect[LASERFUNKE2].top = 0;
    PartikelRect[LASERFUNKE2].bottom = 9;

    // Smoke cloud
    PartikelGrafix[SMOKE].LoadImage("smoke.png", 30, 30, 30, 30, 1, 1);
    PartikelRect[SMOKE].left = 0;
    PartikelRect[SMOKE].right = 30;
    PartikelRect[SMOKE].top = 0;
    PartikelRect[SMOKE].bottom = 30;

    // Smoke for the Pharaoh Projectile
    PartikelGrafix[PHARAOSMOKE].LoadImage("pharaosmoke.png", 12, 12, 12, 12, 1, 1);
    PartikelRect[PHARAOSMOKE].left = 0;
    PartikelRect[PHARAOSMOKE].right = 12;
    PartikelRect[PHARAOSMOKE].top = 0;
    PartikelRect[PHARAOSMOKE].bottom = 12;

    // Smoke from a rocket
    PartikelGrafix[ROCKETSMOKE].LoadImage("rocketsmoke.png", 12, 12, 12, 12, 1, 1);
    PartikelRect[ROCKETSMOKE].left = 0;
    PartikelRect[ROCKETSMOKE].right = 12;
    PartikelRect[ROCKETSMOKE].top = 0;
    PartikelRect[ROCKETSMOKE].bottom = 12;

    // Smoke of a rocket in blue
    PartikelGrafix[ROCKETSMOKEBLUE].LoadImage("rocketsmokeblue.png", 12, 12, 12, 12, 1, 1);
    PartikelRect[ROCKETSMOKEBLUE].left = 0;
    PartikelRect[ROCKETSMOKEBLUE].right = 12;
    PartikelRect[ROCKETSMOKEBLUE].top = 0;
    PartikelRect[ROCKETSMOKEBLUE].bottom = 12;

    // Smoke from a rocket in green
    PartikelGrafix[ROCKETSMOKEGREEN].LoadImage("rocketsmokegreen.png", 12, 12, 12, 12, 1, 1);
    PartikelRect[ROCKETSMOKEGREEN].left = 0;
    PartikelRect[ROCKETSMOKEGREEN].right = 12;
    PartikelRect[ROCKETSMOKEGREEN].top = 0;
    PartikelRect[ROCKETSMOKEGREEN].bottom = 12;

    // Smoke from the airbag
    PartikelGrafix[FLUGSACKSMOKE].LoadImage("flugsacksmoke.png", 64, 64, 16, 16, 4, 4);
    PartikelRect[FLUGSACKSMOKE].left = 0;
    PartikelRect[FLUGSACKSMOKE].right = 16;
    PartikelRect[FLUGSACKSMOKE].top = 0;
    PartikelRect[FLUGSACKSMOKE].bottom = 16;

    // Spark of Evil Blitz
    PartikelGrafix[EVILFUNKE].LoadImage("evilfunke.png", 8, 8, 8, 8, 1, 1);
    PartikelRect[EVILFUNKE].left = 0;
    PartikelRect[EVILFUNKE].right = 8;
    PartikelRect[EVILFUNKE].top = 0;
    PartikelRect[EVILFUNKE].bottom = 8;

    // Water drops
    PartikelGrafix[WASSERTROPFEN].LoadImage("tropfen2.png", 3, 3, 3, 3, 1, 1);
    PartikelRect[WASSERTROPFEN].left = 0;
    PartikelRect[WASSERTROPFEN].right = 3;
    PartikelRect[WASSERTROPFEN].top = 0;
    PartikelRect[WASSERTROPFEN].bottom = 3;

    // Acid drops
    PartikelGrafix[WASSERTROPFEN2].LoadImage("wassertropfen2.png", 16, 4, 4, 4, 4, 1);
    PartikelRect[WASSERTROPFEN2].left = 0;
    PartikelRect[WASSERTROPFEN2].right = 4;
    PartikelRect[WASSERTROPFEN2].top = 0;
    PartikelRect[WASSERTROPFEN2].bottom = 4;

    // Luminous effect for the crawler laser
    PartikelGrafix[LASERFLAME].LoadImage("laserflame.png", 48, 48, 48, 48, 1, 1);
    PartikelRect[LASERFLAME].left = 0;
    PartikelRect[LASERFLAME].right = 48;
    PartikelRect[LASERFLAME].top = 0;
    PartikelRect[LASERFLAME].bottom = 48;

    // air bubble
    PartikelGrafix[BUBBLE].LoadImage("bubble.png", 6, 6, 6, 6, 1, 1);
    PartikelRect[BUBBLE].left = 0;
    PartikelRect[BUBBLE].right = 6;
    PartikelRect[BUBBLE].top = 0;
    PartikelRect[BUBBLE].bottom = 6;

    // Snowflakes
    PartikelGrafix[SCHNEEFLOCKE].LoadImage("snow.png", 30, 10, 10, 10, 3, 1);
    PartikelRect[SCHNEEFLOCKE].left = 0;
    PartikelRect[SCHNEEFLOCKE].right = 10;
    PartikelRect[SCHNEEFLOCKE].top = 0;
    PartikelRect[SCHNEEFLOCKE].bottom = 3;

    // Snowflakes
    PartikelGrafix[SCHNEEFLOCKE_END].LoadImage("snow.png", 30, 10, 10, 10, 3, 1);
    PartikelRect[SCHNEEFLOCKE_END].left = 0;
    PartikelRect[SCHNEEFLOCKE_END].right = 10;
    PartikelRect[SCHNEEFLOCKE_END].top = 0;
    PartikelRect[SCHNEEFLOCKE_END].bottom = 3;

    // HurriParts
    // DKS - Corrected xfs parameter from 32 to 31, to match actual image file:
    PartikelGrafix[HURRITEILE].LoadImage("p1_hurri-teile.png", 217, 32, 31, 32, 7, 1);
    PartikelRect[HURRITEILE].left = 10;
    PartikelRect[HURRITEILE].right = 22;
    PartikelRect[HURRITEILE].top = 10;
    PartikelRect[HURRITEILE].bottom = 22;

    // HurriParts for Player 2
    // DKS - Player 2 sprite is blue, so I added separate particles and particle art for them
    //      that are colored blue, using some unused space between particles 86-100
    PartikelGrafix[HURRITEILE_P2].LoadImage("p2_hurri-teile.png", 217, 32, 31, 32, 7, 1);
    PartikelRect[HURRITEILE_P2].left = 10;
    PartikelRect[HURRITEILE_P2].right = 22;
    PartikelRect[HURRITEILE_P2].top = 10;
    PartikelRect[HURRITEILE_P2].bottom = 22;

    // Small blue boulder
    PartikelGrafix[BOULDER_SMALL].LoadImage("boulder_small.png", 60, 33, 12, 11, 5, 3);
    PartikelRect[BOULDER_SMALL].left = 0;
    PartikelRect[BOULDER_SMALL].right = 12;
    PartikelRect[BOULDER_SMALL].top = 0;
    PartikelRect[BOULDER_SMALL].bottom = 11;

    // The water splash when the player hops out of the water
    PartikelGrafix[WASSER_SPRITZER].LoadImage("wasserspritzer.png", 64, 128, 40, 128, 1, 1);
    PartikelRect[WASSER_SPRITZER].left = 0;
    PartikelRect[WASSER_SPRITZER].right = 40;
    PartikelRect[WASSER_SPRITZER].top = 0;
    PartikelRect[WASSER_SPRITZER].bottom = 128;

    // The water splash when the player hops into the water
    // DKS - Corrected dimensions from 40x142 to 64x128, to match actual image file:
    //      NOTE: This particle type does not appear to be used, looking at Player.cpp
    PartikelGrafix[WASSER_SPRITZER2].LoadImage("wasserspritzer.png", 64, 128, 40, 142, 1, 1);
    PartikelRect[WASSER_SPRITZER2].left = 0;
    PartikelRect[WASSER_SPRITZER2].right = 64;
    PartikelRect[WASSER_SPRITZER2].top = 0;
    PartikelRect[WASSER_SPRITZER2].bottom = 128;

    // Scrap of Lava Crab
    PartikelGrafix[LAVAKRABBE_KOPF].LoadImage("lavakrabbe_teile.png", 80, 40, 40, 40, 2, 1);
    PartikelRect[LAVAKRABBE_KOPF].left = 12;
    PartikelRect[LAVAKRABBE_KOPF].right = 28;
    PartikelRect[LAVAKRABBE_KOPF].top = 12;
    PartikelRect[LAVAKRABBE_KOPF].bottom = 28;

    // Spider-pieces
    PartikelGrafix[SPIDERPARTS].LoadImage("spiderparts.png", 192, 40, 48, 40, 4, 1);
    PartikelRect[SPIDERPARTS].left = 0;
    PartikelRect[SPIDERPARTS].right = 48;
    PartikelRect[SPIDERPARTS].top = 0;
    PartikelRect[SPIDERPARTS].bottom = 36;

    // Chain parts
    PartikelGrafix[KETTENTEILE].LoadImage("kettenteile.png", 126, 50, 42, 50, 3, 1);
    PartikelRect[KETTENTEILE].left = 10;
    PartikelRect[KETTENTEILE].right = 40;
    PartikelRect[KETTENTEILE].top = 10;
    PartikelRect[KETTENTEILE].bottom = 32;

    // Chain parts 4
    PartikelGrafix[KETTENTEILE4].LoadImage("kettenteil2.png", 11, 21, 11, 21, 1, 1);
    PartikelRect[KETTENTEILE4].left = 0;
    PartikelRect[KETTENTEILE4].right = 11;
    PartikelRect[KETTENTEILE4].top = 0;
    PartikelRect[KETTENTEILE4].bottom = 21;

    // Raindrops
    PartikelGrafix[REGENTROPFEN].LoadImage("rain.png", 16, 32, 16, 32, 1, 1);
    PartikelRect[REGENTROPFEN].left = 0;
    PartikelRect[REGENTROPFEN].right = 16;
    PartikelRect[REGENTROPFEN].top = 0;
    PartikelRect[REGENTROPFEN].bottom = 28;

    // Protective shield
    PartikelGrafix[SHIELD].LoadImage("shield.png", 48, 48, 48, 48, 1, 1);
    PartikelRect[SHIELD].left = 0;
    PartikelRect[SHIELD].right = 48;
    PartikelRect[SHIELD].top = 0;
    PartikelRect[SHIELD].bottom = 48;

    // Smoke of the All-Round Shot of Evil Hurrican
    PartikelGrafix[EVILROUNDSMOKE].LoadImage("evilroundsmoke.png", 12, 12, 12, 12, 1, 1);
    PartikelRect[EVILROUNDSMOKE].left = 0;
    PartikelRect[EVILROUNDSMOKE].right = 12;
    PartikelRect[EVILROUNDSMOKE].top = 0;
    PartikelRect[EVILROUNDSMOKE].bottom = 12;

    // Luminous effect for the stilsack laser
    PartikelGrafix[STELZFLARE].LoadImage("giantspiderflare.png", 128, 128, 128, 128, 1, 1);
    PartikelRect[STELZFLARE].left = 0;
    PartikelRect[STELZFLARE].right = 128;
    PartikelRect[STELZFLARE].top = 0;
    PartikelRect[STELZFLARE].bottom = 128;

    // Loading rings
    PartikelGrafix[KRINGELSECRET].LoadImage("kringel.png", 48, 12, 12, 12, 4, 1);
    PartikelRect[KRINGELSECRET].left = 0;
    PartikelRect[KRINGELSECRET].right = 12;
    PartikelRect[KRINGELSECRET].top = 0;
    PartikelRect[KRINGELSECRET].bottom = 12;

    // Loading rings
    PartikelGrafix[KRINGEL].LoadImage("kringel.png", 48, 12, 12, 12, 4, 1);
    PartikelRect[KRINGEL].left = 0;
    PartikelRect[KRINGEL].right = 12;
    PartikelRect[KRINGEL].top = 0;
    PartikelRect[KRINGEL].bottom = 12;

    // Fog loading
    PartikelGrafix[FOG].LoadImage("dust.png", 30, 10, 10, 10, 3, 1);
    PartikelRect[FOG].left = 0;
    PartikelRect[FOG].right = 10;
    PartikelRect[FOG].top = 0;
    PartikelRect[FOG].bottom = 10;

    // Particulates for the turbine
    PartikelGrafix[TURBINESMOKE].LoadImage("turbinesmoke.png", 24, 8, 8, 8, 3, 1);
    PartikelRect[TURBINESMOKE].left = 0;
    PartikelRect[TURBINESMOKE].right = 8;
    PartikelRect[TURBINESMOKE].top = 0;
    PartikelRect[TURBINESMOKE].bottom = 8;

    // MiniFlare
    PartikelGrafix[MINIFLARE].LoadImage("miniflare.png", 32, 32, 32, 32, 1, 1);
    PartikelRect[MINIFLARE].left = 0;
    PartikelRect[MINIFLARE].right = 32;
    PartikelRect[MINIFLARE].top = 0;
    PartikelRect[MINIFLARE].bottom = 32;

    // Lamps in case of grenade impact
    PartikelGrafix[GRENADEFLARE].LoadImage("grenadeflare.png", 256, 256, 256, 256, 1, 1);
    PartikelRect[GRENADEFLARE].left = 0;
    PartikelRect[GRENADEFLARE].right = 256;
    PartikelRect[GRENADEFLARE].top = 0;
    PartikelRect[GRENADEFLARE].bottom = 256;

    // Lamps in case of explosion
    PartikelGrafix[EXPLOSIONFLARE].LoadImage("lavaflare.png", 120, 120, 120, 120, 1, 1);
    PartikelRect[EXPLOSIONFLARE].left = 0;
    PartikelRect[EXPLOSIONFLARE].right = 120;
    PartikelRect[EXPLOSIONFLARE].top = 0;
    PartikelRect[EXPLOSIONFLARE].bottom = 120;

    // Lamps in case of explosion2
    PartikelGrafix[EXPLOSIONFLARE2].LoadImage("lavaflare.png", 120, 120, 120, 120, 1, 1);
    PartikelRect[EXPLOSIONFLARE2].left = 0;
    PartikelRect[EXPLOSIONFLARE2].right = 120;
    PartikelRect[EXPLOSIONFLARE2].top = 0;
    PartikelRect[EXPLOSIONFLARE2].bottom = 120;

    // Loading the cervical vertebrae of MetalHead
    PartikelGrafix[HALSWIRBEL].LoadImage("metalhead_halsteil.png", 64, 16, 64, 16, 1, 1);
    PartikelRect[HALSWIRBEL].left = 0;
    PartikelRect[HALSWIRBEL].right = 64;
    PartikelRect[HALSWIRBEL].top = 0;
    PartikelRect[HALSWIRBEL].bottom = 64;

    // Capturing the MetalHead's Broken Turbine
    PartikelGrafix[KAPUTTETURBINE].LoadImage("metalhead_turbine.png", 98, 49, 98, 49, 1, 1);
    PartikelRect[KAPUTTETURBINE].left = 0;
    PartikelRect[KAPUTTETURBINE].right = 98;
    PartikelRect[KAPUTTETURBINE].top = 0;
    PartikelRect[KAPUTTETURBINE].bottom = 49;

    // Slime
    PartikelGrafix[SCHLEIM].LoadImage("schleim.png", 32, 8, 8, 8, 4, 1);
    PartikelRect[SCHLEIM].left = 1;
    PartikelRect[SCHLEIM].right = 7;
    PartikelRect[SCHLEIM].top = 1;
    PartikelRect[SCHLEIM].bottom = 7;

    // Slime 2
    PartikelGrafix[SCHLEIM2].LoadImage("schleim2.png", 32, 8, 8, 8, 4, 1);
    PartikelRect[SCHLEIM2].left = 1;
    PartikelRect[SCHLEIM2].right = 7;
    PartikelRect[SCHLEIM2].top = 1;
    PartikelRect[SCHLEIM2].bottom = 7;

    // Shockwave at player explosion
    PartikelGrafix[SHOCKEXPLOSION].LoadImage("shockexplosion.png", 128, 128, 128, 128, 1, 1);
    PartikelRect[SHOCKEXPLOSION].left = 0;
    PartikelRect[SHOCKEXPLOSION].right = 128;
    PartikelRect[SHOCKEXPLOSION].top = 0;
    PartikelRect[SHOCKEXPLOSION].bottom = 128;

    // Lamps in the event of impact of the projectile
    PartikelGrafix[SHOTFLARE].LoadImage("shotflare.png", 16, 16, 16, 16, 1, 1);
    PartikelRect[SHOTFLARE].left = 0;
    PartikelRect[SHOTFLARE].right = 16;
    PartikelRect[SHOTFLARE].top = 0;
    PartikelRect[SHOTFLARE].bottom = 16;

    // Lamps in the event of impact of the projectile
    PartikelGrafix[SHOTFLARE2].LoadImage("shotflare.png", 16, 16, 16, 16, 1, 1);
    PartikelRect[SHOTFLARE2].left = 0;
    PartikelRect[SHOTFLARE2].right = 16;
    PartikelRect[SHOTFLARE2].top = 0;
    PartikelRect[SHOTFLARE2].bottom = 16;

    // Lights when collecting an extra
    PartikelGrafix[EXTRACOLLECTED].LoadImage("extracollected.png", 32, 32, 32, 32, 1, 1);
    PartikelRect[EXTRACOLLECTED].left = 0;
    PartikelRect[EXTRACOLLECTED].right = 32;
    PartikelRect[EXTRACOLLECTED].top = 0;
    PartikelRect[EXTRACOLLECTED].bottom = 32;

    // Lighting when collecting a diamond
    PartikelGrafix[DIAMANTCOLLECTED].LoadImage("diamantcollected.png", 29, 29, 29, 29, 1, 1);
    PartikelRect[DIAMANTCOLLECTED].left = 0;
    PartikelRect[DIAMANTCOLLECTED].right = 29;
    PartikelRect[DIAMANTCOLLECTED].top = 0;
    PartikelRect[DIAMANTCOLLECTED].bottom = 29;

    // Lila
    PartikelGrafix[LILA].LoadImage("spidershotsmoke.png", 24, 24, 24, 24, 1, 1);
    PartikelRect[LILA].left = 0;
    PartikelRect[LILA].right = 29;
    PartikelRect[LILA].top = 0;
    PartikelRect[LILA].bottom = 29;

    // Smoke of the Dragon
    PartikelGrafix[DRACHE_SMOKE].LoadImage("drache_smoke.png", 60, 60, 60, 60, 1, 1);
    PartikelRect[DRACHE_SMOKE].left = 0;
    PartikelRect[DRACHE_SMOKE].right = 60;
    PartikelRect[DRACHE_SMOKE].top = 0;
    PartikelRect[DRACHE_SMOKE].bottom = 60;

    // Smoke of fireball
    PartikelGrafix[FIREBALL_SMOKE].LoadImage("fireball_smoke.png", 24, 24, 24, 24, 1, 1);
    PartikelRect[FIREBALL_SMOKE].left = 0;
    PartikelRect[FIREBALL_SMOKE].right = 24;
    PartikelRect[FIREBALL_SMOKE].top = 0;
    PartikelRect[FIREBALL_SMOKE].bottom = 24;

    // Lights when collecting an extra
    PartikelGrafix[LASERFLARE].LoadImage("lavaflare.png", 120, 120, 120, 120, 1, 1);
    PartikelRect[LASERFLARE].left = 0;
    PartikelRect[LASERFLARE].right = 120;
    PartikelRect[LASERFLARE].top = 0;
    PartikelRect[LASERFLARE].bottom = 120;

    // Regular explosion
    PartikelGrafix[EXPLOSION_REGULAR].LoadImage("explosion-regular.png", 380, 304, 76, 76, 5, 4);
    PartikelRect[EXPLOSION_REGULAR].left = 0;
    PartikelRect[EXPLOSION_REGULAR].right = 76;
    PartikelRect[EXPLOSION_REGULAR].top = 0;
    PartikelRect[EXPLOSION_REGULAR].bottom = 76;

    // Regular explosion
    PartikelGrafix[EXPLOSION_TRACE_END].LoadImage("explosion-regular.png", 380, 304, 76, 76, 5, 4);
    PartikelRect[EXPLOSION_TRACE_END].left = 0;
    PartikelRect[EXPLOSION_TRACE_END].right = 76;
    PartikelRect[EXPLOSION_TRACE_END].top = 0;
    PartikelRect[EXPLOSION_TRACE_END].bottom = 76;

    // Dust
    PartikelGrafix[DUST].LoadImage("dust.png", 30, 10, 10, 10, 3, 1);
    PartikelRect[DUST].left = 0;
    PartikelRect[DUST].right = 10;
    PartikelRect[DUST].top = 0;
    PartikelRect[DUST].bottom = 10;

    // Dust
    PartikelGrafix[LAVADUST].LoadImage("dust.png", 30, 10, 10, 10, 3, 1);
    PartikelRect[LAVADUST].left = 0;
    PartikelRect[LAVADUST].right = 10;
    PartikelRect[LAVADUST].top = 0;
    PartikelRect[LAVADUST].bottom = 10;

    // Scrap
    // DKS - Corrected dimensions from 200x200 to 200x160, to match actual image file:
    PartikelGrafix[SCHROTT1].LoadImage("schrott1.png", 200, 160, 40, 40, 5, 4);
    PartikelRect[SCHROTT1].left = 10;
    PartikelRect[SCHROTT1].right = 30;
    PartikelRect[SCHROTT1].top = 10;
    PartikelRect[SCHROTT1].bottom = 30;

    PartikelGrafix[SCHROTT2].LoadImage("schrott2.png", 150, 120, 30, 30, 5, 4);
    PartikelRect[SCHROTT2].left = 5;
    PartikelRect[SCHROTT2].right = 25;
    PartikelRect[SCHROTT2].top = 5;
    PartikelRect[SCHROTT2].bottom = 25;
}

// --------------------------------------------------------------------------------------
// Destructor: Delete the entire list and release the particle graphics
// --------------------------------------------------------------------------------------

PartikelsystemClass::~PartikelsystemClass() {
    // Particle list completely empty
    ClearAll();
}

void PartikelsystemClass::SetTarget(float x, float y) {
    xtarget = x;
    ytarget = y;
}

// --------------------------------------------------------------------------------------
// Add particles "kind"
// --------------------------------------------------------------------------------------

// DKS - Modified PushPartikel to:
//      1.) Fix potential memory leak (called CreatePartikel() but didn't free
//          memory if there were too many particles already.
//      2.) Support the now-singly-linked particle list
//      3.) Support new optional pooled memory manager
//      4.) Not return a value
//      5.) Increment NumPartikel *before* calling CreatePartikel(), which can
//          sometimes push particles of its own and overflow new memory pool.

bool PartikelsystemClass::PushPartikel(float x, float y, int Art, PlayerClass *pParent) {
    if (GetNumPartikel() >= MAX_PARTIKEL)  // Reached the limit?
        return false;

    // DKS - moved this detail option check here (from inside CreatePartikel) to fix potential memory leak below:
    if (options_Detail < DETAIL_HIGH &&
        (Art == GRENADEFLARE || Art == SHOTFLARE || Art == SHOTFLARE2 || Art == EXPLOSIONFLARE))
        return false;


    // Allocate a new particle
#ifdef USE_NO_MEMPOOLING
    PartikelClass *pNew = new PartikelClass;
#else
    PartikelClass *pNew = particle_pool.alloc();
#endif

#ifndef NDEBUG
    if (!pNew) {
        Protokoll << "WARNING: could not allocate memory for particle in PushPartikel()" << std::endl;
        return false;
    }
#endif

    pNew->CreatePartikel(x, y, Art, pParent);  // Creating new particles
    
    particles.push_front(pNew);

    return true;
}

// --------------------------------------------------------------------------------------
// Removes all dead particles
// --------------------------------------------------------------------------------------
void PartikelsystemClass::ClearDeadParticles() {
    auto iter = particles.begin();
    while (iter != particles.end()) {
        PartikelClass* particle = *iter;

        if (particle->Lebensdauer > 0.0f) {
            ++iter;
        } else {
            // Particle's time to die...
#ifdef USE_NO_MEMPOOLING
            delete particle;
#else
            particle_pool.free(particle);
#endif
            iter = particles.erase(iter);
        }
    }
}

// --------------------------------------------------------------------------------------
// Delete all particles in the list
// --------------------------------------------------------------------------------------
void PartikelsystemClass::ClearAll() {
    impactLights.clear();
#ifdef USE_NO_MEMPOOLING
    for (auto& particle: particles) {
        delete particle;
    }
#else
    particle_pool.reinit();
#endif
    particles.clear();
}

// --------------------------------------------------------------------------------------
// Return the number of particles
// --------------------------------------------------------------------------------------

int PartikelsystemClass::GetNumPartikel() const {
    return particles.size();
}

void PartikelsystemClass::DrawParticle(PartikelClass *particle) {
    switch (particle->PartikelArt) {
        // The explosion animation uses normal alpha. Its flare is additive.
        // Defer both so a tile cannot split the centre from the glow.
        case EXPLOSION_MEDIUM:
        case EXPLOSION_MEDIUM2:
        case EXPLOSION_MEDIUM3:
        case EXPLOSION_GREEN:
        case EXPLOSION_BIG:
        case EXPLOSION_GIANT:
        case EXPLOSION_ALIEN:
        case BLUE_EXPLOSION:
        case EXPLOSION_GIGA:
        case FUNKE:
        case FUNKE2:
        case LASERFUNKE:
        case LASERFUNKE2:
        case LONGFUNKE:
        case EVILFUNKE:
        case EVILROUNDSMOKE:
        case ROCKETSMOKE:
        case ROCKETSMOKEBLUE:
        case ROCKETSMOKEGREEN:
        case FIREBALL_SMOKE:
        case SHOCKEXPLOSION:
        case EXPLOSION_MEDIUM2_ADD:
        case EXPLOSION_MEDIUM3_ADD:
        case EXPLOSION_TRACE:
        case EXPLOSION_REGULAR:
        case EXPLOSION_KRINGEL:
        case LILA:
        case LILA2:
        case LILA3:
        case LASERFLAME:
        case LASERFLAMEPHARAO:
        case PHARAOSMOKE:
        case BEAMSMOKE:
        case BEAMSMOKE2:
        case BEAMSMOKE3:
        case BEAMSMOKE4:
        case BEAMSMOKE5:
        case UFOLASERFLARE:
        case STELZFLARE:
        case MINIFLARE:
        case GRENADEFLARE:
        case EXPLOSIONFLARE:
        case EXPLOSIONFLARE2:
        case SHOTFLARE:
        case SHOTFLARE2:
        case LASERFLARE:
            impactLights.push_back(particle);
            break;
        default:
            particle->Render();
    }
}

// Flushed in the same view, before the next particle update can recycle entries.
void PartikelsystemClass::DrawImpactLights() {
    if (impactLights.empty())
        return;

    CurrentPartikelTexture = -1;
    DrawMode = DrawModeEnum::NORMAL;
    // Both particle passes enqueue normal sprites first, then additive ones.
    DirectGraphics.SetColorKeyMode();
    bool additive = false;
    for (auto *particle : impactLights) {
        if (!additive && particle->PartikelArt >= ADDITIV_GRENZE) {
            DirectGraphics.SetAdditiveMode();
            additive = true;
        }
        particle->Render();
    }
    impactLights.clear();
    DirectGraphics.SetColorKeyMode();
    matWorld = glm::mat4x4(1.0f);
    g_matModelView = g_matView;
#if defined(USE_GL1)
    load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif
}

// --------------------------------------------------------------------------------------
// Show all particles in the list only
// --------------------------------------------------------------------------------------

void PartikelsystemClass::DrawOnly() {
    //----- Particles rendered normally or with alphablending pass through

    CurrentPartikelTexture = -1;    // No texture bound yet
    DrawMode = DrawModeEnum::NORMAL;
    DirectGraphics.SetColorKeyMode();

    for (auto& particle: particles) {
        if (particle->Lebensdauer > 0.0f && particle->PartikelArt < ADDITIV_GRENZE) {
            DrawParticle(particle);
        }
    }

    //----- Particles rendered with additive alphablending pass through

    CurrentPartikelTexture = -1;  // No texture bound yet
    DirectGraphics.SetAdditiveMode();

    for (auto& particle: particles) {
        if (particle->Lebensdauer > 0.0f && particle->PartikelArt >= ADDITIV_GRENZE) {
            DrawParticle(particle);
        }
    }

    DirectGraphics.SetColorKeyMode();

    // Restore the projection matrix
    matWorld = glm::mat4x4(1.0f);
    g_matModelView = matWorld * g_matView;
#if defined(USE_GL1)
    load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif
}

// --------------------------------------------------------------------------------------
// Animate and display all particles in the list, but special
// --------------------------------------------------------------------------------------
void PartikelsystemClass::DoPartikelSpecial(bool ShowThem) {
    if (Console.Showing) {
        DrawOnly();
        DrawImpactLights();
        return;
    }

    ClearDeadParticles();

    CurrentPartikelTexture = -1;  // No texture bound yet
    DrawMode = DrawModeEnum::NORMAL;

    //----- Particles rendered normally or with alphablending pass through

    DirectGraphics.SetColorKeyMode();

    for (auto& particle: particles) {
        if (!ShowThem && particle->PartikelArt < ADDITIV_GRENZE) {
            particle->Run();
            if (particle->Lebensdauer > 0.0f) {
                particle->Render();
            }
        }
    }


    //----- Particles rendered with additive alphablending pass through

    CurrentPartikelTexture = -1;  // No texture bound yet
    DirectGraphics.SetAdditiveMode();

    for (auto& particle: particles) {
        if ((ShowThem && (particle->PartikelArt == SCHNEEFLOCKE_END || particle->PartikelArt == EXPLOSION_TRACE_END)) ||
            (!ShowThem && particle->PartikelArt >= ADDITIV_GRENZE)) {
            particle->Run();  // Particles animate/move

            if (particle->Lebensdauer > 0.0f) {
                particle->Render();
            }
        }
    }

    DirectGraphics.SetColorKeyMode();

    // Restore the projection matrix
    matWorld = glm::mat4x4(1.0f);
    g_matModelView = matWorld * g_matView;
#if defined(USE_GL1)
    load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif
}

// --------------------------------------------------------------------------------------
// Animate and display all particles in the list
// --------------------------------------------------------------------------------------
void PartikelsystemClass::DoPartikel(bool draw) {
    if (Console.Showing) {
        if (draw)
            DrawOnly();
        return;
    }

    ClearDeadParticles();

    CurrentPartikelTexture = -1;  // No texture bound yet
    DrawMode = DrawModeEnum::NORMAL;

    //----- Particles rendered normally or with alphablending pass through

    if (draw)
        DirectGraphics.SetColorKeyMode();

    for (auto& particle: particles) {
        if (particle->PartikelArt < ADDITIV_GRENZE) {
            particle->Run();  // Particles animate/move

            if (draw && particle->Lebensdauer > 0.0f) {
                DrawParticle(particle);
            }
        }
    }

    CurrentPartikelTexture = -1;  // No texture bound yet
    if (draw)
        DirectGraphics.SetAdditiveMode();

    for (auto& particle: particles) {
        if (particle->PartikelArt >= ADDITIV_GRENZE) {
            particle->Run();  // Particles animate/move

            if (draw && particle->Lebensdauer > 0.0f) {
                DrawParticle(particle);
            }
        }
    }

    if (!draw)
        return;

    DirectGraphics.SetColorKeyMode();
    // Restore the projection matrix
    matWorld = glm::mat4x4(1.0f);
    g_matModelView = matWorld * g_matView;
#if defined(USE_GL1)
    load_matrix(GL_MODELVIEW, glm::value_ptr(g_matModelView));
#endif
}

// --------------------------------------------------------------------------------------
// The lightning and the twilights ;
// --------------------------------------------------------------------------------------

void PartikelsystemClass::DoThunder() {
    if (ThunderAlpha > 0.0f) {
        D3DCOLOR col = D3DCOLOR_RGBA(ThunderColor[0], ThunderColor[1], ThunderColor[2], static_cast<int>(ThunderAlpha));
        RenderRect(DirectGraphics.InterfaceLeft(), 0, DirectGraphics.GetViewWidth(), RENDERHEIGHT, col);
        ThunderAlpha -= Timer.sync(40.0f);
    }
}

void PartikelsystemClass::SetThunderColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    ThunderColor[0] = r;
    ThunderColor[1] = g;
    ThunderColor[2] = b;
    ThunderAlpha = static_cast<float>(a);
}

// --------------------------------------------------------------------------------------
// Clear existing power-up particles so overlapping effects remain readable
// when several power-ups activate at once.
// --------------------------------------------------------------------------------------
void PartikelsystemClass::ClearPowerUpEffects() {
    auto iter = particles.begin();
    while (iter != particles.end()) {
        PartikelClass* particle = *iter;

        if (particle->PartikelArt != KRINGEL) {
            ++iter;
        } else {
            // Particle's time to die...
#ifdef USE_NO_MEMPOOLING
            delete particle;
#else
            particle_pool.free(particle);
#endif
            iter = particles.erase(iter);
        }
    }
}

// --------------------------------------------------------------------------------------
// Depending on the level of detail, a different value is set for MAX_PARTIKEL
// --------------------------------------------------------------------------------------

void PartikelsystemClass::SetParticleCount() {
    switch (options_Detail) {
        case DETAIL_LOW:
            MAX_PARTIKEL = 2000;
            break;

        case DETAIL_MEDIUM:
            MAX_PARTIKEL = 3000;
            break;

        case DETAIL_HIGH:
            MAX_PARTIKEL = 4000;
            break;

        case DETAIL_MAXIMUM:
            MAX_PARTIKEL = 5000;
            break;
    }
}
