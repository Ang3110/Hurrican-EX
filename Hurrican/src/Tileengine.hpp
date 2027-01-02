// File : Tileengine.hpp

// --------------------------------------------------------------------------------------
//
// 2D Tile Engine for Hurrican consisting of a foreground layer in various brightness levels
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _TILEENGINE_HPP_
#define _TILEENGINE_HPP_

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------
#include "DX8Graphics.hpp"
#include "DX8Sprite.hpp"
#include "CDragonHack.hpp"
#include "Globals.hpp"

#include <array>
#include <cstdlib>

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

//----- Flags for the block value

enum BlockValue : uint32_t {
  BLOCKWERT_WAND           = 0x000001,    // Solid wall
  BLOCKWERT_GEGNERWAND     = 0x000002,    // Wall only for enemies
  BLOCKWERT_PLATTFORM      = 0x000004,    // Platform
  BLOCKWERT_LIGHT          = 0x000008,    // Changing the Light of Objects
  BLOCKWERT_VERDECKEN      = 0x000010,    // Hide Players and Objects
  BLOCKWERT_ANIMIERT_BACK  = 0x000020,    // Animated background
  BLOCKWERT_ANIMIERT_FRONT = 0x000040,    // Animated overlay
  BLOCKWERT_WASSER         = 0x000080,    // Water splash
  BLOCKWERT_SCHADEN        = 0x000100,    // Damage
  BLOCKWERT_FLIESSBANDL    = 0x000200,    // Left-moving conveyor belt
  BLOCKWERT_FLIESSBANDR    = 0x000400,    // Right-moving conveyor belt
  BLOCKWERT_WENDEPUNKT     = 0x000800,    // Turning moving platforms around
  BLOCKWERT_DESTRUCTIBLE   = 0x001000,    // Destructive wall
  BLOCKWERT_MOVELINKS      = 0x002000,    // Move texture to the left
  BLOCKWERT_OVERLAY_LIGHT  = 0x004000,    // Overlay takes on light
  BLOCKWERT_SUMPF          = 0x008000,    // Sinking
  BLOCKWERT_EIS            = 0x010000,    // Ice on which you slip
  BLOCKWERT_MOVEVERTICAL   = 0x020000,    // Vertical texture movement
  BLOCKWERT_WASSERFALL     = 0x040000,    // Waterfall
  BLOCKWERT_MOVERECHTS     = 0x080000,    // Move texture to the right

  BLOCKWERT_SCHRAEGE_L     = 0x200000,    // Oblique right
  BLOCKWERT_SCHRAEGE_R     = 0x400000,    // Oblique right
  BLOCKWERT_LIQUID         = 0x800000     // Liquid (water, acid, lava or stomach acid)
};

//--- Animation speed of the animated level tiles

constexpr float TILEANIM_SPEED = 0.8f;

//--- Values for level size

constexpr int TILESIZE_X = 20;         // Size of one
constexpr int TILESIZE_Y = 20;         // Individual tiles
constexpr float TILESETSIZE_X = 256.0f;  // Size of one
constexpr float TILESETSIZE_Y = 256.0f;  // Tilesets

constexpr int SCREENSIZE_X = 32;  // level tiles per screen
constexpr int SCREENSIZE_Y = 24;

constexpr int MAX_LEVELSIZE_X = 1024;  // Total size of the level
constexpr int MAX_LEVELSIZE_Y = 1600;

constexpr int MAX_TILESETS = 64;     // Maximum number of tilesets
constexpr int INCLUDE_ZEROTILE = 1;  // Tile = 0;,0 im Tileset mit verwenden ?

constexpr int MAX_TILERECTS = 144;

//----- Size of the non-scrollable area

constexpr int SCROLL_BORDER_EXTREME_LEFT = 0;
constexpr int SCROLL_BORDER_EXTREME_TOP = 0;
constexpr int SCROLL_BORDER_EXTREME_RIGHT = 570;
constexpr int SCROLL_BORDER_EXTREME_BOTTOM = 400;

constexpr int SCROLL_BORDER_HORIZ = 0;
constexpr int SCROLL_BORDER_TOP = 50;
constexpr int SCROLL_BORDER_BOTTOM = 50;

constexpr int LOOK_BORDER_TOP = 60;
constexpr int LOOK_BORDER_BOTTOM = 400;

//--- States of the Tileengine

enum class TileStateEnum {
  SCROLLBAR,       // Players can scroll through level by running
  SCROLLTO,        // Level Scrolls to a specific position
  SCROLLTOLOCK,    // Level Scrolls to a certain position and then lures
  SCROLLTOPLAYER,  // Level Scrolls to the Player
  LOCKED           // Level is stuck in a certain position
};

// --------------------------------------------------------------------------------------
// Structures
// --------------------------------------------------------------------------------------

// Structure for a Level Tile as it is loaded from the level
//
// DKS - Made binary sizes of member vars explicit here to make loading/saving binary files more robust:
struct LevelTileLoadStruct {
    uint8_t TileSetBack;              // Back from which Tileset?
    uint8_t TileSetFront;             // Front from which Tileset?
    uint8_t BackArt;                  // Tile in the background
    uint8_t FrontArt;                 // Tile in the foreground
    uint8_t Red, Green, Blue, Alpha;  // Colour value of the tile
    uint32_t Block;                   // Collision type (see flag definitions)
};

static_assert(sizeof(LevelTileLoadStruct) == 12, "Size of LevelTileLoadStruct is wrong");

// Structure for a level tile as it occurs in the level (as when loading, only with extra colors for all corners)
//
struct LevelTileStruct {
    unsigned char TileSetBack;                // Back from which Tileset?
    unsigned char TileSetFront;               // Front from which Tileset?
    unsigned char BackArt;                    // Tile in the background
    unsigned char FrontArt;                   // Tile in the foreground
    unsigned char Red, Green, Blue, Alpha;    // Colour value of the tile
    D3DCOLOR Color[4];                        // Colour value of the tile (all four corners)
    uint32_t Block;                           // Collision type (see flag definitions)
    bool move_v1, move_v2, move_v3, move_v4;  // Moving the corners of a tile at the water anim?
};

static_assert(sizeof(LevelTileStruct) == 32, "Size of LevelTileStruct is wrong");

// --------------------------------------------------------------------------------------
// Structure for an object to be loaded from the level
// --------------------------------------------------------------------------------------

// DKS - Made binary sizes of member vars and padding bytes explicit here to make
//      loading/saving binary files more robust:
struct LevelObjectStruct {
    uint32_t ObjectID;           // Which object ID?
    int32_t XPos;                // x-Position
    int32_t YPos;                // y-Position
    uint8_t ChangeLight;         // Accepting ambient light?
    uint8_t Skill;               // 0 = Easy, 1 = Medium, 2 = Hard, 3 = Hurrican
    uint8_t PADDING_CHUNK_1[2];  // 2 PADDING BYTES
    int32_t Value1;              // Values for various triggers
    int32_t Value2;              // Values for various triggers
};

static_assert(sizeof(LevelObjectStruct) == 24, "Size of LevelObjectStruct is wrong");

// --------------------------------------------------------------------------------------
// Level file header
// --------------------------------------------------------------------------------------

// DKS - Made binary sizes of member vars and padding bytes explicit here to make
//      loading/saving binary files more robust:
struct FileHeader {
    char Kennung[46];            // Level identifier
    char Beschreibung[100];      // Level Description
    char BackgroundFile[24];     // Background file name
    char ParallaxAFile[24];      // Filename of the 1st Parallax Layer
    char ParallaxBFile[24];      // Filename of the 2nd Parallax Layer
    char CloudFile[24];          // File name of the cloud layer
    uint8_t PADDING_CHUNK_1[2];  // 2 PADDING  BYTES
    uint32_t Timelimit;          // Current time limit of the level
    uint8_t UsedTilesets;        // Number of tilesets
    char SetNames[64][16];       // Names of the used sets
    uint8_t PADDING_CHUNK_2[3];  // 3 PADDING BYTES
    uint32_t SizeX, SizeY;       // Level size
    uint32_t NumObjects;         // Number of objects
    uint8_t ScrollBackground;    // Background image scrolling or static?
    uint8_t PADDING_CHUNK_3[3];  // 3 PADDING BYTES
};

static_assert(sizeof(FileHeader) == 1292, "Size of FileHeader is wrong");

// --------------------------------------------------------------------------------------
// Attachment to the file after the level data so that not all levels are converted again, I just hang all
// things that still have to be in the level format, behind it =)
// --------------------------------------------------------------------------------------

// DKS - Made binary sizes of member vars and padding bytes explicit here to make
//      loading/saving binary files more robust:
struct FileAppendix {
    char Songs[2][30];       // Names of the used songs (stage and boss)
    int32_t UsedPowerblock;  // ID of the Powerblock type used
    char Col1[8], Col2[8];   // Colors for Liquid
    uint8_t Taschenlampe;
    uint8_t PADDING_CHUNK_1[3];  // 3 padding bytes
};

static_assert(sizeof(FileAppendix) == 84, "Size of FileAppendix is wrong");

// --------------------------------------------------------------------------------------
// Unions
// --------------------------------------------------------------------------------------

struct Vector2D {
    float x;
    float y;
};

// --------------------------------------------------------------------------------------
// Class declaration
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// WaterSinTableClass
// --------------------------------------------------------------------------------------
// DKS -   Animated water is now drawn using a tiny lookup table that provides the
//      vertex offsets used for both the up/down swaying motion of the water
//      textures as well as for the left/right swaying motion of any artwork
//      drawn behind the water. WaterSinTableClass encapsulates it.
//        There were  problems with the original lookup tables used for
//      these purposes, WaterList[] and SinList2[]:
//      Problem 1.) Tables were humongous (4096 elements each) despite repeating
//                  every 40 elements. This was cache-unfriendly.
//      Problem 2.) The computation of offsets into these tables was not
//                  allowing the swaying animation to syncronize smoothly as
//                  the screen scrolled, especially horizontally.
//
//        Before, the two trig tables SinList2[] and WaterList[] had elements
//      which stored values of sin() for successive increments of pi/20, thus
//      repeating every 40 elements.
//        WaterList[] stored these values multiplied by 2.5, and was used to
//      animate the up/down swaying of the water textures.
//        SinList2[] stored these same values multiplied by 5.0, and was used
//      to animate the left/right swaying of any artwork laying behind water.
//
//        We now use a 17-element trig table that covers domain 0-pi/2, using
//      trig symmetry to handle anything outside that. Each element x represents
//      2.5f*sin(x * pi/32), SinTable[0] giving 2.5f*sin(0), and
//      SinTable[16] giving 2.5f*sin(pi/2). There is a second trig table that
//      stores the same values multiplied by 2.0 for the left/right swaying.
//
//        Before, each tile 'i,j' would access the sin tables like so:
//
//      /* BEGIN EXAMPLE OF ORIGINAL TRIG TABLE-RELATED GAME CODE FROM DrawWater() */
//      float			WaterList[4096];         // Ridiculously large sin lookup table
//                                               //  that repeats every 40 elements, i.e.
//      float			SinList2[4096];          // Ridiculously large sin lookup table
//                                               //  that repeats every 40 elements, i.e.
//      WaterList[0]  = 0  * pi/20.0 * 2.5f;   SinList2[0]  = WaterList[0]  * 2;
//      (..)
//      WaterList[39] = 39 * pi/20.0 * 2.5f;   SinList2[39] = WaterList[39] * 2;
//      WaterList[40] = 40 * pi/20.0 * 2.5f;   SinList2[40] = WaterList[40] * 2;
//      (..)
//      /* At this point we begin repeating over and over until end of array */
//
//      (...)   /* In tile rendering code .. */
//
//      /* BEGIN DrawWater() ORIGINAL CODE EXAMPLE USING WaterList[] */
//      /* Vertex offset computation for tile i,j (that would not alllow water
//         animation to smoothly move in sync when scrolling left/right):    */
//      (...)
//      int off = static_cast<int>(static_cast<int>(WaterPos) + xLevel % 32 + (yLevel * 10) % 40) % 1024;
//      if (..) v1.y += WaterList[off + j*10 + i * 2];      // Top left vertex
//      if (..) v2.y += WaterList[off + j*10 + i * 2];      // Top right vertex
//      if (..) v3.y += WaterList[off + j*10 + i * 2 + 10]; // Bottom left vertex (pi/2 past pair above)
//      if (..) v4.y += WaterList[off + j*10 + i * 2 + 10]; // Bottom right vertex (pi/2 past pair above)
//      (...)
//      /* END ORIGINAL WATER CODE EXAMPLE */
//
//      /* BEGIN ORIGINAL ARTWORK-BEHIND-WATER CODE EXAMPLE: */
//      /* How left/right swaying was calculated for a tile i,j using
//         SinList2[] in DrawBackLevel() and DrawFrontLevel():        */
//      (...)
//      int off = (static_cast<int>(SinPos2) + (yLevel * 2) % 40 + j*2) % 1024;
//      if (..) v1.x += SinList2[off];                      // Top left vertex
//      if (..) v2.x += SinList2[off];                      // Top right vertex
//      if (..) v3.x += SinList2[off + 2];                  // Bottom left vertex (pi/10 past pair above)
//      if (..) v4.x += SinList2[off + 2];                  // Bottom right vertex (pi/10 past pair above)
//      (...)
//      /* END ORIGINAL ARTWORK-BEHIND-WATER CODE EXAMPLE: */
//
//        The new sine table has a phase of 64 increments (64 * pi / 32), so
//      modulus of inputs is done easily with a single bitwise op. Similarly,
//      since SinTable[16] is pi/2, conversion of values from this 64-element
//      domain to the 17-element first-quadrant-table is also trivially done.
//       Since our new tiny, yet more accurate sin table has increments of pi/32,
//      not pi/10 or pi/20, it does not match precisely. However, it does have
//      higher resolution than the original table. Using a factor of 3 in the
//      offset calculations ends up being visually indistinguishable in
//      comparison (3pi/32 == 0.2945  vs. pi/10 == .3142).
//       Because the universal table offset was originally advanced Timer.sync(2.0) per
//      frame, SinTablePos is instead advanced (16.0/5.0)Timer.sync(). Thus, the overall
//      speed of the animation remains the exact same, i.e.
//      (Timer.sync(2))*(pi/20) == ((16/5)Timer.sync())*(pi/32)
//      (NOTE:Timer.sync() is a timer macro that expands to '* SpeedFaktor')

class WaterSinTableClass {
  public:
    WaterSinTableClass() {
        ResetPosition();
        for (int i = 0; i < 17; ++i) {
            SinTable[i] = 2.5f * sinf(i * static_cast<float>(M_PI) / 32.0f);
            NonWaterSinTable[i] = 2.0f * SinTable[i];
        }
    }

    // Called in ctor and also when a level is loaded:
    void ResetPosition() {
        SinTablePos = 0;
        WaterSinTableIdx = 0;
        NonWaterSinTableIdx = 0;
    }

    // Compute individual table indexes based on SinTablePos and the
    //  current screen position within overall map. (Called from
    //  TileEngineClass::CalcRenderRange() where xLevel/yLevel are
    //  updated each frame before tiles are rendered)
    void UpdateTableIndexes(const int xlev, const int ylev) {
        // This is for the two water layers that sway up/down:
        WaterSinTableIdx = (static_cast<int>(SinTablePos) + xlev * 3 + ylev * 16) % 64;
        // This is for any artwork that sways left/right in the water, like plants or backgrounds
        NonWaterSinTableIdx = (static_cast<int>(SinTablePos) + ylev * 3) % 64;
    }

    // Called once per frame in TileEngineClass::UpdateLevel()
    void AdvancePosition(const float speed_faktor) {
        // Advance primary offset by 3.20, which is the same as
        // advancing the original code's sin table offset by
        // 2, which was the original position advancement, i.e.
        // 2 * (pi/20)Timer.sync() == (16/5) *(pi/32)Timer.sync()
        SinTablePos += static_cast<float>(16.0 / 5.0) * speed_faktor;
        while (SinTablePos >= 64.0f)
            SinTablePos -= 64.0f;
    }

    // This is for the two layers of water textures that sway up/down.
    // (Called from TileEngineClass::DrawWaterVectors())
    // The top two vertices of a tile use sin_pair[0]
    // and the bottom two vertices use sin_pair[1].
    void GetWaterSin(const int i, const int j, float (&sin_pair)[2]) {
        // Originally, every tile on a row would have specify a sin
        //  value pi/10 past the one to the left, but we'll instead
        //  make that 3(pi/32) past the one to the left. Close enough
        //  to be unnoticeable.
        int ext_idx = WaterSinTableIdx + (i + 1) * 3 + (j + 1) * 16;

        for (int ctr = 0; ctr < 2; ++ctr) {
            int table_idx = ext_idx;
            bool negate_result = ConvertToTableIndex(table_idx);
            sin_pair[ctr] = negate_result ? -SinTable[table_idx] : SinTable[table_idx];
            ext_idx += 16;  // Second sine value is one quadrant past first one
        }
    }

    // This is for the two layers of water textures that sway up/down.
    // (Called from TileEngineClass::DrawTileGroupedForwardList())
    // The top two vertices of a tile use sin_pair[0]
    // and the bottom two vertices use sin_pair[1].
    void GetNonWaterSin(const int j, float (&sin_pair)[2]) {
        int ext_idx = NonWaterSinTableIdx + (j + 1) * 3;

        for (int ctr = 0; ctr < 2; ++ctr) {
            int table_idx = ext_idx;
            bool negate_result = ConvertToTableIndex(table_idx);
            sin_pair[ctr] = negate_result ? -NonWaterSinTable[table_idx] : NonWaterSinTable[table_idx];

            ext_idx += 3;  // Second sine value originally is pi/10 past first one (2*j),but
                           //  we'll end up moving just 3*pi/32 using new trig table. That's
                           //  close enough to be unnoticable. (16.87 deg instead of 18 deg)
        }
    }

  private:
    // Convert an index x representing x/64 fraction of a circle,
    // 64 being 2*pi, to an internal table index 0-16, 16
    // representing pi/2, using symmetric property of sine function.
    // Boolean return value indicates if the value retrieved from the
    // table should be negated.
    bool ConvertToTableIndex(int &idx) {
        bool negate_result = false;
        idx = static_cast<unsigned>(idx) % 64;
        int increments_past_quad = idx % 16;
        int quad = idx / 16;

        switch (quad) {
            default:  // Default case shouldn't happen; fall through to case 0

            case 0:
                idx = increments_past_quad;
                break;
            case 1:
                idx = 16 - increments_past_quad;
                break;
            case 2:
                idx = increments_past_quad;
                negate_result = !negate_result;
                break;
            case 3:
                idx = 16 - increments_past_quad;
                negate_result = !negate_result;
                break;
        }

        return negate_result;
    }

    float SinTablePos;  // Value 0.0-63.999 that represents current base
                        //  used to generate offsets of water tile vertices.
                        //  Represents 0*(2*pi/64) through 64*(2*pi/64).
                        //  Incremented through UpdatePosition() function.

    // The two index vars, one for each table, are updated in UpdateTableIndexes() function:
    int WaterSinTableIdx;     // For the two layers of actual water that sway up/down
    int NonWaterSinTableIdx;  // For any artwork on a water tile like plants that sway left/right

    float SinTable[17], NonWaterSinTable[17];
};

// --------------------------------------------------------------------------------------
// TileEngine class
// --------------------------------------------------------------------------------------

class TileEngineClass {
  private:
    float TileAnimCount;  // Tile animation timer
    float CloudMovement;
    int TileAnimPhase;                      // The Tile Animation Phase
    float ScrollSpeedX, ScrollSpeedY;       // Scrollspeed
    struct WalkoutExit {
        int axis, sign;
        float entry, sceneryEdge;
        float crossMin, crossMax;
    };
    std::vector<WalkoutExit> walkoutExits;
    static constexpr float maxCoopViewScale = 1.16f;
    std::vector<VERTEX2D> TilesToRender;
    VERTEX2D v1, v2, v3, v4;                // Vertices render to Sprite
    unsigned char LoadedTilesets;           // Number of loaded sets
    LevelTileStruct Tiles[MAX_LEVELSIZE_X]  // Array with level data
                         [MAX_LEVELSIZE_Y];

    // DKS - Replaced both SinList2 and WaterList lookup tables with new class
    //       WaterSinTableClass. See its comments for more info.
    WaterSinTableClass WaterSinTable;

    // Pre-calculation for level rendering
    float RenderLeft = 0.0f;
    float RenderRight = 640.0f;
    int RenderHeight = RENDERHEIGHT;
    bool wideBossArena = false;
    SplitScreenType levelSplitScreenType = SplitScreenType::Dynamic;
    bool coopSeparatedX = false;
    bool coopSeparatedY = false;
    bool coopSplitLeftRight = true;
    int coopFirstPlayer = 0;
    SDL_Rect coopViews[2]{};
    std::array<glm::vec2, 2> coopLook{};
    // +1 gives P1 the full screen, 0 gives equal panes, and -1 gives P2 the full screen.
    float coopDividerPosition = 1.0f;
    int sharedPlayer = 0;
    float SharedEdge() const { return sharedPlayer == 0 ? 1.0f : -1.0f; }
    std::array<glm::vec2, 2> lastPaneFocus{}, deathMergeFocus{};
    float deathMergeDistance = 0.0f;
    bool resolvingLifeLoss = false;
    float DeathMergeProgress() const;
    float coopViewScale = 1.0f;
    float coopTargetViewScale = 1.0f;
    float coopSplitAngle = 0.0f;
    float coopTurnStart = 0.0f;
    float coopTurnTarget = 0.0f;
    float coopTurnProgress = 1.0f;
    void ResetCoopViews();
    void UpdateCoopViewBounds(int fullWidth);
    int RenderPosX;  // Area of the level that is rendered
    int RenderPosY;
    int RenderPosXTo;
    int RenderPosYTo;
    int xLevel;
    int yLevel;
    float xTileOffs;
    float yTileOffs;
    float xScreen;
    float yScreen;
    float TimelimitSave;  // Original time limit

    bool bScrollBackground;  // Scrolling backwards?
    bool bDrawShadow;            // Do flashlights render shades in the alien level?

    RECT_struct TileRects[MAX_TILERECTS];        // Pre-calculated tile cutouts
    DirectGraphicsSprite TileGfx[MAX_TILESETS];  // Tile graphics
    DirectGraphicsSprite LiquidGfx[2];           // Liquid
    DirectGraphicsSprite CloudLayer;             // Cloud layers
    std::array<glm::vec2, 2> lampCenters{};
    int lampCount = 0;
    float lampFade = 0.0f;
    static constexpr int lightRadius = 512;
    std::array<std::array<uint8_t, lightRadius>, lightRadius> shadowOpacity{};
    float WasserU[9];                            // Precalculated texture coordinates for the water TU
    float WasserV[9];                            // Precalculated texture coordinates for the water TV

    FileAppendix DateiAppendix;  // Attachment of the level file

  public:
    bool IsElevatorLevel;
    bool IsTempleLevel = false;
    bool MustCenterPlayer;
    int ColR1, ColG1, ColB1;  // Colors in RGB
    int ColR2, ColG2, ColB2;
    int ColR3, ColG3, ColB3;

    // DKS - Replaced both SinList2 and WaterList lookup tables with new class
    //       WaterSinTableClass.  See its comments for more info.
    // float			WaterPos;								// Position in the WaterList for the water surface
    ////DKS - Disabled this, was only ever filled with zeroes and had no effect.
    ////float			SinList[4096];							// Sinus List for Swabbing the Alien Level

    // float			SinList2[4096];							// Sinus List for Swabbing the Water Background
    // float			WaterList[4096];						// Sinus List for Floating the Surface

    char Beschreibung[100];      // Description of level
    TileStateEnum Zustand;       // Current status
    float ScrolltoX, ScrolltoY;  // Lock values
    float SpeedX, SpeedY;        // Speed for ScrollTo function
    int MaxBlocks;
    int MaxOneUps;
    int MaxSecrets;
    int MaxDiamonds;

    // DKS - See above note regarding SinList: disabled SinPos (unused)
    // float			SinPos;									// Position in the sinus list for the AlienLevel
    float SinPos2;  // Position in the sinus list for the water background

    DirectGraphicsSprite Background;             // Background
    DirectGraphicsSprite ParallaxLayer[3];       // Number of layers
    DirectGraphicsSprite GameOver;               // GameOver Symbol
    DirectGraphicsSprite Wasserfall[2];          // Waterfall Graphics
    float WasserfallOffset;                      // Waterfall Offset
    float XOffset, YOffset;                      // Scrolloffset of the level
    float NewXOffset, NewYOffset;                // New scroll offsets if the level is lured by an enemy
    int LEVELSIZE_X;                             // Level size
    int LEVELSIZE_Y;                             // in Tiles
    float LEVELPIXELSIZE_X;                      // Level size in pixels
    float LEVELPIXELSIZE_Y;                      // (for XOffset and YOffset)

    CDragonHack *pDragonHack;

    TileEngineClass();   // Constructor
    ~TileEngineClass();  // Destructor

    // DKS - Added initialization function that will load the sprites.
    //      This was necessary since making TileEngineClass a global
    //      static in Main.cpp instead of a dyanmically-allocated pointer.
    //      The class constructor therefore should never load sprites by
    //      itself, since graphics system should be initialized first.
    void LoadSprites();

    void ClearLevel();                            // Release levels
    bool LoadLevel(const std::string &Filename);      // Loading levels
    void InitNewLevel(int xSize, int ySize);          // Initialize a new level
    void SetScrollSpeed(float xSpeed, float ySpeed);  // Setting a new scroll speed
    struct HorizontalBounds {
        float left, right;
        float center() const { return (left + right) * 0.5f; }
    };
    HorizontalBounds HorizontalPlayfieldAt(float cameraX, bool wide) const;
    bool HasWideBossArena() const;
    void ScrollBossArena(float x, float y, TileStateEnum state = TileStateEnum::SCROLLTOLOCK);
    float CalculateViewLeft() const;
    glm::vec2 ClampCameraOrigin(glm::vec2 origin) const;
    float ViewLeft() const { return RenderLeft; }
    float ViewRight() const { return RenderRight; }
    int ViewHeight() const { return RenderHeight; }
    bool HasFreeCoopCamera() const;
    SplitScreenType LevelSplitScreenType() const { return levelSplitScreenType; }
    bool CanSplitCoop() const { return levelSplitScreenType == SplitScreenType::Dynamic && HasFreeCoopCamera(); }
    void UpdateCoopViews();
    void AdvanceCoopTransition(float frameSeconds);
    float CoopSplitAmount() const { return 1.0f - std::abs(coopDividerPosition); }
    float DisplayedCoopDivider() const;
    glm::vec2 CoopPaneOrigin(int player, glm::vec2 origin, glm::vec2 size, glm::vec2 focusOffset, glm::vec2 sharedFocus);
    float CoopViewScale() const { return coopViewScale; }
    int RegisterWalkoutExit(int x, int y, int action);
    glm::vec2 ExitViewOrigin(glm::vec2 origin, glm::vec2 size, glm::vec2 focus) const;
    glm::vec2 SharedViewOrigin(float worldScale) const;
    glm::vec2 CoopSplitNormal() const;
    glm::vec2 CoopLookOffset(int player, glm::vec2 paneSize) const;
    glm::vec2 BackdropCamera(glm::vec2 origin, glm::vec2 viewSize) const;
    bool IsCoopSplit() const { return coopSeparatedX || coopSeparatedY; }
    bool CanLookSideways() const {
        return IsCoopSplit() && coopSplitLeftRight && coopDividerPosition == 0.0f && coopTurnProgress == 1.0f;
    }
    const SDL_Rect &CoopView(int player) const { return coopViews[player]; }
    bool IsInPlayerViews(float left, float top, float right, float bottom, bool widescreen = true) const;
    void CalcRenderRange();                       // Calculate areas to be rendered
    void CalcRenderRange(float left, int width, int height);
    void UpdateBackground();
    void DrawBackground();                        // Drawing background layers
    void DrawBackground(glm::vec2 crop, glm::vec2 viewSize, glm::vec2 camera);
    void DrawBackLevel();                         // Show Level Background
    void DrawFrontLevel();                        // Show Levels for the Front
    void DrawBackLevelOverlay();                  // Floor Tiles That Cover
    void DrawOverlayLevel();                      // Others concealed
    void DrawWater();  // Water Planes rendering
    void DrawWaterfalls(bool behindCover);
    void CheckBounds();
    void UpdateLevel();                                                           // Level possibly scrolling etc.
    void ScrollLevel(float x, float y, TileStateEnum neu, float sx = 10.0f, float sy = 10.0f);  // Screen scrolling

    uint32_t BlockRechts(float &x, float y, float &xo, float yo, RECT_struct rect, bool resolve = false);
    uint32_t BlockLinks(float &x, float y, float &xo, float yo, RECT_struct rect, bool resolve = false);
    bool OverlapsBlock(float x, float y, const RECT_struct &rect, uint32_t mask) const;
    bool OverlapsSolidWall(float x, float y, const RECT_struct &rect) const;
    float ClipWallMotion(float from, float to, float perpendicular, const RECT_struct &rect, bool horizontal,
                         uint32_t blocking = BLOCKWERT_WAND) const;
    float ClipVerticalMotion(float from, float to, float x, const RECT_struct &rect,
                             uint32_t floorMask = BLOCKWERT_WAND | BLOCKWERT_PLATTFORM) const;
    float ResolveFloorOverlap(float x, float y, const RECT_struct &rect) const;
    uint32_t GroundContact(float x, float y, const RECT_struct &rect) const;
    uint32_t BlockOben(float x, float &y, float xo, float &yo, RECT_struct rect, bool resolve = false);
    uint32_t BlockUnten(float x, float &y, float xo, float &yo, RECT_struct rect, bool resolve = false);
    uint32_t BlockUntenNormal(float x, float y, float xo, float yo, RECT_struct rect);
    bool BlockDestroyRechts(float x, float y, float xo, float yo, RECT_struct rect);
    bool BlockDestroyLinks(float x, float y, float xo, float yo, RECT_struct rect);
    bool BlockDestroyOben(float x, float y, float xo, float yo, RECT_struct rect);
    bool BlockDestroyUnten(float x, float y, float xo, float yo, RECT_struct rect);

    uint32_t BlockSlopes(const float x, float &y, const RECT_struct rect, const float ySpeed);

    // DKS - x,y parameters did not need to be references and are now value params:
    bool CheckDestroyableWalls(float x,
                               float y,  // Projectile on Destroyable
                               float xs,
                               float ys,  // Testing for walls
                               RECT_struct rect);

    void ExplodeWall(int x, int y);   // Explode wall on x/y
    void ExplodeWalls(int x, int y);  // Wall on x/y and all adjacent walls
    // Explosive

    D3DCOLOR LightValue(float x, float y, RECT_struct rect, bool forced);  // Brightness instead of x/y

    void ComputeCoolLight();  // Cool light calculation

    bool DrawShadow();
    uint8_t LampDarkness(float worldX, float worldY) const;

    void WertAngleichen(float &nachx, float &nachy, float vonx, float vony);

#ifdef NDEBUG
    inline
#endif
    LevelTileStruct &TileAt(const int i, const int j) {
#ifndef NDEBUG
        // DKS - Added bounds-checked accessor for Tiles[][] array for debugging purposes:
        if (i >= MAX_LEVELSIZE_X || i < 0 || j >= MAX_LEVELSIZE_Y || j < 0) {
            Protokoll << "-> Error: Out of bounds in TileEngineClass::TileAt():\n"
                      << "\tparam i: " << i << "\tLower bound: " << 0 << "\tUpper bound: " << MAX_LEVELSIZE_X - 1
                      << "\n"
                      << "\tparam j: " << j << "\tLower bound: " << 0 << "\tUpper bound: " << MAX_LEVELSIZE_Y - 1
                      << std::endl;
            GameRunning = false;
            exit(EXIT_FAILURE);  // WriteText above should do this for us (first param==true)
        }

        // Stricter bounds-check I use when optimizing
        if (i >= LEVELSIZE_X || j >= LEVELSIZE_Y) {
            Protokoll << "-> Warning: Out of level bound in TileEngineClass::TileAt():\n"
                      << "\tparam i: " << i << "\tUpper bound: " << LEVELSIZE_X - 1 << "\n"
                      << "\tparam j: " << j << "\tUpper bound: " << LEVELSIZE_Y - 1
                      << std::endl;
        }
#endif
        return Tiles[i][j];
    }

    float InitialTime() const { return TimelimitSave; }
    int32_t GetUsedPowerBlock() const { return DateiAppendix.UsedPowerblock; }
    const char* GetSong(int i) const { return DateiAppendix.Songs[i]; }
    void ToggleLamp();
};

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern TileEngineClass TileEngine;
extern D3DCOLOR Col1, Col2, Col3;
extern bool DrawDragon;
extern float ShadowAlpha;

#endif
