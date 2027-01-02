// File : CDragonHack.hpp

// --------------------------------------------------------------------------------------
//
// Class for the dragon flying around in the background at the tower level
//
// --------------------------------------------------------------------------------------

#ifndef _DRAGONHACK_HPP_
#define _DRAGONHACK_HPP_

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include "DX8Input.hpp"
#include "DX8Sound.hpp"
#include "GegnerClass.hpp"

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

enum class DragonState {
  WAIT,
  FLY
};

// --------------------------------------------------------------------------------------
// Dragon class
// --------------------------------------------------------------------------------------

class CDragonHack {
  private:
    float m_AppearCount;
    DirectGraphicsSprite m_GFX;
    float m_xPos, m_yPos;
    float m_xSpeed, m_ySpeed;
    float m_AnimCount;

    DragonState m_State;

  public:
    CDragonHack();   // Initialize the cutscene
    ~CDragonHack();  // Release cutscene resources

    void Run();  // Advance the flight sequence
    void Draw();

    // Current state of the background dragon
    inline DragonState GetState() const { return m_State; }
};  // CDragonHack

#endif
