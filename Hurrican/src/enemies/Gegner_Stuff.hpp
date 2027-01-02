#ifndef _GEGNER_STUFF_HPP_
#define _GEGNER_STUFF_HPP_

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

//---- - Enemy/object definitions

enum Enemy {
  EXTRAS = 0,            // All the extras in one graph
  ONEUP = 1,             // Extra life
  DIAMANT = 2,           // Diamond for points and extralabes
  POWERBLOCK = 3,        // Block with Extras
  SPITTER = 4,           // Small "Spitter" enemy
  WALKER = 5,            // Typical Walker
  GUNTOWER = 6,          // Gun tower
  SPIDERBOMB = 7,        // Spider bomb
  PIRANHA = 8,           // Piranha’
  STAHLMUECKE = 9,       // Steel mice
  DECKENTURM = 10,       // Turret on the ceiling
  KUGELKLEIN = 11,       // Small spiked ball
  KUGELMEDIUM = 12,      // Medium spiked ball
  KUGELGROSS = 13,       // Great spiked ball
  KUGELRIESIG = 14,      // Huge spiked ball
  KRABBLEROBEN = 15,     // Blankets of crawlers
  KRABBLERLINKS = 16,    // Wall crawlers
  KRABBLERRECHTS = 17,   // Wall crawlers
  AUGE = 18,             // Flying Extra Eye
  QUALLE = 19,           // The little jellyfish
  FALLINGROCK = 20,      // Falling boulder
  BROCKELROCK = 21,      // Rocky rock
  ROBORAUPE = 22,        // Robo caterpillar
  STALAGTIT = 23,        // stalagtite
  RAKETENWERFER = 24,    // Rocket launcher that folds up and down
  SWIMWALKER = 25,       // Swimming walker
  FLUGSACK = 26,         // The Flying large Bag =
  REITFLUGSACK = 27,     // The large Bag on which the Hurrican later rides
  EISSTACHEL = 28,       // Rotating ice spike
  SKIWALKER = 29,        // Walkers on Ski
  FLUGKANONE = 30,       // Flying cannon
  SNOWBOMBE = 31,        // Snow Bombs Emitter
  ROBOMAN1 = 32,         // Robo flying with rockets
  BOULDER = 33,          // Falling blue stone
  STELZSACK = 34,        // Falling StelzSack
  FALLBOMBE = 35,        // Falling Bomb in the Elevator
  POKENUKE = 36,         // Giant Poke Nuke
  LAVAKRABBE = 37,       // Approaching lava crab
  LAVABALLSPAWNER = 38,  // Lava Ball Spawner That Creates Lava Balls
  LAVABALL = 39,         // Lava Ball
  FETTESPINNE = 40,      // The nasty large spider
  EIERMANN = 41,         // The Spider-Egg Man Who Lays Eggs
  WANDKANNONE = 42,      // Kannone on the wall (flight drone level)
  STARSMALL = 43,        // Small star (flight drone level)
  STARBIG = 44,          // Big star (flight drone level)
  MADE = 45,             // Made that the alien boss spits
  DRONE = 46,            // Drone
  NEUFISCH = 47,         // Large fish
  PFLANZE = 48,          // Fireball spitting plant
  SPITTERBOMBE = 49,     // Bomb from which the sparrow comes out
  NEST = 50,             // Wasp nest
  SCHIENENVIECH = 51,    // The rail drones
  WASSERMINE = 52,       // Water mine
  FLEDERMAUS = 53,       // Bat
  CLIMBSPIDER = 54,      // Climbing spider
  FIRESPIDER = 55,       // Fire spiders
  BALLERDRONE = 56,      // The Flying large Drone
  SCHWABBEL = 57,        // The maggot-puking tail
  BIGROCKET = 58,        // The large Rocket in the flight drone Level
  EISZAPFEN = 59,        // Falling icicle
  WANDKRABBE = 60,       // Crawling on the wall crab
  JAEGER = 61,           // Interceptors in flight drone level
  SIDEROCKET = 62,       // Lateral rocket on the wall
  FIESEDRONE = 63,       // The Little Nasty Drone at Space Level (and Elsewhere)
  SCHLEIMBOLLER = 64,    // The Green Mucus
  SCHLEIMALIEN = 65,     // The slimeballs at the alien level
  SCHLEIMMAUL = 66,      // The slime ball with its mouth on
  FIESERWALKER = 67,     // The nasty walker with the laser
  FIESERWALKER2 = 68,    // The nasty walker with the flamethrower
  MITTELSPINNE = 69,     // Medium-sized spider in the Wuxe Spider Attack
  SMALLWESPE = 70,       // Small wasp
  DECKENKRABBE = 71,     // Crab on the ceiling
  STAMPFSTEIN = 72,      // The Stomping Stone
  LAVAMANN = 73,         // The Lavaman
  LAFASS = 74,           // The barrel
  GESCHUETZ = 75,        // Ceiling shelters
  FETTERAKETE = 76,      // large spider rocket
  SCHABE = 77,           // Wall cockroach
  MINIDRAGON = 78,       // Mini Dragon
  SCHNEEKOPPE = 79,      // Projectile of the Snow King
  ZITRONE = 80,          // The Draw Drone
  ROTZPOTT = 81,         // Redfish
  STACHELBEERE = 82,     // The open gooseberry
  MINIROCKET = 83,       // Small Rocket of Gooseberry
  MUTANT = 84,           // The roaring mutant from the tube

  PUNISHER = 99,         // The Punisher who comes when the player runs out of time

  // Quarter bosses
  RIESENPIRANHA = 100,    // The Giant Green Piranha
  RIESENQUALLE = 101,     // The Giant large Jellyfish
  RIESENRAUPE = 102,      // The Giant Robo Caterpillar
  RIESENWASP = 103,       // The Giant Robo Wasp

  // Zivs and end bosses
  STAHLFAUST = 120,       // Huge steel fist
  PHARAOKOPF = 121,       // Huge Pharaoh's Head
  RIESENSPINNE = 122,     // The nasty giant spider
  EVILHURRI = 123,        // Bad Hurrican's
  UFO = 124,              // The UFO
  FAHRSTUHLBOSS = 125,    // Boss in the Elevator
  FLUGBOSS = 126,         // Boss in the flight drone level
  BRATKLOPS = 127,        // Boss at the Alien Level
  GEGNERSTURM = 128,      // The onslaught of many nasty enemies
  METALHEAD = 129,        // Robotic metal head
  EISFAUST = 130,         // Steel-fist boss in the ice
  WUXESPINNEN = 131,      // Spider-Assault from the Wuxe
  GOLEM = 132,            // Golem Boss at Lava Level
  SPINNENMASCHINE = 133,  // Spider Machine in the Spiderfactory
  DRACHE = 134,           // The Dragon in the Tower Level
  ROLLMOPS = 135,         // The Rollmop at the ice level
  SCHNEEKOENIG = 136,     // The Rollmop at the ice level
  BIGFISH = 137,          // The Giant Piranha
  SKELETOR = 138,         // Skeletor
  THEWALL = 139,          // The end-bosswand

  // Triggers and other objects
  PARTIKELSPAWN = 140,   // Particle generators (rain, snow etc.)
  FAHRSTUHL = 141,       // Elevator
  FASS = 142,            // Fass Explodes at Projektil in Splitter
  FEUERSPUCKER = 143,    // Creates the fire trap
  FADEMUSIC = 144,       // Music Fade Trigger
  ENDLEVEL = 145,        // Level End Position
  PLATTFORM = 146,       // Flying platform
  PRESSE = 147,          // Steel press
  SHRINE = 148,          // Shrine with Manfred in it =
  BRUECKE = 149,         // Suspension bridge
  FLOATING = 150,        // Small floating platform
  FLOATING2 = 151,       // Medium floating platform
  FLOATING3 = 152,       // Large floating platform

  SURFBRETT = 153,       // Surfboard enemies =
  SHOOTBUTTON = 154,     // Floating platform button (not set in the editor, only from the game)
  SHOOTPLATTFORM = 155,  // Floating platform (resolve by button)
  GLUBSCHI = 156,        // The glory that is following the Hurrican
  GLUBSCHI2 = 157,       // Glowing from the ceiling
  COLUMN = 158,          // The column that falls over and sets the whole level obliquely
  LIFT = 159,            // Lift with Countdown that Explodes
  COLUMN2 = 160,         // The pillar that falls over and re-establishes the whole level
  SCHLEUSEH = 161,       // Horizontal lock
  SCHLEUSEV = 162,       // Vertical lock
  SWITCH = 163,          // Door switch
  WARNING = 164,         // Warning sign
  SOUNDTRIGGER = 165,    // Sound Trigger
  LUEFTER_GROSS = 166,   // Great luefter
  LUEFTER_KLEIN = 167,   // Lesser Leufter = 1,
  LUEFTER_KLEIN2 = 168,  // Lesser Leufter = 2,
  TUTORIALTEXT = 169,    // Textbox for tutorial
  LIGHTFLARE = 170,      // As the name suggests ;
  SECRET = 171,          // Secret Area in the Level
  MUSHROOM = 172,        // Mushroom head trampoline =
  PRESSWURST = 173,      // The spiders press sausage
  LAFASSSPAWNER = 174,   // The trigger for the barrel driving along the ceiling
  SPIKELIFT = 175,       // Lift with spikes
  TUBE = 176,            // Glass tube

  // Objects that do not appear in the editor
  KETTENGLIED = 190,     // Chain link, e.g. from the rollmops
  SKULL = 191            // Skull from the skeletor
};

//----- Actions of enemies

namespace GEGNER {

enum EnemyAction {
  STEHEN = 0,
  LAUFEN = 1,
  LAUFEN2 = 2,
  LAUFEN3 = 3,
  LAUFEN4 = 4,
  SCHIESSEN = 5,
  SPRINGEN = 6,
  FALLEN = 7,
  WATSCHELN = 8,      // For walkers
  DREHEN = 9,         // For turret
  DREHEN2 = 10,       // For Stelzsack
  VERFOLGEN = 11,     // For steel mosquitoes
  UNVERWUNDBAR = 12,  // For ceiling tower
  OEFFNEN = 13,       // For ceiling tower again
  SCHLIESSEN = 14,    // For ceiling tower (once again :P )
  NOTVISIBLE = 99,
};

// Intermediate bosses

enum {
  INIT = 30,            // Wait for the camera to center on the arena
  EINFLIEGEN = 31,      // Enemies appear on the screen
  CRUSHEN = 32,         // The Pharaoh is squeezing the hurri.
  CRUSHEN2 = 33,        // The Pharaoh is squeezing the hurri.
  CRUSHENERHOLEN = 34,  // Stahlfist flies high after crushing
  SPECIAL = 35,         // Special Move (Pharaoh's stones trickle etc.)
  SPECIAL2 = 36,        // Special Move2 (Bratklops Fettboller, etc.)
  SPECIAL3 = 37,        // Special Move3 (Bratklops Laser, etc.)
  ABSENKEN = 38,        // Spider lowers down
  ABSENKENZWEI = 39,    // Spider descends and shoots large laser
  AUFRICHTEN = 40,      // Spider aligns again
  AUFRICHTENZWEI = 41,  // Spider straightens up again and shoots large laser =
  AUSSPUCKEN = 42,      // Spider spits out small spider bombs
  AUSSPUCKENZWEI = 43,
  BOMBARDIEREN = 44,  // Spider throws grenades

  INIT2 = 45,
  INIT3 = 46,
  INIT4 = 47,

  EINFAHREN = 48,
  AUSFAHREN = 49,
  EINFLIEGEN2 = 50,
  WARTEN = 51,

  LAUFEN_LINKS = 52,
  LAUFEN_RECHTS = 53,

  LAUFEN_LINKS2 = 54,
  LAUFEN_RECHTS2 = 55,

  AUSWAHL = 56,

  EXPLODIEREN = 80,  // final boss flies into the air
};

} // namespace

//----- Other

constexpr int MAX_GEGNER = 2048;    // Maximum number of enemies per level
constexpr int MAX_GEGNERGFX = 200;  // Maximum graphics of enemies

//----- Externals

extern GegnerListClass Gegner;
extern DirectGraphicsSprite *pGegnerGrafix[MAX_GEGNERGFX];  // Graphics of enemies
extern RECT_struct GegnerRect[MAX_GEGNERGFX];                      // Rectangles for collision
extern float g_Fahrstuhl_yPos;                              // yPosition of the elevator
extern float g_Fahrstuhl_Offset;                            // Scrolling position relative to the Farhstuhl
extern float g_Fahrstuhl_Speed;                             // Elevator speed

#endif
