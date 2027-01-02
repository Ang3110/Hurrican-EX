#ifndef _GEGNER_FETTERAKETE_HPP_
#define _GEGNER_FETTERAKETE_HPP_

#include "GegnerClass.hpp"
#include "Gegner_Stuff.hpp"

class GegnerFetteRakete : public GegnerClass {
  private:
    float SmokeDelay;
    float rot;

  public:
    GegnerFetteRakete(int Wert1,
                      int Wert2,  // Constructor
                      bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    void DoDraw() override;         // Enemies individually render their own small AI move
};

#endif
