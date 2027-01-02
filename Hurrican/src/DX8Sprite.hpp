// File : DX8Sprite.hpppp

// --------------------------------------------------------------------------------------
//
// DX8 Sprite Class to load and display dx8 Surfaces and D3DSprites
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _DX8SPRITE_HPP_
#define _DX8SPRITE_HPP_

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------

#include <map>
#include <string>
#include "DX8Graphics.hpp"

// --------------------------------------------------------------------------------------
// Sprite class for loading and displaying sprites (WIT Colorkey and other effects, hopefully fast :)
// glued over it with the aid of vertices and textures
// --------------------------------------------------------------------------------------

class DirectGraphicsSprite {
  public:
    // DKS - Moved itsRect to the top, since it is used most-frequently:
    RECT_struct itsRect;  // detail to be shown

    // DKS - Made these shorts instead of ints:
    int16_t itsXFrameCount;  // Number of frames in the X direction
    int16_t itsYFrameCount;  // Number of frames in the Y direction
    int16_t itsXFrameSize;   // Frame size in the X direction
    int16_t itsYFrameSize;   // Frame size in the Y direction

    // DKS - Textures are now accessed through an index passed to TexturesystemClass:
    int16_t itsTexIdx;  // Index to pass to SetTexture()

    // DKS - Added these.. Instead of each sprite needing to divide each of its four
    //      texture-coordinates by itsXSize or itsYSize each time it is drawn, it simply
    //      multiplies them by these factors, which is 1/total_tex_size in each dimension. It
    //      also corrects for any nearest-power-of-two resizing that was done when loading it,
    //      allowing the flexibility to load textures from disk that are resized. In
    //      other words, itsXTexScale = (1 / x-dimen-in-game) * (x-dimen-on-disk / x-dimen-after-npot-resize)
    struct TextureRegion { float left, right, top, bottom; };
    TextureRegion FrameUV(const RECT_struct &rect) const;
    glm::vec2 halfTexel{0.0f};
    float itsXTexScale;  // Scale factor for X-dimension
    float itsYTexScale;  // Scale factor for Y-dimension

    // DKS - This array is now dynamically allocated, instead of wasting
    //      lots of RAM needlessly. Also, when in debug-mode, it is a bounds-
    //      checked wrapper to a vector, as I found the game was accessing
    //      past its end in Projectiles.cpp and Partikelsystem.cpp
    // RECT_struct				itsPreCalcedRects[256];				// Pre-calculated sections for the frames
#ifndef NDEBUG
    class BoundCheckedArray {
      public:
        RECT_struct &operator[](int i) {
            if (i < 0 || i >= static_cast<int>(rects.size())) {
                Protokoll << "Error: index " << std::dec << i
                          << " out of bounds of itsPreCalcedRects[] (size:" << rects.size() << std::endl;
                //                GameRunning = false;
                abort();
            }

            return rects[i];
        }

        void PushBack(RECT_struct &r) { rects.push_back(r); }

        void Clear() { rects.clear(); }

      private:
        std::vector<RECT_struct> rects;
    };
    BoundCheckedArray itsPreCalcedRects;
#else
    // DKS - When not in debug-mode, this is the pointer to the dynamically allocated array of RECTs
    RECT_struct *itsPreCalcedRects;  // Pre-calculated sections for the frames
#endif

    DirectGraphicsSprite()
        : itsXFrameCount(0),
          itsYFrameCount(0),
          itsXFrameSize(0),
          itsYFrameSize(0),
          itsTexIdx(-1),
          itsXTexScale(1.0),
          itsYTexScale(1.0)
#ifdef NDEBUG
          // DKS - When not in debug-mode, this is the pointer to the dynamically allocated array of RECTs
          ,
          itsPreCalcedRects(nullptr)
#endif
    {
        itsRect.top = itsRect.bottom = itsRect.left = itsRect.right = 0;
    }

    ~DirectGraphicsSprite();  // Release texture

    bool LoadImage(const std::string &filename,  // Loading the picture "Filename"
                   uint16_t xs,
                   uint16_t ys,
                   uint16_t xfs,
                   uint16_t yfs,  // x/y size and frame size
                   uint16_t xfc,
                   uint16_t yfc,  // Frame number
                   TextureLayout layout = TextureLayout::Sprite);

    // DKS - Made inline
    void SetRect(const int32_t left,
                 const int32_t top,
                 const int32_t right,
                 const int32_t bottom)  // Setting a new cutout
    {
        itsRect.left = left;      // Left margin
        itsRect.right = right;    // Right edge
        itsRect.top = top;        // Upper edge
        itsRect.bottom = bottom;  // Lower edge
    }

    void RenderSprite(float x, float y, D3DCOLOR Color);  // Sprite rendering

    void RenderSprite(float x,
                      float y,
                      int Anim,
                      D3DCOLOR c1,
                      D3DCOLOR c2,
                      D3DCOLOR c3,
                      D3DCOLOR c4);  // Sprite render with four colored vertices

    void RenderMirroredSprite(float x,
                              float y,  // Sprite mirrored
                              D3DCOLOR Color);
    void RenderMirroredSprite(float x,
                              float y,  // Sprite Vertically inverted render
                              D3DCOLOR Color,
                              bool h,
                              bool v);

    // DKS - Inlined:
    void RenderSprite(float x, float y, int Anim, D3DCOLOR Color) {
        // Set the source rectangle
        Anim %= 255;
        itsRect = itsPreCalcedRects[Anim];

        // And the sprite rendering
        RenderSprite(x, y, Color);
    }

    void RenderMirroredSprite(float x, float y, int Anim, D3DCOLOR Color) {
        // Set the source rectangle
        Anim %= 255;
        itsRect = itsPreCalcedRects[Anim];

        // And the sprite rendering
        RenderMirroredSprite(x, y, Color);
    }

    // DKS - Inlined:
    void RenderSprite(float x, float y, int Anim, D3DCOLOR Color, bool mirrored) {
        // Set the source rectangle
        Anim %= 255;
        itsRect = itsPreCalcedRects[Anim];

        // And the sprite rendering
        if (!mirrored)
            RenderSprite(x, y, Color);
        else
            RenderMirroredSprite(x, y, Color);
    }

    void RenderSpriteScaled(float x,
                            float y,  // Sprites of any size
                            int width,
                            int height,
                            D3DCOLOR col);

    void RenderSpriteScaled(float x,
                            float y,  // Sprite in any size with animation phase
                            int width,
                            int height,
                            int Anim,
                            D3DCOLOR col);

    void RenderSpriteRotated(float x,
                             float y,
                             float Winkel,  // Representing Sprites Rotated
                             D3DCOLOR Color);

    void RenderSpriteRotated(float x,
                             float y,
                             float Winkel,  // Sprite rotates with animation mirrored
                             int Anim,
                             D3DCOLOR Color,
                             bool mirror);

    // DKS - Inlined:
    void RenderSpriteRotated(float x,
                             float y,
                             float Winkel,  // Sprite rotates with animphase
                             int Anim,
                             D3DCOLOR Color) {
        // Set the source rectangle
        Anim %= 255;
        itsRect = itsPreCalcedRects[Anim];

        // And the sprite rendering
        RenderSpriteScaledRotated(x, y, static_cast<float>(itsRect.right - itsRect.left), static_cast<float>(itsRect.bottom - itsRect.top),
                                  Winkel, Color);
    }

    void RenderSpriteScaledRotated(float x,
                                   float y,  // any size and rotate
                                   float width,
                                   float height,
                                   float Winkel,
                                   D3DCOLOR Color);

    void RenderSpriteRotatedOffset(float x,
                                   float y,
                                   float Winkel,  // Sprite rotates with displacement
                                   float offx,
                                   float offy,
                                   D3DCOLOR Color,
                                   bool mirrored = false);
};

// --------------------------------------------------------------------------------------
// Prototypes of other functions
// --------------------------------------------------------------------------------------

void RenderRect4(float x,
                 float y,
                 float width,  // Show rectangles with 4 colored corners
                 float height,
                 D3DCOLOR c1,
                 D3DCOLOR c2,
                 D3DCOLOR c3,
                 D3DCOLOR c4);

// DKS - Inlined:
static inline void RenderRect(float x, float y, float width, float height, D3DCOLOR Color) {
    RenderRect4(x, y, width, height, Color, Color, Color, Color);
}

void RenderLine(D3DXVECTOR2 p1,
                D3DXVECTOR2 p2,  // Line rendering
                D3DCOLOR Color);
void RenderLine(D3DXVECTOR2 p1,
                D3DXVECTOR2 p2,  // Line rendering (two colors)
                D3DCOLOR Color1,
                D3DCOLOR Color2);

// DKS - Inlined this, since it is simple and used extremely frequently and takes many parameters:
static inline bool SpriteCollision(const float x1,
                                   const float y1,
                                   const RECT_struct &rect1,
                                   const float x2,
                                   const float y2,
                                   const RECT_struct &rect2) {
    // Collision of Bounding Boxes?
    if (x1 + rect1.left < x2 + rect2.right && x2 + rect2.left < x1 + rect1.right &&
        y1 + rect1.top < y2 + rect2.bottom && y2 + rect2.top < y1 + rect1.bottom)
        return true;
    else
        return false;
}

#endif
