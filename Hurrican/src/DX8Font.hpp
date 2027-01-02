// File : DX8Font.hpp

// --------------------------------------------------------------------------------------
//
// Font class for displaying fonts
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _DX8FONT_HPP_
#define _DX8FONT_HPP_

// --------------------------------------------------------------------------------------
// Headers
// --------------------------------------------------------------------------------------

#include "DX8Sprite.hpp"

// --------------------------------------------------------------------------------------
// Class declaration
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Font class
// --------------------------------------------------------------------------------------

class DirectGraphicsFont {
  private:
    DirectGraphicsSprite *mTexture;  // Texture with font graphics data
    int mGlyphCount = 0;
    bool DrawGlyph(float x, float y, int glyph, D3DCOLOR color, int scale);

    // DKS - Character widths are now hard-coded arrays we merely point to:
    // char					mCharLength[256];				// Length of characters in pixels
    uint8_t *mCharLength;  // Length of characters in pixels
    int mXCharSize;        // X-size of a character
    int mYCharSize;        // Y-size of a character

    // DKS - Added support for font scaling
    int mScaleFactor;  // Font will be scaled this much (default is 1, no scaling)

  public:
    DirectGraphicsFont();              // Default constructor
    ~DirectGraphicsFont();             // Release texture
    bool LoadFont(const char *Filename,    // Loading the picture "Filename"
                  int xts,                 // Texture size x
                  int yts,                 // texture size y
                  int xCharsize,           // x-size of a character
                  int yCharsize,           // y-size of a character
                  int xChars,              // Number of characters per line
                  int yChars,              // Number of characters per column
                  uint8_t *width_values);  // DKS - Array of character widths to use
                                           // (Added this so that we can use compressed
                                           //  font textures and not need to read PNGs
                                           //  directly)
    bool DrawText(float x,
                  float y,  // Draw text at (xPos, yPos) using
                  const char Text[],
                  D3DCOLOR Color);  // the specified color
#if 0
    bool DrawValue(float x,
                   float y,  // Numerical value of xPos,yPos with color
                   float Value,
                   D3DCOLOR Color);  // the specified color
#endif
    void DrawTextRightAlign(float x,
                            float y,  // Draw text at (xPos, yPos) using
                            const char Text[],
                            D3DCOLOR Color,
                            int Spacing = 1);  // Spend color right aligned
    void DrawTextCenterAlign(float x,
                             float y,  // Draw text at (xPos, yPos) using
                             const char Text[],
                             D3DCOLOR Color,
                             int Spacing = 1);  // Spend color right aligned
    bool DrawDemoChar(float x,
                      float y,  // Draw text at (xPos, yPos) using
                      const char Text,
                      D3DCOLOR Color);  // the specified color
    bool DrawDemoText(float x,
                      float y,  // Draw text at (xPos, yPos) using
                      const char Text[],
                      D3DCOLOR Color);  // the specified color
    bool DrawText(float x,
                  float y,  // Draw text at (xPos, yPos) using
                  const char Text[],
                  D3DCOLOR Color,
                  int Spacing);                        // the specified color
    int DemoStringLength(const char Text[]);           // Return the width of the string in pixels
    int StringLength(const char Text[]);               // Return the width of the string in pixels
    int StringLength(const char Text[], int Spacing);  // Return the width of the string in pixels

    // DKS - New functions added to facilitate scaled fonts, primarily the "default" font on 320x240 devices
    int GetYCharSize() const;
    int GetXCharSize() const;
    int GetScaleFactor() const;
    void SetScaleFactor(int scale_factor);

    uint8_t GetCharLength(int i) const { return mCharLength[i]; }
};

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern DirectGraphicsFont *pMenuFont;
extern DirectGraphicsFont *pDefaultFont;
extern DirectGraphicsFont *pFont;
// DKS - Added these three hard-coded lists of character widths for the fonts:
extern uint8_t demofont_charwidths[256];
extern uint8_t menufont_charwidths[256];
extern uint8_t smallfont_charwidths[256];

#endif
