// File : Outtro.hpp

// --------------------------------------------------------------------------------------
//
// Class for the Hurrican Outtro
//
// (c) 2006 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _OUTTRO_HPP_
#define _OUTTRO_HPP_

// --------------------------------------------------------------------------------------
// Inlcudces
// --------------------------------------------------------------------------------------

#include "DX8Font.hpp"
#include "DX8Sprite.hpp"
#include "Globals.hpp"
#include "Timer.hpp"

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

//----- states

enum class OutroStateEnum {
  FADEIN,
  TOWER_EXPLODE,
  PLAYER_FLEES,
  SCROLLER
};

// --------------------------------------------------------------------------------------
// Class Declaration for the Outtro
// --------------------------------------------------------------------------------------

class OuttroClass {
  private:
    DirectGraphicsSprite Background;
    DirectGraphicsSprite Tower;
    DirectGraphicsSprite Henry;
    DirectGraphicsSprite Reiter[2];
    bool finished;
    OutroStateEnum Zustand;
    float Counter;
    int TextOff;
    float SmokeDelay;
    float TowerOffset;
    float Snow;
    float PlayerSmoke;
    float px[2], py[2], xs[2], ys[2];

    void InitPlayerPos();
    void DrawBackground(int top);

  public:
    OuttroClass();    // Constructor
    ~OuttroClass();   // Destructor
    void DoOuttro();  // Intro letting go of
};

#endif
