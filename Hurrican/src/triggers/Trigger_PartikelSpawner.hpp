#ifndef _TRIGGER_PARTIKELSPAWNER_HPP_
#define _TRIGGER_PARTIKELSPAWNER_HPP_

#include "GegnerClass.hpp"
#include "enemies/Gegner_Stuff.hpp"

class GegnerPartikelSpawner : public GegnerClass {
  private:
    float Aussetzer;

  public:
    GegnerPartikelSpawner(int Wert1,
                          int Wert2,  // Constructor
                          bool Light);
    void GegnerExplode() override;  // Handle the enemy explosion
    void DoKI() override;           // Update movement using
    // this enemy's AI
};

#endif
