// world
int worldX = 41;
int worldY = 41;

//sound/event intervals
const float spd = 0.6;//0.6;
float moveInterval = 1.0 * spd;
float plantsInterval = 1.0 * spd;
float spreadInterval = 4.0 * spd;
float evapInterval = 8.0 * spd;
float rainInterval = 16.0 * spd;
// sound/event rhythm
uint64_t snakeRhythm = (1ULL << 56) - 1;
int snakeRhythmLen = 64;
uint64_t plantRhythm = 0b1001;
int plantRhythmLen = 4;
uint64_t dirtRhythm = 0b11;
int dirtRhythmLen = 2;
uint64_t rainRhythm = 0b010110;
int rainRhythmLen = 6;
uint64_t heatRhythm = 0b11;
int heatRhythmLen = 2;

// soil
int maxEco = 1;
float evaporation = 2.1;//1.62;
float evapMinimum = 0.05;
float rainAmount = 5.0;//0.05;
float spreadDither = 0.005;
float bioEvap = 0.1;
float waterSource = 0.02;
// snake
int baseSnake = 8;
int deadSnake = 2;
int fullStomach = 3;
int deathEco = 5;
float ecoTrail = 3.0f;
float plantTrail = 0.03;
//plants
float grassChance = 0;//.65f;
float flowerChance = 0.02;

//Form IDs
#define DIRT 0
#define STONE 1
#define WATER 2
#define PLANT 3
#define SNAKE 4
#define GRASS 5
#define POOP 6
#define FLOWER 7
#define RAINBOW 8
#define FLOATY 9
#define CLOUDS 10

//stat IDs
// dirt
#define ECO 0
#define OUTPUT 1
#define SOURCE 2
// plants
#define GROWTH 3
#define PULL 4
#define LOSS 5
#define ROOTS 6
#define COVER 7
#define BLOCK 8

//sprite layering
#define UILAYER 6
#define SNAKELAYER 5
#define FLOWERLAYER 4
#define POOPLAYER 3
#define RAINBOWLAYER 2
#define GRASSLAYER 1
#define DIRTLAYER 0

//NUBS
#define PLANTNUB 3

//SOUNDLIST
#define RAINSND 0
#define DIRTSND 1
#define HEATSND 2
#define PLANTSND 3
#define SNAKESND 4
#define POOPSND 5
