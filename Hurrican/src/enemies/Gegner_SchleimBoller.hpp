#ifndef _GEGNER_SCHLEIMBOLLER_HPP_
#define _GEGNER_SCHLEIMBOLLER_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerSchleimBoller : public GegnerClass {
  private:
    int Size;

  public:
    GegnerSchleimBoller(int Wert1,
                        int Wert2,  // Constructor
                        bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update this enemy's movement and attacks
    void DoDraw() override;         // Draw this enemy
};

#endif
