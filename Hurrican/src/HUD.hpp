// File : HUD.hpp

// --------------------------------------------------------------------------------------
//
// Functions for the Hurrican HUD
// Showing values etc.
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _HUD_HPP_
#define _HUD_HPP_

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include "DX8Sprite.hpp"
#include "Globals.hpp"

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

constexpr int ENERGY_BALL_HEIGHT = 48;  // Height of the Energyball Graphic (for conversion)
constexpr int ARMOUR_BALL_HEIGHT = 48;  // Ditto for Armour
constexpr int BLITZ_STAT_HEIGHT = 18;   // Height of the flash status graphic

// --------------------------------------------------------------------------------------
// HUD class
// --------------------------------------------------------------------------------------

class HUDClass {
  private:
    float xpos, ypos;       // HUD position
    float BossHUDActive;    // Boss HUD is displayed?

    DirectGraphicsSprite HUDGfx;          // Graphics for the HUD
    DirectGraphicsSprite HUDBomb;         // Smartbomb collected?
    DirectGraphicsSprite HUDFontBig;      // Large font for HUD presentation
    DirectGraphicsSprite HUDBall[2];      // Graphics of the energy and wheel beam
    DirectGraphicsSprite SelectedWeapon;  // Which weapon was chosen?
    DirectGraphicsSprite WeaponRahmen;    // Bars at weapon level
    DirectGraphicsSprite WeaponPunkt;     // A point in the weapon frame
    DirectGraphicsSprite HUDBlitz;        // Current flash strength
    DirectGraphicsSprite HUDAutoFire;     // AutoFire Symbol
    DirectGraphicsSprite HUDSuperShot;    // SuperShot Symbol

    DirectGraphicsSprite BossHUD;  // Boss HUD for the Boss Energy
    DirectGraphicsSprite BossBar;  // Boss Energy Bars

  public:
    unsigned char red, green, blue;  // Colour values of the HUDS
    unsigned char Alpha;             // HUDS alpha value

    DirectGraphicsSprite Arrow;  // Arrow for the tutorial

    float ArrowX;  // Values for the arrow in the tutorial level
    float ArrowY;
    bool bShowArrow;

    HUDClass();   // Initialize HUD and load graphics
    ~HUDClass();  // Release HUD

    // DKS - Added LoadSprites() function and moved these here from class constructor,
    //      to allow statically-allocated HUD global var (used to be dynamically allocated)
    void LoadSprites();

    float Bottom() const { return ypos + HUDGfx.itsYFrameSize; }
    void UpdateValues();                 // Change values in the HUD
    void ShowHUD();                      // Show HUD
    void RenderBossHUD();                // Showing Boss HUD
    void DoHUD();                        // Doing anything that concerns HUD =)
    void ShowBossHUD(float max, float act);  // Showing Boss Energy
    void ShowArrow(float x, float y);        // Show arrow in this frame
    void RenderArrow();                  // Arrow rendering

    inline bool isBossHUDActive() const { return BossHUDActive != 0.0f; }
    inline void deactivateBossHUD() { BossHUDActive = 0.0f; }
};

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern HUDClass HUD;

#endif
