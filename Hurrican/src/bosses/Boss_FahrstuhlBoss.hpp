#ifndef _BOSS_FAHRSTUHLBOSS_HPP_
#define _BOSS_FAHRSTUHLBOSS_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerFahrstuhlBoss : public GegnerClass {
  private:
    DirectGraphicsSprite Head;   // Graphics for the enemy's "head"
    DirectGraphicsSprite Canon;  // Graphics for the two cannons
    int Shots;       // How many shots are fired
    float ShotDelay;             // Delay between shots
    float TempY;                 // yPosition relative to the elevator
    float x1, y1, x2, y2, x3;    // Coordinates for head and cannons
    float dx1, dx2;              // Speed for head and cannons
    float CanonAnim;             // Animation phase of the cannon

    bool Activated;  // Boss is coming in

  public:
    GegnerFahrstuhlBoss(int Wert1,
                        int Wert2,  // Constructor
                        bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
