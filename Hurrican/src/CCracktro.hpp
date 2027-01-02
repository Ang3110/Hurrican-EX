// File : CCracktro.hpp

// --------------------------------------------------------------------------------------
//
// Class for the Cracktro at the beginning
//
// (c) 2005 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _CRACKTRO_HPP_
#define _CRACKTRO_HPP_

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include "DX8Font.hpp"
#include "DX8Input.hpp"
#include "DX8Sprite.hpp"
#include "Globals.hpp"
#include "Menu.hpp"
#include "Timer.hpp"

// --------------------------------------------------------------------------------------
// Cracktro class
// --------------------------------------------------------------------------------------

class CCracktro {
  private:
    enum class StateEnum { MAIN, LOAD };

  private:
    DirectGraphicsSprite Bars[3];
    DirectGraphicsSprite Logo[2];
    DirectGraphicsSprite Zahlen;
    DirectGraphicsSprite Star;
    DirectGraphicsFont *pFont;
    StateEnum State;
    float ScrollOffset, ScrollOffset2;
    float SinPos;
    int ScrollPos, ScrollPos2;
    bool b_running;
    bool mouseActive = true;

    StarStruct Stars[200];

  public:
    CCracktro();   // Initializing Cracktro
    ~CCracktro();  // Release Cracktro

    void Run();  // Running Cracktro
    void Skip(bool byMouse = false);
    void MouseMoved() { mouseActive = true; }
    bool MouseActive() const { return mouseActive; }
    void Main();
    void Load();

    bool IsRunning() const { return b_running; }
};  // CCracktro’

#endif
