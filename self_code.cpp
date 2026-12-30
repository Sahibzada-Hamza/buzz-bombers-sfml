#include <iostream>
#include <string>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <optional>
#include <cmath>
using namespace std;
using namespace sf;
//===================================================
#pragma region Setting Up graphics
//---------------------------------------
#pragma region Getting SFML
#if SFML_VERSION_MAJOR >= 3
#define SFML3 1
#endif

#ifdef SFML3
#define KEY_ENTER Keyboard::Key::Enter
#else
#define KEY_ENTER Keyboard::Key::Return
#endif
#pragma endregion
//---------------------------------------
struct Assets
{
    // Texture class in SFML stored loaded image pixel data
    Texture playerTex, bulletTex, beeTex, fastTex, birdTex, combTex, redCombTex, hiveTex, flowerTex,
        bgTex, bg2Tex, bg3Tex, groundTex, ground2Tex, ground3Tex, lavaTex, heartTex, hiveEnemyTex, arrowTex, seedTex, bushTex;
    // sprite class representing drawable 2D images
    Sprite playerSpr, bulletSpr, beeSpr, fastSpr, birdSpr, combSpr, redCombSpr, hiveSpr, flowerSpr,
        bgSpr, bg2Spr, bg3Spr, groundSpr, ground2Spr, ground3Spr, lavaSpr, heartSpr, hiveEnemySpr, arrowSpr, seedSpr, bushSpr;

    // sound buffer stored short audio samples in memory
    SoundBuffer fireBuf, hitBuf, obstacleBuf;
    // sound represnts playable sound effect tied to sound buffer
    Sound fireSnd, hitSnd, obstacleSnd;
    // music streams longer bg music
    Music music[4];
    // has stored loaded font data
    Font font;
    Texture moveTex, staticFireTex, recoilTex;
    Sprite animSpr{moveTex};

    // CONTRUCTOR
    Assets() : playerSpr(playerTex), bulletSpr(bulletTex), beeSpr(beeTex), fastSpr(fastTex), birdSpr(birdTex),
               combSpr(combTex), redCombSpr(redCombTex), hiveSpr(hiveTex), flowerSpr(flowerTex),
               bgSpr(bgTex), bg2Spr(bg2Tex), bg3Spr(bg3Tex),
               groundSpr(groundTex), ground2Spr(ground2Tex), ground3Spr(ground3Tex),
               lavaSpr(lavaTex), heartSpr(heartTex), hiveEnemySpr(hiveEnemyTex), arrowSpr(arrowTex), seedSpr(seedTex), bushSpr(bushTex),
               fireSnd(fireBuf), hitSnd(hitBuf), obstacleSnd(obstacleBuf) {}
};
//---------------------------------------
#pragma endregion
//===================================================
#pragma region FUNCTION DECLARATION & CONSTANTS
//---------------------------------------

// GLOBAL constants
#pragma region Global Constants
// Logical grid dimensions
const float LOGICAL_HEIGHT = 840.0f;
const float LOGICAL_WIDTH = LOGICAL_HEIGHT * 1.5f;
// Runtime window & grid metrics
unsigned int screenW = static_cast<unsigned int>(LOGICAL_WIDTH);
unsigned int screenH = static_cast<unsigned int>(LOGICAL_HEIGHT);
const int GRID_ROWS = 17; // change this number only
int cell = static_cast<int>(LOGICAL_HEIGHT) / GRID_ROWS;
int COLS = static_cast<int>(LOGICAL_WIDTH) / cell;
int ROWS = GRID_ROWS;

bool isFullscreen = false;
View gameView;
// screen and grid
const float resolutionX = LOGICAL_WIDTH;
const float resolutionY = LOGICAL_HEIGHT;
// Important ROWS
// Important ROWS
const int FIRST_TIER_ROW = 1;
const int LAST_BEE_ROW = GRID_ROWS - 3;
const int FLOWER_ROW = GRID_ROWS - 2;
const float GROUND_ROW = ROWS - 1.5f;
// game states
const int STATE_MENU = 0;
const int STATE_LEVEL_SELECT = 1;
const int STATE_PLAYING = 2;
const int STATE_LEVEL_COMPLETE = 3;
const int STATE_GAME_OVER = 4;
const int STATE_VICTORY = 5;
int gameState = STATE_MENU;
int menuInder = 0;
// function 1 for pairs..
inline Vector2f V(float x, float y) { return Vector2f(x, y); }
void centerTextX(Text &txt, float screenW, float y);
// levels difficulties
const int levelRegularBees[3] = {20, 15, 20};
const int levelFastBees[3] = {5, 10, 15};
const int levelStartCombs[3] = {3, 9, 15};
const float levelSpawnGap[3] = {1.5f, 1.2f, 0.9f};
const float regularSpeed[3] = {180.0f, 200.0f, 220.0f};
const float fastSpeed[3] = {320.0f, 350.0f, 380.0f};
int level = 1;
float stateTimer = 0;
int levelBonus = 0;
// BULLETS
const int BULLETS_PER_MAG = 32;
int score = 0;
int MAGSLeft = 3;
int bulletsLeft = BULLETS_PER_MAG;
int nextBonus = 20000;
const int MAX_ACTIVE_BULLETS = 32;
struct Bullet
{
    bool active;
    float x;
    float y;
};
extern Bullet bullets[MAX_ACTIVE_BULLETS];
extern float playerX;
extern float playerY;
extern float playerInvulnTimer;
float getPlayerWidth(Assets &a);
float getPlayerHeight(Assets &a);
// Hearts
const int MAX_LIVES = 3;
int lives = MAX_LIVES;
const int MAX_LIFE_DROPS = 6;
const int MIN_LIFE_DROP_QUOTA = 1;
const int MAX_LIFE_DROP_QUOTA = 3;
const float LIFE_DROP_SPEED = 360.0f; // fast fall speed (px/sec)
const float LIFE_DROP_MIN_INTERVAL = 6.0f;
const float LIFE_DROP_MAX_INTERVAL = 10.0f;
const float LIFE_DROP_CHANCE = 0.70f;
int lifeDropQuota = 2;
int lifeDropsSpawned = 0;
string banner = "";
float bannerTimer = 0;
// lava lvl2
const float LAVA_SAFE_DURATION = 5.0f;
float lavaSafeTimer = 0.0f;
// Level 3 Enemy Hive & Arrows
const int MAX_HIVE_ARROWS = 64;
const float HIVE_ARROW_SPEED = 240.0f;
const float HIVE_FIRE_INTERVAL = 2.4f;
const float PLAYER_HIT_INVULN = 1.2f;
const int HIVE_MAX_HP = 12;
const float SHOT_ANIM_DURATION = 0.3f;
// Seed drops -> Bush obstacles
const int MAX_SEED_DROPS = 8;
const int MAX_BUSHES = 10;
const float SEED_FALL_SPEED = 190.0f;
const float SEED_SPAWN_MIN = 5.0f;
const float SEED_SPAWN_MAX = 9.5f;
#pragma endregion
// screen setting
#pragma region screen views
void updateGameView(RenderWindow &window);
void applyWindowMode(RenderWindow &window, bool fullscreen);
#pragma endregion
// Environment functions pngs
#pragma region Environment Funt declr
bool loadAssets(Assets &a);
bool loadTextures(Assets &a);
bool loadSounds(Assets &a);
bool loadMusic(Assets &a);
bool loadFont(Font &f, const string &path);
bool loadGameFont(Assets &a);
void setupSprites(Assets &a);
void playMusic(Assets &a, int idx);
#pragma endregion
// WINDOW & LOOP _DECLR
#pragma region Window and loop declr
void createGameWindow(RenderWindow &window);
void resetSession();
void handleWindowEvents(RenderWindow &window, bool &running);
void renderFrame(RenderWindow &window, Assets &a, float dt);
#pragma endregion
// FIRST MENU
#pragma region Menu and States Declr
void updateMenu(Assets &a, float dt, bool &running, RenderWindow &window);
void drawMenu(RenderWindow &window, Assets &a);
#pragma endregion
// PLAYER PRINT
#pragma region Player System
float getPlayerScale(Assets &a);
void resetPlayer(Assets &a);
void updatePlayer(Assets &a, float dt);
void drawPlayer(RenderWindow &window, Assets &a);
#pragma endregion
// Bullets-shooting
#pragma region Shooting System Declr
void resetBullets();
void updateBullets(Assets &a, float dt);
void drawBullets(RenderWindow &window, Assets &a);
#pragma endregion
// BEE SYSTEM
#pragma region Bee System Declr
void resetBees(int currentLevel);
void updateBees(Assets &a, float dt);
void drawBees(RenderWindow &window, Assets &a);
#pragma endregion
//   HONEYCOMB / HIVE - DECLR
#pragma region Comb System Declr
void resetCombs(int currentLevel);
float getCombWidth(Assets &a, bool isRed);
float getCombHeight(Assets &a, bool isRed);
void spawnCombAt(float x, float y, bool isRed);
void checkBulletCombCollision(Assets &a);
bool checkBeeCombCollision(Assets &a, float &x, float &y, int &dir, float halfW, float halfH, float cellH);
void drawCombs(RenderWindow &window, Assets &a);
#pragma endregion
//    BIRD SYSTEM - DECLR
#pragma region Bird System Declr
void resetBird();
void updateBird(Assets &a, float dt);
void drawBird(RenderWindow &window, Assets &a);
#pragma endregion
// LAVA
#pragma region Lava System Declr
void resetLavaHazard();
void updateLavaHazard(Assets &a, float dt);
void drawLavaHazard(RenderWindow &window, Assets &a);
#pragma endregion
// score board
#pragma region Score Board Declr
void drawHUD(RenderWindow &window, Assets &a);
#pragma endregion
// end game screens
#pragma region End Game Screens Declr
void updateEndStates(Assets &a, float dt, bool &running, RenderWindow &window);
void drawEndStates(RenderWindow &window, Assets &a);
#pragma endregion
// hearts system
#pragma region Hearts System Declr
void resetLifeDrops();
void updateLifeDrops(Assets &a, float dt);
void drawLifeDrops(RenderWindow &window, Assets &a);
void drawHearts(RenderWindow &window, Assets &a);
#pragma endregion
// lvl3 hive enemy
#pragma region Level 3 Hive Boss Declr
void resetHiveEnemy();
void updateHiveEnemy(Assets &a, float dt);
void drawHiveEnemy(RenderWindow &window, Assets &a);
#pragma endregion
// Bush&seed
#pragma region Bush Obstacle Declr
void resetBushSystem();
void updateBushSystem(Assets &a, float dt);
void checkBulletBushSeedCollision(Assets &a);
void drawBushSystem(RenderWindow &window, Assets &a);
#pragma endregion
//---------------------------------------
#pragma endregion
//===================================================
#pragma region Main Function
//==========================================

int main()
{
    srand(time(0));
    Assets assets;
    if (!loadAssets(assets))
    {
        cout << "Failed to load Assets!" << endl;
        return 1;
    }
    // starting
    resetSession();
    // playing music
    int currentTrack = -1;
    // createing window
    RenderWindow window;
    createGameWindow(window);
    Clock clock;
    bool running = true;
    while (running && window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f)
            dt = 0.05f;

        handleWindowEvents(window, running);
        if (gameState == STATE_MENU || gameState == STATE_LEVEL_SELECT)
        {
            updateMenu(assets, dt, running, window);
        }
        else if (gameState == STATE_PLAYING)
        {
            updatePlayer(assets, dt);
            updateBullets(assets, dt);
            updateBees(assets, dt);
            updateBird(assets, dt);
            updateHiveEnemy(assets, dt);
            updateBushSystem(assets, dt);
            updateLavaHazard(assets, dt);
            updateLifeDrops(assets, dt);
            checkBulletCombCollision(assets);
        }
        else if (gameState == STATE_GAME_OVER || gameState == STATE_LEVEL_COMPLETE || gameState == STATE_VICTORY)
        {
            updateEndStates(assets, dt, running, window);
        }
        int track = (gameState == STATE_MENU || gameState == STATE_LEVEL_SELECT) ? 3 : level - 1;
        if (track != currentTrack)
        {
            playMusic(assets, track);
            currentTrack = track;
        }
        renderFrame(window, assets, dt);
    }

    return 0;
}

//==========================================
#pragma endregion
//===================================================
#pragma region FUNCTION DEFINiTIONS
//==========================================
//        FUNCTION DEFINITIONS
//===========================================

// centering positions
void centerTextX(Text &txt, float screenW, float y)
{
    FloatRect bounds = txt.getLocalBounds();
    float x = (screenW - bounds.size.x) / 2.0f - bounds.position.x;
    txt.setPosition(V(x, y));
}
// window screens
#pragma region screen views
void updateGameView(RenderWindow &window)
{
    Vector2u winSize = window.getSize();
    if (winSize.x == 0 || winSize.y == 0)
        return;

    float windowAspect = static_cast<float>(winSize.x) / static_cast<float>(winSize.y);
    float targetAspect = LOGICAL_WIDTH / LOGICAL_HEIGHT;

    FloatRect viewport;
#ifdef SFML3
    viewport = FloatRect(V(0.0f, 0.0f), V(1.0f, 1.0f));
#else
    viewport = FloatRect(0.0f, 0.0f, 1.0f, 1.0f);
#endif

    if (windowAspect > targetAspect)
    {
        // Monitor is wider than 1.5x -> pillarbox (black bars left/right)
        float w = targetAspect / windowAspect;
        float x = (1.0f - w) * 0.5f;
#ifdef SFML3
        viewport = FloatRect(V(x, 0.0f), V(w, 1.0f));
#else
        viewport = FloatRect(x, 0.0f, w, 1.0f);
#endif
    }
    else if (windowAspect < targetAspect)
    {
        // Monitor is taller than 1.5x -> letterbox (black bars top/bottom)
        float h = windowAspect / targetAspect;
        float y = (1.0f - h) * 0.5f;
#ifdef SFML3
        viewport = FloatRect(V(0.0f, y), V(1.0f, h));
#else
        viewport = FloatRect(0.0f, y, 1.0f, h);
#endif
    }

    gameView.setSize(V(LOGICAL_WIDTH, LOGICAL_HEIGHT));
    gameView.setCenter(V(LOGICAL_WIDTH * 0.5f, LOGICAL_HEIGHT * 0.5f));
    gameView.setViewport(viewport);
    window.setView(gameView);
}
void applyWindowMode(RenderWindow &window, bool fullscreen)
{
    isFullscreen = fullscreen;

#ifdef SFML3
    VideoMode desktop = VideoMode::getDesktopMode();
    if (fullscreen)
    {
        window.create(desktop, "Buzz Bombers", State::Fullscreen);
    }
    else
    {
        unsigned int w = static_cast<unsigned int>(desktop.size.x * 0.8f);
        unsigned int h = static_cast<unsigned int>(w / 1.5f);
        if (h > static_cast<unsigned int>(desktop.size.y * 0.85f))
        {
            h = static_cast<unsigned int>(desktop.size.y * 0.85f);
            w = static_cast<unsigned int>(h * 1.5f);
        }
        window.create(VideoMode(Vector2u(w, h)), "Buzz Bombers", Style::Titlebar | Style::Close);
    }
#else
    VideoMode desktop = VideoMode::getDesktopMode();
    if (fullscreen)
    {
        window.create(desktop, "Buzz Bombers", Style::Fullscreen);
    }
    else
    {
        unsigned int w = static_cast<unsigned int>(desktop.width * 0.8f);
        unsigned int h = static_cast<unsigned int>(w / 1.5f);
        if (h > static_cast<unsigned int>(desktop.height * 0.85f))
        {
            h = static_cast<unsigned int>(desktop.height * 0.85f);
            w = static_cast<unsigned int>(h * 1.5f);
        }
        window.create(VideoMode(w, h), "Buzz Bombers", Style::Titlebar | Style::Close);
    }
#endif

    window.setFramerateLimit(60);
    updateGameView(window);
}
#pragma endregion
// LOADING ENVIRONMENT -DEFN
// Music & bg loading
#pragma region ENVIRONMANT LOADING DEFN
// all loading
bool loadAssets(Assets &a)
{
    bool ok = loadTextures(a) && loadSounds(a) && loadMusic(a) && loadGameFont(a);
    if (ok)
        setupSprites(a);
    return ok;
}
// players and obstacles loading
bool loadTextures(Assets &a)
{
    bool ok = 1;
    ok &= a.playerTex.loadFromFile("Textures/spray.png");
    ok &= a.bulletTex.loadFromFile("Textures/bullet.png");
    ok &= a.beeTex.loadFromFile("Textures/Regular_bee.png");
    ok &= a.fastTex.loadFromFile("Textures/Fast_bee.png");
    ok &= a.birdTex.loadFromFile("Textures/birds.png");
    ok &= a.combTex.loadFromFile("Textures/honeycomb.png");
    ok &= a.redCombTex.loadFromFile("Textures/honeycomb_red.png");
    ok &= a.hiveTex.loadFromFile("Textures/hive.png");
    ok &= a.flowerTex.loadFromFile("Textures/obstacles.png");
    ok &= a.bgTex.loadFromFile("Textures/Background_lvl1.png");
    ok &= a.groundTex.loadFromFile("Textures/ground_lvl1.png");
    ok &= a.heartTex.loadFromFile("Textures/heart.png");
    ok &= a.bg2Tex.loadFromFile("Textures/background_lvl2.png");
    ok &= a.ground2Tex.loadFromFile("Textures/ground_lvl2.png");
    ok &= a.lavaTex.loadFromFile("Textures/lava.png");
    ok &= a.moveTex.loadFromFile("Textures/player_moving.png");
    ok &= a.staticFireTex.loadFromFile("Textures/player_static_fire.png");
    ok &= a.recoilTex.loadFromFile("Textures/player_fire_recoil.png");
    ok &= a.bg3Tex.loadFromFile("Textures/background_lvl3.png");
    ok &= a.ground3Tex.loadFromFile("Textures/ground_lvl3.png");
    ok &= a.hiveEnemyTex.loadFromFile("Textures/hive_enemy.png");
    ok &= a.arrowTex.loadFromFile("Textures/arrow.png");
    ok &= a.seedTex.loadFromFile("Textures/seed.png");
    ok &= a.bushTex.loadFromFile("Textures/obstacles.png");
    return ok;
}
// small sounds loading
bool loadSounds(Assets &a)
{
    bool ok = 1;
    ok &= a.fireBuf.loadFromFile("Sound Effects/bullet.wav"); // fire sound
    ok &= a.hitBuf.loadFromFile("Sound Effects/kill.wav");    // beehit sound effect
    ok &= a.obstacleBuf.loadFromFile("Sound Effects/Obstacle.wav");
    return ok;
}
// bg music loading
bool loadMusic(Assets &a)
{
    bool ok = true;
    ok &= a.music[0].openFromFile("Music/lvl1.ogg");            // level 1 music
    ok &= a.music[1].openFromFile("Music/lvl2.mp3");            // level 2 music
    ok &= a.music[2].openFromFile("Music/lvl3.mp3");            // level 3 music
    ok &= a.music[3].openFromFile("Music/magical_journey.ogg"); // menu music
    return ok;
}
// font loading
bool loadFont(Font &f, const string &path)
{
#ifdef SFML3
    return f.openFromFile(path);
#else
    return f.loadFromFile(path);
#endif
}
// Game fonts loading
bool loadGameFont(Assets &a)
{
    bool ok = loadFont(a.font, "Fonts/font.ttf") ||
              loadFont(a.font, "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf") ||
              loadFont(a.font, "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf") ||
              loadFont(a.font, "C:/Windows/Fonts/arial.ttf");
    if (!ok)
        cout << "Error: could not load a font (put a .ttf at Fonts/font.ttf)" << endl;
    return ok;
}
// images
void setupSprites(Assets &a)
{

    // Background_Level1
    a.bgSpr.setTexture(a.bgTex, true);
    if (a.bgTex.getSize().x > 0 && a.bgTex.getSize().y > 0)
    {
        float bgScaleX = static_cast<float>(resolutionX) / static_cast<float>(a.bgTex.getSize().x);
        float bgScaleY = static_cast<float>(resolutionY) / static_cast<float>(a.bgTex.getSize().y);
        a.bgSpr.setScale(V(bgScaleX, bgScaleY));
    }
    a.bgSpr.setPosition(V(0.0f, 0.0f));
    // land level1
    const float GROUND_TARGET_HEIGHT = static_cast<float>(cell) * 2.0f;
    a.groundSpr.setTexture(a.groundTex, true);
    if (a.groundTex.getSize().x > 0 && a.groundTex.getSize().y > 0)
    {
        float groundScaleX = static_cast<float>(resolutionX) / static_cast<float>(a.groundTex.getSize().x);
        float groundScaleY = GROUND_TARGET_HEIGHT / static_cast<float>(a.groundTex.getSize().y);
        a.groundSpr.setScale(V(groundScaleX, groundScaleY));
    }
    a.groundSpr.setPosition(V(0.0f, static_cast<float>(GROUND_ROW) * static_cast<float>(cell)));
    //-----------------------------------------
    // player
    float s = getPlayerScale(a);
    a.playerSpr.setTexture(a.playerTex, true);
    a.playerSpr.setScale(V(s, s));
    //-----------------------------------------
    // bullet
    a.bulletSpr.setTexture(a.bulletTex, true);
    if (a.bulletTex.getSize().y > 0)
    {
        float bulletScale = (static_cast<float>(cell) * 0.5f) / static_cast<float>(a.bulletTex.getSize().y);
        a.bulletSpr.setScale(V(bulletScale, bulletScale));
    }
    // regular bee
    a.beeSpr.setTexture(a.beeTex, true);
    Vector2u beeSize = a.beeTex.getSize();
    if (beeSize.x > 0 && beeSize.y > 0)
    {
        bool isSheet = (beeSize.x >= beeSize.y * 1.6f);
        float frameW = isSheet ? static_cast<float>(beeSize.x) * 0.5f : static_cast<float>(beeSize.x);
        float frameH = static_cast<float>(beeSize.y);

        float beeScale = (static_cast<float>(cell) * 1.1f) / frameH;
        a.beeSpr.setScale(V(beeScale, beeScale));
        a.beeSpr.setOrigin(V(frameW * 0.5f, frameH * 0.5f));
    }

    // FAST BEE
    a.fastSpr.setTexture(a.fastTex, true);
    Vector2u fastSize = a.fastTex.getSize();
    if (fastSize.x > 0 && fastSize.y > 0)
    {
        bool isSheet = (fastSize.x >= fastSize.y * 1.6f);
        float frameW = isSheet ? static_cast<float>(fastSize.x) * 0.5f : static_cast<float>(fastSize.x);
        float frameH = static_cast<float>(fastSize.y);

        float fastScale = (static_cast<float>(cell) * 1.5f) / frameH;
        a.fastSpr.setScale(V(fastScale, fastScale));
        a.fastSpr.setOrigin(V(frameW * 0.5f, frameH * 0.5f));
    }
    // Bird
    a.birdSpr.setTexture(a.birdTex, true);
    Vector2u birdSize = a.birdTex.getSize();
    if (birdSize.x > 0 && birdSize.y > 0)
    {
        bool isSheet = (birdSize.x >= birdSize.y * 1.6f);
        float frameW = isSheet ? static_cast<float>(birdSize.x) * 0.5f : static_cast<float>(birdSize.x);
        float frameH = static_cast<float>(birdSize.y);

        float birdScale = (static_cast<float>(cell) * 1.9f) / frameH;
        a.birdSpr.setScale(V(birdScale, birdScale));
        a.birdSpr.setOrigin(V(frameW * 0.5f, frameH * 0.5f));
    }

    // Honey Comb
    a.combSpr.setTexture(a.combTex, true);
    if (a.combTex.getSize().y > 0)
    {
        float combScale = (static_cast<float>(cell) * 0.85f) / static_cast<float>(a.combTex.getSize().y);
        a.combSpr.setScale(V(combScale, combScale));
    }

    // red Comb
    a.redCombSpr.setTexture(a.redCombTex, true);
    if (a.redCombTex.getSize().y > 0)
    {
        float redCombScale = (static_cast<float>(cell) * 0.85f) / static_cast<float>(a.redCombTex.getSize().y);
        a.redCombSpr.setScale(V(redCombScale, redCombScale));
    }

    // hive
    a.hiveSpr.setTexture(a.hiveTex, true);
    if (a.hiveTex.getSize().y > 0)
    {
        float hiveScale = (static_cast<float>(cell) * 1.1f) / static_cast<float>(a.hiveTex.getSize().y);
        a.hiveSpr.setScale(V(hiveScale, hiveScale));
    }
    // flower
    a.flowerSpr.setTexture(a.flowerTex, true);
    if (a.flowerTex.getSize().y > 0)
    {
        float flowerScale = (static_cast<float>(cell) * 0.9f) / static_cast<float>(a.flowerTex.getSize().y);
        a.flowerSpr.setScale(V(flowerScale, flowerScale));
    }
    // Heart icon scaled relative to cell size
    const float HEART_TARGET_HEIGHT = static_cast<float>(cell) * 0.85f;
    a.heartSpr.setTexture(a.heartTex, true);
    if (a.heartTex.getSize().y > 0)
    {
        float heartScale = HEART_TARGET_HEIGHT / static_cast<float>(a.heartTex.getSize().y);
        a.heartSpr.setScale(V(heartScale, heartScale));
    }
    // Background_Level2
    a.bg2Spr.setTexture(a.bg2Tex, true);
    if (a.bg2Tex.getSize().x > 0 && a.bg2Tex.getSize().y > 0)
    {
        float bg2ScaleX = static_cast<float>(resolutionX) / static_cast<float>(a.bg2Tex.getSize().x);
        float bg2ScaleY = static_cast<float>(resolutionY) / static_cast<float>(a.bg2Tex.getSize().y);
        a.bg2Spr.setScale(V(bg2ScaleX, bg2ScaleY));
    }
    a.bg2Spr.setPosition(V(0.0f, 0.0f));

    // Ground_Level2 (covers the middle 5 of 7 segments, leaving outer left/right for lava)
    const float GROUND2_TARGET_HEIGHT = static_cast<float>(cell) * 2.0f;
    const float GROUND2_Y_OFFSET = static_cast<float>(cell) * 0.36f; // move up
    a.ground2Spr.setTexture(a.ground2Tex, true);
    if (a.ground2Tex.getSize().x > 0 && a.ground2Tex.getSize().y > 0)
    {
        float segW = resolutionX / 7.0f;
        float midW = segW * 5.0f;
        float g2ScaleX = midW / static_cast<float>(a.ground2Tex.getSize().x);
        float g2ScaleY = GROUND2_TARGET_HEIGHT / static_cast<float>(a.ground2Tex.getSize().y);
        a.ground2Spr.setScale(V(g2ScaleX, g2ScaleY));
        a.ground2Spr.setPosition(V(segW, static_cast<float>(GROUND_ROW) * static_cast<float>(cell) - GROUND2_Y_OFFSET));
    }

    // Lava segment sprite
    a.lavaSpr.setTexture(a.lavaTex, true);
    // Background_Level3
    a.bg3Spr.setTexture(a.bg3Tex, true);
    if (a.bg3Tex.getSize().x > 0 && a.bg3Tex.getSize().y > 0)
    {
        float bg3ScaleX = static_cast<float>(resolutionX) / static_cast<float>(a.bg3Tex.getSize().x);
        float bg3ScaleY = static_cast<float>(resolutionY) / static_cast<float>(a.bg3Tex.getSize().y);
        a.bg3Spr.setScale(V(bg3ScaleX, bg3ScaleY));
    }
    a.bg3Spr.setPosition(V(0.0f, 0.0f));

    // Ground_Level3
    const float GROUND3_TARGET_HEIGHT = static_cast<float>(cell) * 2.0f;
    a.ground3Spr.setTexture(a.ground3Tex, true);
    if (a.ground3Tex.getSize().x > 0 && a.ground3Tex.getSize().y > 0)
    {
        float g3ScaleX = static_cast<float>(resolutionX) / static_cast<float>(a.ground3Tex.getSize().x);
        float g3ScaleY = GROUND3_TARGET_HEIGHT / static_cast<float>(a.ground3Tex.getSize().y);
        a.ground3Spr.setScale(V(g3ScaleX, g3ScaleY));
    }
    a.ground3Spr.setPosition(V(0.0f, static_cast<float>(GROUND_ROW) * static_cast<float>(cell)));
    // Level 3 Enemy Hive
    a.hiveEnemySpr.setTexture(a.hiveEnemyTex, true);
    if (a.hiveEnemyTex.getSize().y > 0)
    {
        float hScale = (static_cast<float>(cell) * 2.4f) / static_cast<float>(a.hiveEnemyTex.getSize().y);
        a.hiveEnemySpr.setScale(V(hScale, hScale));
        a.hiveEnemySpr.setOrigin(V(static_cast<float>(a.hiveEnemyTex.getSize().x) * 0.5f,
                                   static_cast<float>(a.hiveEnemyTex.getSize().y) * 0.5f));
    }

    // Enemy Arrow (arrow.png points right by default)
    a.arrowSpr.setTexture(a.arrowTex, true);
    if (a.arrowTex.getSize().y > 0)
    {
        float aScale = (static_cast<float>(cell) * 0.75f) / static_cast<float>(a.arrowTex.getSize().y);
        a.arrowSpr.setScale(V(aScale, aScale));
        a.arrowSpr.setOrigin(V(static_cast<float>(a.arrowTex.getSize().x) * 0.5f,
                               static_cast<float>(a.arrowTex.getSize().y) * 0.5f));
    }
    // Falling seeds
    // Falling seeds
    a.seedSpr.setTexture(a.seedTex, true);
    a.seedTex.setSmooth(true);
    if (a.seedTex.getSize().y > 0)
    {
        float sScale = (static_cast<float>(cell) * 2.3f) / static_cast<float>(a.seedTex.getSize().y);
        a.seedSpr.setScale(V(sScale, sScale));
    }
    // Grounded bushes (sized so player can jump over them)
    a.bushSpr.setTexture(a.bushTex, true);
    if (a.bushTex.getSize().y > 0)
    {
        float bScale = (static_cast<float>(cell) * 1.35f) / static_cast<float>(a.bushTex.getSize().y);
        a.bushSpr.setScale(V(bScale, bScale));
    }
}
// music
void playMusic(Assets &a, int idx)
{
    for (int i = 0; i < 4; i++)
    {
        a.music[i].stop();
    }
#ifdef SFML3
    a.music[idx].setLooping(true);
#else
    a.music[idx].setLoop(true);
#endif

    a.music[idx].setVolume(30);
    a.music[idx].play();
}
#pragma endregion
// WINDOW & LOOP _Defn
#pragma region Window and loop Defn
// Game Window
void createGameWindow(RenderWindow &window)
{
#ifdef SFML3
    window.create(VideoMode(Vector2u(static_cast<unsigned>(resolutionX), static_cast<unsigned>(resolutionY))), "Buzz Bombers", Style::Close);
#else
    window.create(VideoMode(resolutionX, resolutionY), "Buzz Bombers", Style::Close);
#endif
    window.setFramerateLimit(60);
    updateGameView(window);
}
// GAME Restart
void resetSession()
{
    score = 0;
    MAGSLeft = 3;
    bulletsLeft = BULLETS_PER_MAG;
    nextBonus = 20000;
    level = 1;
    stateTimer = 0.0f;
    levelBonus = 0;
    banner = "";
    bannerTimer = 0.0f;
    menuInder = 0;
    lives = MAX_LIVES;
    resetBushSystem();
    resetLifeDrops();
    resetBullets();
    resetBird();
    resetLavaHazard();
}
// window events if to start or close
// window events if to start or close
void handleWindowEvents(RenderWindow &window, bool &running)
{
#ifdef SFML3
    while (auto event = window.pollEvent())
    {
        bool closedWindow = event->is<Event::Closed>();
        if (closedWindow)
        {
            running = false;
            window.close();
        }

        // window size changed -> recalculate the view
        if (event->is<Event::Resized>())
        {
            updateGameView(window);
        }

        // if key was pressed, key is escape if
        auto key = event->getIf<Event::KeyPressed>();
        if (key != nullptr && key->code == Keyboard::Key::Escape)
        {
            running = false;
            window.close();
        }

        // F11 or Alt+Enter -> toggle fullscreen
        if (key != nullptr && (key->code == Keyboard::Key::F11 || (key->alt && key->code == KEY_ENTER)))
        {
            applyWindowMode(window, !isFullscreen);
        }
    }
#else
    Event event;
    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
        {
            running = false;
            window.close();
        }

        // window size changed -> recalculate the view
        if (event.type == Event::Resized)
        {
            updateGameView(window);
        }

        if (event.type == Event::KeyPressed && event.key.code == Keyboard::Key::Escape)
        {
            running = false;
            window.close();
        }

        // F11 or Alt+Enter -> toggle fullscreen
        if (event.type == Event::KeyPressed &&
            (event.key.code == Keyboard::Key::F11 || (event.key.alt && event.key.code == KEY_ENTER)))
        {
            applyWindowMode(window, !isFullscreen);
        }
    }
#endif
}
// starting window, with their postions..
void renderFrame(RenderWindow &window, Assets &a, float dt)
{
    (void)dt;
    window.clear(Color(15, 20, 35));
    window.setView(gameView);

    if (gameState == STATE_MENU || gameState == STATE_LEVEL_SELECT)
    {
        drawMenu(window, a);
    }
    else if (gameState == STATE_PLAYING ||
             gameState == STATE_GAME_OVER ||
             gameState == STATE_LEVEL_COMPLETE ||
             gameState == STATE_VICTORY)
    {
        if (level == 1)
        {
            window.draw(a.bgSpr);
            window.draw(a.groundSpr);
        }
        else if (level == 2)
        {
            window.draw(a.bg2Spr);
            window.draw(a.ground2Spr);
            drawLavaHazard(window, a);
        }
        else if (level == 3)
        {
            window.draw(a.bg3Spr);
            window.draw(a.ground3Spr);
            drawLavaHazard(window, a);
        }
        drawBushSystem(window, a);
        drawPlayer(window, a);
        drawBullets(window, a);
        drawCombs(window, a);
        drawBees(window, a);
        drawHiveEnemy(window, a);
        // drawHiveEnemy(window, a);
        drawBird(window, a);
        drawHearts(window, a);
        drawLifeDrops(window, a);
        drawHUD(window, a);

        if (gameState != STATE_PLAYING)
        {
            drawEndStates(window, a);
        }
    }

    window.display();
}
#pragma endregion
// First Menu
#pragma region Menu and States Defn
float keyCooldown = 0.0f;
void updateMenu(Assets &a, float dt, bool &running, RenderWindow &window)
{
    if (keyCooldown > 0.0f)
    {
        keyCooldown -= dt;
        if (keyCooldown < 0.0f)
        {
            keyCooldown = 0.0f;
        }
    }
    if (keyCooldown > 0.0f)
        return;
    bool moveup = Keyboard::isKeyPressed(Keyboard::Key::Up) || Keyboard::isKeyPressed(Keyboard::Key::W);
    bool moveDown = Keyboard::isKeyPressed(Keyboard::Key::Down) || Keyboard::isKeyPressed(Keyboard::Key::S);
    bool altHeld = Keyboard::isKeyPressed(Keyboard::Key::LAlt) || Keyboard::isKeyPressed(Keyboard::Key::RAlt);
    bool selectKey = (!altHeld && Keyboard::isKeyPressed(KEY_ENTER)) || Keyboard::isKeyPressed(Keyboard::Key::Space);
    if (gameState == STATE_MENU)
    {
        if (moveup || moveDown)
        {
            menuInder = (menuInder == 0) ? 1 : 0;
            keyCooldown = 0.18f;
        }
        else if (selectKey)
        {
            keyCooldown = 0.22f;
            if (menuInder == 0)
            {
                gameState = STATE_LEVEL_SELECT;
                menuInder = level - 1;
            }
            else
            {
                running = false;
                window.close();
            }
        }
    }
    else if (gameState == STATE_LEVEL_SELECT)
    {
        if (moveDown)
        {
            menuInder = (menuInder + 1) % 3;
            keyCooldown = 0.18f;
        }
        else if (moveup)
        {
            menuInder = (menuInder + 2) % 3;
            keyCooldown = 0.18f;
        }
        else if (selectKey)
        {
            int chosenLevel = menuInder + 1;
            resetSession();
            level = chosenLevel;
            resetPlayer(a);
            resetBees(chosenLevel);
            resetCombs(chosenLevel);
            resetHiveEnemy();
            ;
            gameState = STATE_PLAYING;
            keyCooldown = 0.20f;
        }
    }
    else if (selectKey)
    {
        int chosenLevel = menuInder + 1;
        resetSession();
        level = chosenLevel;
        resetPlayer(a);
        resetBees(chosenLevel);
        gameState = STATE_PLAYING;
        keyCooldown = 0.20f;
    }
}
void drawMenu(RenderWindow &window, Assets &a)
{
    if (gameState == STATE_MENU)
    {
#ifdef SFML3
        Text title(a.font, "BUZZBOMBERS", 44);
        Text optPlay(a.font, (menuInder == 0 ? "> PLAY /LEVEL SELECT " : " PLAY /LEVEL SELECT "), 28);
        Text optQuit(a.font, (menuInder == 1 ? "> QUIT" : " QUIT"), 28);
        Text controls(a.font, "W/S or UP/DOWN to move ,Enter/Space tp select  |  [F11] Toggle Fullscreen", 18);
#else
        Text title("BUZZ BOMBERS", a.font, 44);
        Text optPlay(menuInder == 0 ? "> PLAY / LEVEL SELECT" : "  PLAY / LEVEL SELECT", a.font, 28);
        Text optQuit(menuInder == 1 ? "> QUIT" : "  QUIT", a.font, 28);
        Text controls("W/S or Up/Down to move, Enter/Space to select  |  [F11] Toggle Fullscreen", a.font, 18);
#endif
        // setting colors and postions of menu texts
        title.setFillColor(Color::Yellow);
        centerTextX(title, resolutionX, resolutionY / 5);

        optPlay.setFillColor(menuInder == 0 ? Color::Green : Color::White);
        centerTextX(optPlay, resolutionX, resolutionY / 5 + (static_cast<float>(1) / 5.0) * resolutionY);

        optQuit.setFillColor(menuInder == 1 ? Color::Green : Color::White);
        centerTextX(optQuit, resolutionX, resolutionY / 5 + (static_cast<float>(1.5) / 5.0) * resolutionY);

        controls.setFillColor(Color(180, 190, 210));
        centerTextX(controls, resolutionX, resolutionY / 5 + (static_cast<float>(3) / 5.0) * resolutionY);

        // drwaing em
        window.draw(title);
        window.draw(optPlay);
        window.draw(optQuit);
        window.draw(controls);
    }
    // IF SELECTED ANY SELECTION TO THE LEVELS
    else if (gameState == STATE_LEVEL_SELECT)
    {
#ifdef SFML3
        Text heading(a.font, "CHOOSE LEVEL", 40);
        Text lvl1(a.font, (menuInder == 0 ? ">LEVEL 1" : " LEVEL 1 * EASY"), 28);
        Text lvl2(a.font, (menuInder == 1 ? ">LEVEL 2" : " LEVEL 2 * MEDIUM"), 28);
        Text lvl3(a.font, (menuInder == 2 ? ">LEVEL 3" : " LEVEL 3 * HARD"), 28);
        Text hint(a.font, "W/S or Up/Down to choose, Enter/Space to start", 18);
#else
        Text heading("CHOOSE LEVEL", a.font, 40);
        Text lvl1(menuInder == 0 ? "> LEVEL 1" : "  LEVEL 1", a.font, 28);
        Text lvl2(menuInder == 1 ? "> LEVEL 2" : "  LEVEL 2", a.font, 28);
        Text lvl3(menuInder == 2 ? "> LEVEL 3" : "  LEVEL 3", a.font, 28);
        Text hint("W/S or Up/Down to choose, Enter/Space to start", a.font, 18);
#endif

        // now setting positions and colors..
        heading.setFillColor(Color::Cyan);
        centerTextX(heading, resolutionX, resolutionY / 6.0f);

        lvl1.setFillColor(menuInder == 0 ? Color::Green : Color::White);
        centerTextX(lvl1, resolutionX, resolutionY * 0.36f);

        lvl2.setFillColor(menuInder == 1 ? Color::Green : Color::White);
        centerTextX(lvl2, resolutionX, resolutionY * 0.45f);

        lvl3.setFillColor(menuInder == 2 ? Color::Green : Color::White);
        centerTextX(lvl3, resolutionX, resolutionY * 0.54f);

        hint.setFillColor(Color(180, 190, 210));
        centerTextX(hint, resolutionX, resolutionY * 0.75f);
        // drawing em down now
        window.draw(heading);
        window.draw(lvl1);
        window.draw(lvl2);
        window.draw(lvl3);
        window.draw(hint);
    }
}
#pragma endregion

// HIVE ENEMY
#pragma region Level 3 Hive Boss Defn
struct HiveEnemy
{
    bool active;
    int hp;
    float x;
    float y;
    float vx;
    float fireTimer;
    float hitFlashTimer;
    float phaseOffset;
};
struct HiveArrow
{
    bool active;
    float x;
    float y;
    float vx;
    float vy;
    float angleDeg;
};

HiveEnemy hiveEnemy;
HiveArrow hiveArrows[MAX_HIVE_ARROWS];

static void spawnHiveArrow(float x, float y, float angleRad, float speed)
{
    for (int i = 0; i < MAX_HIVE_ARROWS; i++)
    {
        if (!hiveArrows[i].active)
        {
            hiveArrows[i].active = true;
            hiveArrows[i].x = x;
            hiveArrows[i].y = y;
            hiveArrows[i].vx = cos(angleRad) * speed;
            hiveArrows[i].vy = sin(angleRad) * speed;
            hiveArrows[i].angleDeg = angleRad * 180.0f / 3.14159265f;
            return;
        }
    }
}

static void fireArrowRing(float originX, float originY, int count = 12, float spinOffset = 0.0f)
{
    const float TWO_PI = 6.2831853f;
    for (int i = 0; i < count; i++)
    {
        float angle = spinOffset + (TWO_PI * static_cast<float>(i)) / static_cast<float>(count);
        spawnHiveArrow(originX, originY, angle, HIVE_ARROW_SPEED);
    }
}

void resetHiveEnemy()
{
    playerInvulnTimer = 0.0f;

    for (int i = 0; i < MAX_HIVE_ARROWS; i++)
    {
        hiveArrows[i].active = false;
        hiveArrows[i].x = 0.0f;
        hiveArrows[i].y = 0.0f;
        hiveArrows[i].vx = 0.0f;
        hiveArrows[i].vy = 0.0f;
        hiveArrows[i].angleDeg = 0.0f;
    }

    hiveEnemy.active = (level == 3);
    hiveEnemy.hp = HIVE_MAX_HP;
    hiveEnemy.x = resolutionX * 0.5f;
    hiveEnemy.y = static_cast<float>(cell) * 4.2f;
    hiveEnemy.vx = 110.0f;
    hiveEnemy.fireTimer = 1.2f;
    hiveEnemy.hitFlashTimer = 0.0f;
    hiveEnemy.phaseOffset = 0.0f;
}

void updateHiveEnemy(Assets &a, float dt)
{
    if (playerInvulnTimer > 0.0f)
    {
        playerInvulnTimer -= dt;
        if (playerInvulnTimer < 0.0f)
            playerInvulnTimer = 0.0f;
    }

    if (level != 3 || gameState != STATE_PLAYING)
        return;

    // 1. Update enemy hive movement & radial arrow bursts
    if (hiveEnemy.active)
    {
        if (hiveEnemy.hitFlashTimer > 0.0f)
        {
            hiveEnemy.hitFlashTimer -= dt;
            if (hiveEnemy.hitFlashTimer < 0.0f)
                hiveEnemy.hitFlashTimer = 0.0f;
        }

        hiveEnemy.phaseOffset += dt * 2.2f;
        hiveEnemy.x += hiveEnemy.vx * dt;

        float marginX = static_cast<float>(cell) * 2.0f;
        if (hiveEnemy.x < marginX)
        {
            hiveEnemy.x = marginX;
            hiveEnemy.vx = -hiveEnemy.vx;
        }
        else if (hiveEnemy.x > resolutionX - marginX)
        {
            hiveEnemy.x = resolutionX - marginX;
            hiveEnemy.vx = -hiveEnemy.vx;
        }

        float drawY = hiveEnemy.y + sin(hiveEnemy.phaseOffset) * 14.0f;

        // Player bullets can damage the hive
        float bulletW = static_cast<float>(a.bulletTex.getSize().x) * a.bulletSpr.getScale().x;
        float bulletH = static_cast<float>(a.bulletTex.getSize().y) * a.bulletSpr.getScale().y;
        float hiveHalfW = static_cast<float>(a.hiveEnemyTex.getSize().x) * a.hiveEnemySpr.getScale().x * 0.42f;
        float hiveHalfH = static_cast<float>(a.hiveEnemyTex.getSize().y) * a.hiveEnemySpr.getScale().y * 0.42f;

        for (int b = 0; b < MAX_ACTIVE_BULLETS; b++)
        {
            if (!bullets[b].active)
                continue;

            bool overlapX = (bullets[b].x + bulletW > hiveEnemy.x - hiveHalfW) && (bullets[b].x < hiveEnemy.x + hiveHalfW);
            bool overlapY = (bullets[b].y + bulletH > drawY - hiveHalfH) && (bullets[b].y < drawY + hiveHalfH);

            if (overlapX && overlapY)
            {
                bullets[b].active = false;
                hiveEnemy.hp--;
                hiveEnemy.hitFlashTimer = 0.12f;
                score += 100;
                a.hitSnd.play();

                if (hiveEnemy.hp <= 0)
                {
                    hiveEnemy.active = false;
                    score += 1000;
                    fireArrowRing(hiveEnemy.x, drawY, 8, 0.0f); // final scatter burst
                    break;
                }
            }
        }

        // Fire arrows in all directions periodically
        hiveEnemy.fireTimer -= dt;
        if (hiveEnemy.active && hiveEnemy.fireTimer <= 0.0f)
        {
            float spin = (hiveEnemy.hp <= HIVE_MAX_HP / 2) ? 0.26f : 0.0f;
            fireArrowRing(hiveEnemy.x, drawY, 12, spin);
            hiveEnemy.fireTimer = (hiveEnemy.hp <= HIVE_MAX_HP / 2) ? 1.65f : HIVE_FIRE_INTERVAL;
            a.obstacleSnd.play();
        }
    }

    // 2. Move arrows & check player collision
    float playerW = getPlayerWidth(a);
    float playerH = getPlayerHeight(a);
    float pLeft = playerX + playerW * 0.2f;
    float pRight = playerX + playerW * 0.8f;
    float pTop = playerY + playerH * 0.15f;
    float pBottom = playerY + playerH * 0.9f;
    float arrowHitR = static_cast<float>(cell) * 0.28f;

    for (int i = 0; i < MAX_HIVE_ARROWS; i++)
    {
        if (!hiveArrows[i].active)
            continue;

        hiveArrows[i].x += hiveArrows[i].vx * dt;
        hiveArrows[i].y += hiveArrows[i].vy * dt;

        if (hiveArrows[i].x < -60.0f || hiveArrows[i].x > resolutionX + 60.0f ||
            hiveArrows[i].y < -60.0f || hiveArrows[i].y > resolutionY + 60.0f)
        {
            hiveArrows[i].active = false;
            continue;
        }

        if (playerInvulnTimer <= 0.0f)
        {
            bool hitX = (hiveArrows[i].x + arrowHitR > pLeft) && (hiveArrows[i].x - arrowHitR < pRight);
            bool hitY = (hiveArrows[i].y + arrowHitR > pTop) && (hiveArrows[i].y - arrowHitR < pBottom);

            if (hitX && hitY)
            {
                hiveArrows[i].active = false;
                lives--;
                playerInvulnTimer = PLAYER_HIT_INVULN;
                a.obstacleSnd.play();

                if (lives <= 0)
                {
                    lives = 0;
                    keyCooldown = 0.25f;
                    gameState = STATE_GAME_OVER;
                    return;
                }
            }
        }
    }
}

void drawHiveEnemy(RenderWindow &window, Assets &a)
{
    if (level != 3)
        return;

    // Draw arrows
    for (int i = 0; i < MAX_HIVE_ARROWS; i++)
    {
        if (!hiveArrows[i].active)
            continue;

        a.arrowSpr.setPosition(V(hiveArrows[i].x, hiveArrows[i].y));
#ifdef SFML3
        a.arrowSpr.setRotation(degrees(hiveArrows[i].angleDeg));
#else
        a.arrowSpr.setRotation(hiveArrows[i].angleDeg);
#endif
        window.draw(a.arrowSpr);
    }

    // Draw enemy hive
    if (hiveEnemy.active && a.hiveEnemyTex.getSize().x > 0)
    {
        float drawY = hiveEnemy.y + sin(hiveEnemy.phaseOffset) * 14.0f;
        a.hiveEnemySpr.setPosition(V(hiveEnemy.x, drawY));
        a.hiveEnemySpr.setColor(hiveEnemy.hitFlashTimer > 0.0f ? Color(255, 130, 130) : Color::White);
        window.draw(a.hiveEnemySpr);
        a.hiveEnemySpr.setColor(Color::White);
    }
}
#pragma endregion
// PLAYER SYSTEM
#pragma region Player System Defn

float playerX = 0.0f;
float playerY = 0.0f;
float playerVy = 0.0f;
bool onGround = true;
bool playerMoving = false;
float walkClock = 0.0f;
float shotAnimTimer = 0.0f;
float playerInvulnTimer = 0.0f;

const float Player_Speed = 320.0f;
const float Jump_speed = -620.f;
const float Gravity = 1450.0f;
const float Player_target_height = static_cast<float>(cell) * 2.2f;
const float GROUND_SURFACE_OFFSET = 2.0f * cell;
// functions
// getting back to ground
float getPlayerGroundY()
{
    float baseY = static_cast<float>(GROUND_ROW * cell) - GROUND_SURFACE_OFFSET;
    if (level == 2 || level == 3)
        baseY += static_cast<float>(cell) * 0.58f;
    return baseY;
}
// scaling player png
float getPlayerScale(Assets &a)
{
    float texH = static_cast<float>(a.playerTex.getSize().y);
    if (texH <= 0.0f)
        return 0.1f;
    return Player_target_height / texH;
}
// player width
float getPlayerWidth(Assets &a)
{
    return static_cast<float>(a.playerTex.getSize().x) * a.playerSpr.getScale().x;
}
// player height
float getPlayerHeight(Assets &a)
{
    return static_cast<float>(a.playerTex.getSize().y) * a.playerSpr.getScale().y;
}
// starting player positions
void resetPlayer(Assets &a)
{
    float drawW = getPlayerWidth(a);
    playerX = (static_cast<float>(resolutionX) - drawW) / 2.0f;
    playerY = getPlayerGroundY();
    playerVy = 0.0f;
    onGround = true;
    playerMoving = false;
    walkClock = 0.0f;
    shotAnimTimer = 0.0f;
    a.playerSpr.setPosition(V(playerX, playerY));
}
// updating on go
void updatePlayer(Assets &a, float dt)
{
    float moveDir = 0.0f;
    if (Keyboard::isKeyPressed(Keyboard::Key::Left) || Keyboard::isKeyPressed(Keyboard::Key::A))
    {
        moveDir -= 1.0f;
    }
    if (Keyboard::isKeyPressed(Keyboard::Key::Right) || Keyboard::isKeyPressed(Keyboard::Key::D))
    {
        moveDir += 1.0f;
    }
    playerX += moveDir * Player_Speed * dt;
    // setting horizontal boundaries..
    float drawW = getPlayerWidth(a);
    float maxX = static_cast<float>(resolutionX) - drawW;
    if (playerX < 0.0f)
        playerX = 0.0f;
    if (playerX > maxX)
        playerX = maxX;
    // jumping logic
    bool jumpInput = Keyboard::isKeyPressed(Keyboard::Key::Up) || Keyboard::isKeyPressed(Keyboard::Key::W);
    if (jumpInput && onGround)
    {
        playerVy = Jump_speed;
        onGround = false;
    }
    // PHYSICS OF GRAVITY
    playerVy += Gravity * dt;
    playerY += playerVy * dt;
    // now landing
    float groundY = getPlayerGroundY();
    if (playerY >= groundY)
    {
        playerY = groundY;
        playerVy = 0.0f;
        onGround = true;
    }
    a.playerSpr.setPosition(V(playerX, playerY));
    playerMoving = (moveDir != 0.0f);
    walkClock = playerMoving ? walkClock + dt : 0.0f;
    if (shotAnimTimer > 0.0f)
        shotAnimTimer -= dt;
}
// printing player
void drawPlayer(RenderWindow &window, Assets &a)
{
    static Clock breathClock;

    bool firing = shotAnimTimer > 0.0f;
    const Texture *tex = &a.playerTex;
    int frames = 1;
    int frame = 0;
    float stretch = 1.0f;

    if (playerMoving)
    {
        tex = firing ? &a.staticFireTex : &a.moveTex;
        frames = 3;
        frame = static_cast<int>(walkClock * 8.0f) % 3;
    }
    else if (firing)
    {
        tex = &a.staticFireTex;
        frames = 3;
        // Cycle through the 3 firing/recoil frames over the shot duration
        float progress = 1.0f - (shotAnimTimer / SHOT_ANIM_DURATION);
        if (progress < 0.0f)
            progress = 0.0f;
        if (progress > 0.999f)
            progress = 0.999f;
        frame = static_cast<int>(progress * 3.0f);
    }
    else
    {
        // Breathing
        stretch = 1.0f + 0.025f * sin(breathClock.getElapsedTime().asSeconds() * 3.0f);
    }

    Vector2u texSize = tex->getSize();
    if (texSize.x == 0 || texSize.y == 0 || frames <= 0)
        return;

    int frameW = static_cast<int>(texSize.x) / frames;
    int frameH = static_cast<int>(texSize.y);

    a.animSpr.setTexture(*tex, true);
#ifdef SFML3
    a.animSpr.setTextureRect(IntRect(Vector2i(frame * frameW, 0), Vector2i(frameW, frameH)));
#else
    a.animSpr.setTextureRect(IntRect(frame * frameW, 0, frameW, frameH));
#endif

    float scale = Player_target_height / static_cast<float>(frameH);
    float kick = firing ? 3.0f : 0.0f; // recoil

    a.animSpr.setScale(V(scale, scale * stretch));
    a.animSpr.setOrigin(V(frameW * 0.5f, static_cast<float>(frameH)));
    a.animSpr.setPosition(V(playerX + getPlayerWidth(a) * 0.5f, playerY + getPlayerHeight(a) + kick));

    Color old = a.animSpr.getColor();
    if (playerInvulnTimer > 0.0f && static_cast<int>(playerInvulnTimer * 12.0f) % 2 == 0)
        a.animSpr.setColor(Color(255, 255, 255, 120));

    window.draw(a.animSpr);
    a.animSpr.setColor(old);
}
#pragma endregion
// Shooting & Ammo
#pragma region Shooting System Defn

const float BULLET_SPEED = 600.0f;
const float FIRE_COOLDOWN = 0.3f;
const float RELOAD_TIME = 2.0f;
Bullet bullets[MAX_ACTIVE_BULLETS];
float fireTimer = 0.0f;
float reloadTimer = 0.0f;
bool isReloading = false;
bool wasReloadHeld = false;
// reseting bullet
void resetBullets()
{
    for (int i = 0; i < MAX_ACTIVE_BULLETS; i++)
    {
        bullets[i].active = false;
        bullets[i].x = 0.0f;
        bullets[i].y = 0.0f;
    }
    fireTimer = 0.0f;
    reloadTimer = 0.0f;
    isReloading = false;
    wasReloadHeld = false;
    bulletsLeft = BULLETS_PER_MAG;
}
// Reloading
void startReload()
{
    if (isReloading || bulletsLeft == BULLETS_PER_MAG)
    {
        return;
    }
    isReloading = true;
    reloadTimer = RELOAD_TIME;
}
// Spawning bullet
void spawnBullet(Assets &a)
{
    for (int i = 0; i < MAX_ACTIVE_BULLETS; i++)
    {
        if (!bullets[i].active)
        {
            float drawW = getPlayerWidth(a);
            float drawH = getPlayerHeight(a);
            float bulletW = static_cast<float>(a.bulletTex.getSize().x) * a.bulletSpr.getScale().x;

            bullets[i].active = true;
            bullets[i].x = playerX + (drawW - bulletW) * 0.7f;
            bullets[i].y = playerY - 1.0f;

            bulletsLeft--;
            fireTimer = FIRE_COOLDOWN;
            shotAnimTimer = FIRE_COOLDOWN;
            // reloading when the last bullet is fired
            if (bulletsLeft <= 0)
            {
                bulletsLeft = 0;
                startReload();
            }
#ifdef SFML3
            a.fireSnd.play();
#else
            a.fireSnd.play();
#endif
            return;
        }
    }
}
// update bullet
void updateBullets(Assets &a, float dt)
{
    // fire timing
    if (fireTimer > 0.0f)
    {
        fireTimer -= dt;
        if (fireTimer < 0.0f)
            fireTimer = 0.0f;
    }
    // reloading
    if (isReloading)
    {
        reloadTimer -= dt;
        if (reloadTimer <= 0.0f)
        {
            reloadTimer = 0.0f;
            isReloading = false;
            bulletsLeft = BULLETS_PER_MAG;
        }
    }
    // Reloading when R is pressed
    bool reloadDown = Keyboard::isKeyPressed(Keyboard::Key::R);
    bool reloadJustPressed = reloadDown && !wasReloadHeld;
    if (reloadJustPressed)
    {
        startReload();
    }
    // spawinging bullets upon Space/f is pressed
    bool firePressed = Keyboard::isKeyPressed(Keyboard::Key::Space) || Keyboard::isKeyPressed(Keyboard::Key::F);
    if (firePressed && !isReloading && fireTimer <= 0.0f && bulletsLeft > 0)
    {
        spawnBullet(a);
    }
    // bullet speed & dimension
    for (int i = 0; i < MAX_ACTIVE_BULLETS; i++)
    {
        if (bullets[i].active)
        {
            bullets[i].y -= BULLET_SPEED * dt;
            if (bullets[i].y < -40.0f)
            {
                bullets[i].active = false;
            }
        }
    }
}
// drawing bullet
void drawBullets(RenderWindow &window, Assets &a)
{
    for (int i = 0; i < MAX_ACTIVE_BULLETS; i++)
    {
        if (bullets[i].active)
        {
            a.bulletSpr.setPosition(V(bullets[i].x, bullets[i].y));
            window.draw(a.bulletSpr);
        }
    }
}
//-----------------------------------------------
#pragma endregion
// Bee System
#pragma region BEE System
const int MAX_BEES = 48;
const int BEE_TYPE_REGULAR = 0;
const int BEE_TYPE_FAST = 1;

struct Bee
{
    bool active;
    int type;
    float x;
    float y;
    float speed;
    int dir;
    float animTimer;
    int animFrame;
};
Bee bees[MAX_BEES];
int remainingRegularBees = 0;
int remainingFastBees = 0;
float beeSpawnTimer = 0.0f;
// resetBees
void resetBees(int currentLevel)
{
    int idx = currentLevel - 1;
    if (idx < 0)
        idx = 0;
    if (idx > 2)
        idx = 2;
    for (int i = 0; i < MAX_BEES; i++)
    {
        bees[i].active = false;
        bees[i].type = BEE_TYPE_REGULAR;
        bees[i].x = 0.0f;
        bees[i].y = 0.0f;
        bees[i].speed = regularSpeed[idx];
        bees[i].dir = 1;
        bees[i].animTimer = 0.0f;
        bees[i].animFrame = 0;
    }
    remainingRegularBees = levelRegularBees[idx];
    remainingFastBees = levelFastBees[idx];
    beeSpawnTimer = 0.4f;
}
// Bee spawn
void spawnOneBee(int currentLevel)
{
    int idx = currentLevel - 1;
    if (idx < 0)
        idx = 0;
    if (idx > 2)
        idx = 2;
    // bees end!
    if (remainingRegularBees <= 0 && remainingFastBees <= 0)
        return;
    for (int i = 0; i < MAX_BEES; i++)
    {
        if (!bees[i].active)
        {
            // selecting fast or not 33% chance
            bool pickFast = false;
            if (remainingFastBees > 0 && remainingRegularBees > 0)
            {
                pickFast = (rand() % 3 == 0);
            }
            else if (remainingFastBees > 0)
            {
                pickFast = true;
            }
            // now making em active
            bees[i].active = true;
            bees[i].type = pickFast ? BEE_TYPE_FAST : BEE_TYPE_REGULAR;
            bees[i].speed = pickFast ? fastSpeed[idx] : regularSpeed[idx];
            bees[i].dir = (rand() % 2 == 0) ? 1 : -1;
            bees[i].animTimer = 0.0f;
            bees[i].animFrame = 0;

            int startCol = 1 + (rand() % (COLS - 2));
            bees[i].x = static_cast<float>(startCol * cell) + cell * 0.5f;
            bees[i].y = static_cast<float>(FIRST_TIER_ROW * cell) + cell * 0.5f;

            if (pickFast)
                remainingFastBees--;
            else
                remainingRegularBees--;
            return;
        }
    }
}
// getting venter pos Bee
void getBeeHalfExtents(Assets &a, int beeType, float &halfW, float &halfH)
{
    Texture &tex = (beeType == BEE_TYPE_FAST) ? a.fastTex : a.beeTex;
    Sprite &spr = (beeType == BEE_TYPE_FAST) ? a.fastSpr : a.beeSpr;

    Vector2u texSize = tex.getSize();
    if (texSize.x == 0 || texSize.y == 0)
    {
        halfW = static_cast<float>(cell) * 0.35f;
        halfH = static_cast<float>(cell) * 0.35f;
        return;
    }

    bool isSheet = (texSize.x >= texSize.y * 1.6f);
    float frameW = isSheet ? static_cast<float>(texSize.x) * 0.5f : static_cast<float>(texSize.x);
    float frameH = static_cast<float>(texSize.y);

    float absScaleX = (spr.getScale().x < 0.0f) ? -spr.getScale().x : spr.getScale().x;
    float absScaleY = (spr.getScale().y < 0.0f) ? -spr.getScale().y : spr.getScale().y;

    float drawW = frameW * absScaleX;
    float drawH = frameH * absScaleY;

    // Tighter body extents so nearby bullets don't trigger phantom hits on the fast bee
    if (beeType == BEE_TYPE_FAST)
    {
        halfW = drawW * 0.24f;
        halfH = drawH * 0.26f;
    }
    else
    {
        halfW = drawW * 0.32f;
        halfH = drawH * 0.32f;
    }
}
// Checking the collision
void checkBulletBeeCollision(Assets &a)
{
    float bulletW = static_cast<float>(a.bulletTex.getSize().x) * a.bulletSpr.getScale().x;
    float bulletH = static_cast<float>(a.bulletTex.getSize().y) * a.bulletSpr.getScale().y;
    if (bulletW <= 0.0f)
        bulletW = static_cast<float>(cell) * 0.2f;
    if (bulletH <= 0.0f)
        bulletH = static_cast<float>(cell) * 0.4f;

    for (int b = 0; b < MAX_ACTIVE_BULLETS; b++)
    {
        if (!bullets[b].active)
            continue;

        float bLeft = bullets[b].x;
        float bRight = bullets[b].x + bulletW;
        float bTop = bullets[b].y;
        float bBottom = bullets[b].y + bulletH;

        for (int i = 0; i < MAX_BEES; i++)
        {
            if (!bees[i].active)
                continue;

            float beeHalfW = 0.0f;
            float beeHalfH = 0.0f;
            getBeeHalfExtents(a, bees[i].type, beeHalfW, beeHalfH);

            bool overlapX = (bRight > bees[i].x - beeHalfW) && (bLeft < bees[i].x + beeHalfW);
            bool overlapY = (bBottom > bees[i].y - beeHalfH) && (bTop < bees[i].y + beeHalfH);

            if (overlapX && overlapY)
            {
                bool isFast = (bees[i].type == BEE_TYPE_FAST);
                float combW = getCombWidth(a, isFast);
                float combH = getCombHeight(a, isFast);
                spawnCombAt(bees[i].x - combW * 0.5f, bees[i].y - combH * 0.5f, isFast);

                bullets[b].active = false;
                bees[i].active = false;
                bees[i].animTimer = 0.0f;
                bees[i].animFrame = 0;
                score += isFast ? 250 : 100;
                a.hitSnd.play();
                break;
            }
        }
    }
}
// UpdateBees
void updateBees(Assets &a, float dt)
{
    int idx = level - 1;
    if (idx < 0)
        idx = 0;
    if (idx > 2)
        idx = 2;

    beeSpawnTimer -= dt;
    if (beeSpawnTimer <= 0.0f && (remainingRegularBees > 0 || remainingFastBees > 0))
    {
        spawnOneBee(level);
        beeSpawnTimer = levelSpawnGap[idx];
    }

    float minX = static_cast<float>(cell);
    float maxX = resolutionX - static_cast<float>(cell);
    float maxBeeY = static_cast<float>(LAST_BEE_ROW * cell);

    for (int i = 0; i < MAX_BEES; i++)
    {
        if (!bees[i].active)
            continue;

        // Animate wings only for active bees (faster flap for fast bees)
        float flapInterval = (bees[i].type == BEE_TYPE_FAST) ? 0.08f : 0.14f;
        bees[i].animTimer += dt;
        if (bees[i].animTimer >= flapInterval)
        {
            bees[i].animTimer = 0.0f;
            bees[i].animFrame = (bees[i].animFrame == 0) ? 1 : 0;
        }

        bees[i].x += bees[i].dir * bees[i].speed * dt;

        // Turn around and drop down one grid row when hitting left/right edges
        if (bees[i].x < minX)
        {
            bees[i].x = minX;
            bees[i].dir = 1;
            bees[i].y += static_cast<float>(cell);
        }
        else if (bees[i].x > maxX)
        {
            bees[i].x = maxX;
            bees[i].dir = -1;
            bees[i].y += static_cast<float>(cell);
        }

        float beeHalfW = 0.0f;
        float beeHalfH = 0.0f;
        getBeeHalfExtents(a, bees[i].type, beeHalfW, beeHalfH);

        checkBeeCombCollision(a, bees[i].x, bees[i].y, bees[i].dir,
                              beeHalfW, beeHalfH, static_cast<float>(cell));

        if (bees[i].y > maxBeeY) // bee reached the bottom
        {
            bees[i].active = false;
            bees[i].animTimer = 0.0f;
            bees[i].animFrame = 0;
            lives--;
            a.obstacleSnd.play();
            if (lives <= 0)
            {
                lives = 0;
                gameState = STATE_GAME_OVER;
                return;
            }
        }
    }
    // checking if all killed
    bool anyActiveBee = false;
    for (int i = 0; i < MAX_BEES; i++)
    {
        if (bees[i].active)
        {
            anyActiveBee = true;
            break;
        }
    }
    bool hiveCleared = (level != 3) || !hiveEnemy.active;
    if (remainingRegularBees <= 0 && remainingFastBees <= 0 && !anyActiveBee && hiveCleared && gameState == STATE_PLAYING)
    {
        keyCooldown = 0.25f;
        if (level < 3)
            gameState = STATE_LEVEL_COMPLETE;
        else
            gameState = STATE_VICTORY;
    }
    checkBulletBeeCollision(a);
}
// helper for drawing bees
static void drawAnimatedBee(RenderWindow &window, Texture &tex, Sprite &spr, const Bee &b, bool facesLeftDefault)
{
    Vector2u texSize = tex.getSize();
    if (texSize.x == 0 || texSize.y == 0)
        return;

    bool isSheet = (texSize.x >= texSize.y * 1.6f);
    int frameW = isSheet ? static_cast<int>(texSize.x / 2) : static_cast<int>(texSize.x);
    int frameH = static_cast<int>(texSize.y);

#ifdef SFML3
    IntRect rect(Vector2i(b.animFrame * frameW, 0), Vector2i(frameW, frameH));
#else
    IntRect rect(b.animFrame * frameW, 0, frameW, frameH);
#endif
    spr.setTextureRect(rect);
    spr.setOrigin(V(static_cast<float>(frameW) * 0.5f, static_cast<float>(frameH) * 0.5f));

    Vector2f scale = spr.getScale();
    float absScaleX = (scale.x < 0.0f) ? -scale.x : scale.x;

    bool shouldFlip = facesLeftDefault ? (b.dir > 0) : (b.dir < 0);
    float signX = shouldFlip ? -1.0f : 1.0f;
    spr.setScale(V(absScaleX * signX, scale.y));

    spr.setPosition(V(b.x, b.y));
    window.draw(spr);
}
// drawing bees
void drawBees(RenderWindow &window, Assets &a)
{
    for (int i = 0; i < MAX_BEES; i++)
    {
        if (!bees[i].active)
            continue;

        if (bees[i].type == BEE_TYPE_FAST)
            drawAnimatedBee(window, a.fastTex, a.fastSpr, bees[i], false); // red bee faces right by default
        else
            drawAnimatedBee(window, a.beeTex, a.beeSpr, bees[i], true); // yellow bee faces left by default
    }
}
#pragma endregion
// hearts
#pragma region Life Drops Defn

struct LifeDrop
{
    bool active;
    float x;
    float y;
    float swayPhase;
};

LifeDrop lifeDrops[MAX_LIFE_DROPS];
float lifeDropSpawnTimer = 12.0f;

void resetLifeDrops()
{
    for (int i = 0; i < MAX_LIFE_DROPS; i++)
    {
        lifeDrops[i].active = false;
        lifeDrops[i].x = 0.0f;
        lifeDrops[i].y = 0.0f;
        lifeDrops[i].swayPhase = 0.0f;
    }

    lifeDropQuota = MIN_LIFE_DROP_QUOTA + (rand() % (MAX_LIFE_DROP_QUOTA - MIN_LIFE_DROP_QUOTA + 1)); // 1..3
    lifeDropsSpawned = 0;
    lifeDropSpawnTimer = 10.0f;
}

static void spawnLifeDrop(Assets &a)
{
    float heartW = static_cast<float>(a.heartTex.getSize().x) * a.heartSpr.getScale().x;
    float heartH = static_cast<float>(a.heartTex.getSize().y) * a.heartSpr.getScale().y;
    if (heartW <= 0.0f)
        heartW = static_cast<float>(cell) * 0.85f;
    if (heartH <= 0.0f)
        heartH = static_cast<float>(cell) * 0.85f;

    for (int i = 0; i < MAX_LIFE_DROPS; i++)
    {
        if (!lifeDrops[i].active)
        {
            float margin = static_cast<float>(cell);
            float usableW = resolutionX - margin * 2.0f - heartW;
            if (usableW < 1.0f)
                usableW = 1.0f;

            lifeDrops[i].active = true;
            lifeDrops[i].x = margin + static_cast<float>(rand() % static_cast<int>(usableW));
            lifeDrops[i].y = -heartH;
            lifeDrops[i].swayPhase = static_cast<float>(rand() % 628) * 0.01f;
            return;
        }
    }
}

void updateLifeDrops(Assets &a, float dt)
{

    lifeDropSpawnTimer -= dt;
    if (lifeDropSpawnTimer <= 0.0f)
    {
        float roll = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        if (lifeDropsSpawned < lifeDropQuota && roll < LIFE_DROP_CHANCE)
        {
            spawnLifeDrop(a);
            lifeDropsSpawned++;
        }

        float span = LIFE_DROP_MAX_INTERVAL - LIFE_DROP_MIN_INTERVAL;
        lifeDropSpawnTimer = LIFE_DROP_MIN_INTERVAL +
                             static_cast<float>(rand() % (static_cast<int>(span * 10.0f) + 1)) * 0.1f;
    }

    float heartW = static_cast<float>(a.heartTex.getSize().x) * a.heartSpr.getScale().x;
    float heartH = static_cast<float>(a.heartTex.getSize().y) * a.heartSpr.getScale().y;
    if (heartW <= 0.0f)
        heartW = static_cast<float>(cell) * 0.85f;
    if (heartH <= 0.0f)
        heartH = static_cast<float>(cell) * 0.85f;

    float playerW = getPlayerWidth(a);
    float playerH = getPlayerHeight(a);
    float groundLimitY = static_cast<float>(GROUND_ROW * cell) + static_cast<float>(cell) * 0.5f;

    for (int i = 0; i < MAX_LIFE_DROPS; i++)
    {
        if (!lifeDrops[i].active)
            continue;

        lifeDrops[i].swayPhase += dt * 7.0f;
        lifeDrops[i].y += LIFE_DROP_SPEED * dt;
        lifeDrops[i].x += sin(lifeDrops[i].swayPhase) * 35.0f * dt;

        // Clamp inside logical playfield
        if (lifeDrops[i].x < cell * 0.5f)
            lifeDrops[i].x = cell * 0.5f;
        if (lifeDrops[i].x > resolutionX - heartW - cell * 0.5f)
            lifeDrops[i].x = resolutionX - heartW - cell * 0.5f;

        // Player catch check
        bool overlapX = (lifeDrops[i].x < playerX + playerW) && (lifeDrops[i].x + heartW > playerX);
        bool overlapY = (lifeDrops[i].y < playerY + playerH) && (lifeDrops[i].y + heartH > playerY);

        if (overlapX && overlapY)
        {
            lifeDrops[i].active = false;
            if (lives < MAX_LIVES)
                lives++;
            score += 150;
            a.hitSnd.play();
            continue;
        }

        // Missed / hit ground
        if (lifeDrops[i].y > groundLimitY)
        {
            lifeDrops[i].active = false;
        }
    }
}

void drawLifeDrops(RenderWindow &window, Assets &a)
{
    Vector2f origScale = a.heartSpr.getScale();
    a.heartSpr.setScale(V(origScale.x * 1.15f, origScale.y * 1.15f));

    for (int i = 0; i < MAX_LIFE_DROPS; i++)
    {
        if (!lifeDrops[i].active)
            continue;

        a.heartSpr.setPosition(V(lifeDrops[i].x, lifeDrops[i].y));
        window.draw(a.heartSpr);
    }

    a.heartSpr.setScale(origScale);
}

void drawHearts(RenderWindow &window, Assets &a)
{
    float heartW = static_cast<float>(a.heartTex.getSize().x) * a.heartSpr.getScale().x;
    float heartH = static_cast<float>(a.heartTex.getSize().y) * a.heartSpr.getScale().y;

    float marginX = static_cast<float>(cell) * 0.5f;
    float gap = static_cast<float>(cell) * 0.25f;
    float bottomMargin = static_cast<float>(cell) * 0.35f;
    float posY = static_cast<float>(resolutionY) - heartH - bottomMargin - 6.0f;

    for (int i = 0; i < lives; i++)
    {
        float posX = marginX + static_cast<float>(i) * (heartW + gap);
        a.heartSpr.setPosition(V(posX, posY));
        window.draw(a.heartSpr);
    }
}
#pragma endregion
// HONEYCOMB / HIVE
#pragma region Comb System Defn
const int MAX_COMBS = 128;

struct Comb
{
    bool active;
    bool isRed;
    int hp;
    float x;
    float y;
};

Comb combs[MAX_COMBS];

float getCombWidth(Assets &a, bool isRed)
{
    Texture &tex = isRed ? a.redCombTex : a.combTex;
    Sprite &spr = isRed ? a.redCombSpr : a.combSpr;
    return static_cast<float>(tex.getSize().x) * spr.getScale().x;
}

float getCombHeight(Assets &a, bool isRed)
{
    Texture &tex = isRed ? a.redCombTex : a.combTex;
    Sprite &spr = isRed ? a.redCombSpr : a.combSpr;
    return static_cast<float>(tex.getSize().y) * spr.getScale().y;
}

void spawnCombAt(float x, float y, bool isRed)
{
    for (int i = 0; i < MAX_COMBS; i++)
    {
        if (!combs[i].active)
        {
            combs[i].active = true;
            combs[i].isRed = isRed;
            combs[i].hp = isRed ? 3 : 2;
            combs[i].x = x;
            combs[i].y = y;
            return;
        }
    }
}

void resetCombs(int currentLevel)
{
    (void)currentLevel;

    for (int i = 0; i < MAX_COMBS; i++)
    {
        combs[i].active = false;
        combs[i].isRed = false;
        combs[i].hp = 0;
        combs[i].x = 0.0f;
        combs[i].y = 0.0f;
    }
}

void checkBulletCombCollision(Assets &a)
{
    float bulletW = static_cast<float>(a.bulletTex.getSize().x) * a.bulletSpr.getScale().x;
    float bulletH = static_cast<float>(a.bulletTex.getSize().y) * a.bulletSpr.getScale().y;
    if (bulletW <= 0.0f)
        bulletW = static_cast<float>(cell) * 0.2f;
    if (bulletH <= 0.0f)
        bulletH = static_cast<float>(cell) * 0.4f;

    for (int b = 0; b < MAX_ACTIVE_BULLETS; b++)
    {
        if (!bullets[b].active)
            continue;

        float bLeft = bullets[b].x;
        float bRight = bullets[b].x + bulletW;
        float bTop = bullets[b].y;
        float bBottom = bullets[b].y + bulletH;

        for (int i = 0; i < MAX_COMBS; i++)
        {
            if (!combs[i].active)
                continue;

            float cw = getCombWidth(a, combs[i].isRed);
            float ch = getCombHeight(a, combs[i].isRed);
            if (cw <= 0.0f || ch <= 0.0f)
                continue;

            bool overlapX = (bRight > combs[i].x) && (bLeft < combs[i].x + cw);
            bool overlapY = (bBottom > combs[i].y) && (bTop < combs[i].y + ch);

            if (overlapX && overlapY)
            {
                bullets[b].active = false;
                a.obstacleSnd.play();
                break;
            }
        }
    }
}

void drawCombs(RenderWindow &window, Assets &a)
{
    for (int i = 0; i < MAX_COMBS; i++)
    {
        if (!combs[i].active)
            continue;

        if (combs[i].isRed)
        {
            a.redCombSpr.setPosition(V(combs[i].x, combs[i].y));
            window.draw(a.redCombSpr);
        }
        else
        {
            a.combSpr.setPosition(V(combs[i].x, combs[i].y));
            window.draw(a.combSpr);
        }
    }
}

bool checkBeeCombCollision(Assets &a, float &x, float &y, int &dir, float beeHalfW, float beeHalfH, float cellH)
{
    for (int i = 0; i < MAX_COMBS; i++)
    {
        if (!combs[i].active)
            continue;

        float cw = getCombWidth(a, combs[i].isRed);
        float ch = getCombHeight(a, combs[i].isRed);

        bool overlapX = (x + beeHalfW > combs[i].x) && (x - beeHalfW < combs[i].x + cw);
        bool overlapY = (y + beeHalfH > combs[i].y) && (y - beeHalfH < combs[i].y + ch);

        if (overlapX && overlapY)
        {
            // Push outside the comb horizontally before reversing so it can't re-trigger next frame
            if (dir > 0)
                x = combs[i].x - beeHalfW - (cellH * 0.1f);
            else
                x = combs[i].x + cw + beeHalfW + (cellH * 0.1f);

            dir = -dir;
            y += cellH;
            return true;
        }
    }
    return false;
}
#pragma endregion
// BIRD SYSTEM
#pragma region Bird System Defn
struct Bird
{
    bool active;
    bool exiting;
    float x;
    float y;
    float vx;
    float speed;
    float spawnTimer;
    float animTimer;
    int animFrame;
    float hitCooldown;
    int targetCombIdx;
};

Bird bird;

static float getBirdDrawWidth(Assets &a)
{
    Vector2u texSize = a.birdTex.getSize();
    float frameW = (texSize.x >= texSize.y * 1.6f)
                       ? static_cast<float>(texSize.x) * 0.5f
                       : static_cast<float>(texSize.x);
    return frameW * a.birdSpr.getScale().x;
}

static float getBirdDrawHeight(Assets &a)
{
    return static_cast<float>(a.birdTex.getSize().y) * a.birdSpr.getScale().y;
}

void resetBird()
{
    bird.active = false;
    bird.exiting = false;
    bird.vx = 0.0f;
    bird.x = 0.0f;
    bird.y = 0.0f;
    bird.speed = static_cast<float>(cell) * 4.5f;
    bird.spawnTimer = 5.0f;
    bird.animTimer = 0.0f;
    bird.animFrame = 0;
    bird.hitCooldown = 0.0f;
    bird.targetCombIdx = -1;
}

static int findNearestComb()
{
    int bestIdx = -1;
    float bestDistSq = 1e30f;

    for (int i = 0; i < MAX_COMBS; i++)
    {
        if (!combs[i].active)
            continue;

        float dx = combs[i].x - bird.x;
        float dy = combs[i].y - bird.y;
        float dSq = dx * dx + dy * dy;
        if (dSq < bestDistSq)
        {
            bestDistSq = dSq;
            bestIdx = i;
        }
    }
    return bestIdx;
}

static void spawnBird(Assets &a)
{
    int target = findNearestComb();
    if (target == -1)
        return;

    float birdH = getBirdDrawHeight(a);
    float spawnY = static_cast<float>(FIRST_TIER_ROW * cell) + birdH * 0.5f;
    bool fromLeft = (rand() % 2 == 0);

    bird.active = true;
    bird.targetCombIdx = target;
    bird.x = fromLeft ? -getBirdDrawWidth(a) * 0.5f
                      : static_cast<float>(resolutionX) + getBirdDrawWidth(a) * 0.5f;
    bird.y = spawnY;
    bird.animTimer = 0.0f;
    bird.animFrame = 0;
    bird.hitCooldown = 0.0f;
}

static void checkBulletBirdCollision(Assets &a)
{
    if (!bird.active || bird.hitCooldown > 0.0f)
        return;

    float bulletW = static_cast<float>(a.bulletTex.getSize().x) * a.bulletSpr.getScale().x;
    float bulletH = static_cast<float>(a.bulletTex.getSize().y) * a.bulletSpr.getScale().y;
    if (bulletW <= 0.0f)
        bulletW = static_cast<float>(cell) * 0.25f;
    if (bulletH <= 0.0f)
        bulletH = static_cast<float>(cell) * 0.5f;

    float halfW = getBirdDrawWidth(a) * 0.4f;
    float halfH = getBirdDrawHeight(a) * 0.4f;

    for (int b = 0; b < MAX_ACTIVE_BULLETS; b++)
    {
        if (!bullets[b].active)
            continue;

        bool overlapX = (bullets[b].x < bird.x + halfW) && (bullets[b].x + bulletW > bird.x - halfW);
        bool overlapY = (bullets[b].y < bird.y + halfH) && (bullets[b].y + bulletH > bird.y - halfH);

        if (overlapX && overlapY)
        {
            bullets[b].active = false;
            lives--;
            bird.hitCooldown = 0.6f;
            bird.active = false;
            bird.spawnTimer = 6.0f;

            a.obstacleSnd.play();

            if (lives <= 0)
            {
                lives = 0;
                gameState = STATE_GAME_OVER;
            }
            break;
        }
    }
}

void updateBird(Assets &a, float dt)
{
    if (bird.hitCooldown > 0.0f)
    {
        bird.hitCooldown -= dt;
        if (bird.hitCooldown < 0.0f)
            bird.hitCooldown = 0.0f;
    }

    if (!bird.active)
    {
        bird.spawnTimer -= dt;
        if (bird.spawnTimer <= 0.0f)
        {
            spawnBird(a);
            bird.spawnTimer = 5.0f;
        }
        return;
    }

    // Wing flap animation
    bird.animTimer += dt;
    if (bird.animTimer >= 0.14f)
    {
        bird.animTimer = 0.0f;
        bird.animFrame = (bird.animFrame == 0) ? 1 : 0;
    }

    // Re-target if current comb disappeared
    if (!bird.exiting &&
        (bird.targetCombIdx < 0 || bird.targetCombIdx >= MAX_COMBS || !combs[bird.targetCombIdx].active))
    {
        bird.targetCombIdx = findNearestComb();
        if (bird.targetCombIdx == -1)
        {
            bird.exiting = true;
            float centerX = resolutionX * 0.5f;
            bird.vx = (bird.x >= centerX) ? bird.speed : -bird.speed;
        }
    }

    // Fly off-screen smoothly once no hives remain
    if (bird.exiting)
    {
        bird.x += bird.vx * dt;
        float offMargin = getBirdDrawWidth(a) * 0.75f;

        if (bird.x < -offMargin || bird.x > resolutionX + offMargin)
        {
            bird.active = false;
            bird.exiting = false;
            bird.vx = 0.0f;
            bird.spawnTimer = 4.0f;
        }

        checkBulletBirdCollision(a);
        return;
    }

    float cw = getCombWidth(a, combs[bird.targetCombIdx].isRed);
    float ch = getCombHeight(a, combs[bird.targetCombIdx].isRed);
    float goalX = combs[bird.targetCombIdx].x + cw * 0.5f;
    float goalY = combs[bird.targetCombIdx].y + ch * 0.5f;

    float dx = goalX - bird.x;
    float dy = goalY - bird.y;
    float distSq = dx * dx + dy * dy;

    if (distSq > 1.0f)
    {
        float invLen = 1.0f / sqrt(distSq);
        bird.vx = dx * invLen * bird.speed;
        bird.x += bird.vx * dt;
        bird.y += dy * invLen * bird.speed * dt;
    }

    // Collect/consume the target hive on arrival
    float eatRadius = static_cast<float>(cell) * 0.75f;
    if (distSq <= eatRadius * eatRadius)
    {
        combs[bird.targetCombIdx].active = false;
        bird.targetCombIdx = findNearestComb();
        if (bird.targetCombIdx == -1)
        {
            bird.exiting = true;
            float centerX = resolutionX * 0.5f;
            bird.vx = (bird.x >= centerX) ? bird.speed : -bird.speed;
        }
    }

    checkBulletBirdCollision(a);
}

void drawBird(RenderWindow &window, Assets &a)
{
    if (!bird.active)
        return;

    Vector2u texSize = a.birdTex.getSize();
    if (texSize.x == 0 || texSize.y == 0)
        return;

    bool isSheet = (texSize.x >= texSize.y * 1.6f);
    int frameW = isSheet ? static_cast<int>(texSize.x / 2) : static_cast<int>(texSize.x);
    int frameH = static_cast<int>(texSize.y);

#ifdef SFML3
    IntRect rect(Vector2i(bird.animFrame * frameW, 0), Vector2i(frameW, frameH));
#else
    IntRect rect(bird.animFrame * frameW, 0, frameW, frameH);
#endif
    a.birdSpr.setTextureRect(rect);

    Vector2f scale = a.birdSpr.getScale();
    float absScaleX = (scale.x < 0.0f) ? -scale.x : scale.x;
    float signX = (bird.vx < 0.0f) ? -1.0f : 1.0f;
    a.birdSpr.setScale(V(absScaleX * signX, scale.y));

    a.birdSpr.setOrigin(V(static_cast<float>(frameW) * 0.5f, static_cast<float>(frameH) * 0.5f));
    a.birdSpr.setPosition(V(bird.x, bird.y));
    window.draw(a.birdSpr);
}
#pragma endregion
// lava level 2
#pragma region Lava Hazard Defn
void resetLavaHazard()
{
    lavaSafeTimer = 0.0f;
}
static float getLvl3LavaX()
{
    float segW = resolutionX / 7.0f;
    return segW * 6.0f; // far-right 1/7 segment (use 0.0f for far-left)
}
void updateLavaHazard(Assets &a, float dt)
{
    if (lavaSafeTimer > 0.0f)
    {
        lavaSafeTimer -= dt;
        if (lavaSafeTimer < 0.0f)
            lavaSafeTimer = 0.0f;
    }

    if ((level != 2 && level != 3) || gameState != STATE_PLAYING || lavaSafeTimer > 0.0f)
        return;

    float playerW = getPlayerWidth(a);
    float playerH = getPlayerHeight(a);
    float playerCenterX = playerX + playerW * 0.5f;
    float playerBottom = playerY + playerH;

    float segW = resolutionX / 7.0f;
    bool inLava = (playerCenterX < segW) || (playerCenterX > resolutionX - segW);
    float lavaTopY = static_cast<float>(GROUND_ROW) * static_cast<float>(cell) - static_cast<float>(cell) * 0.33f;

    if (inLava && playerBottom >= lavaTopY)
    {
        lives--;
        lavaSafeTimer = LAVA_SAFE_DURATION;
        a.obstacleSnd.play();

        if (lives <= 0)
        {
            lives = 0;
            keyCooldown = 0.25f;
            gameState = STATE_GAME_OVER;
        }
    }
}

void drawLavaHazard(RenderWindow &window, Assets &a)
{
    if (level != 2 && level != 3)
        return;

    Vector2u texSize = a.lavaTex.getSize();
    if (texSize.x == 0 || texSize.y == 0)
        return;

    float segW = resolutionX / 7.0f;
    float targetH = static_cast<float>(cell) * 2.0f;
    float scaleX = segW / static_cast<float>(texSize.x);
    float scaleY = targetH / static_cast<float>(texSize.y);
    float yPos = static_cast<float>(GROUND_ROW) * static_cast<float>(cell) - static_cast<float>(cell) * 0.36f;

    Color tint = (lavaSafeTimer > 0.0f && static_cast<int>(lavaSafeTimer * 6.0f) % 2 == 0)
                     ? Color(255, 255, 255, 135)
                     : Color::White;

    a.lavaSpr.setScale(V(scaleX, scaleY));
    a.lavaSpr.setColor(tint);

    // Segment 0 (left) and Segment 6 (right) out of 7
    a.lavaSpr.setPosition(V(0.0f, yPos));
    window.draw(a.lavaSpr);

    a.lavaSpr.setPosition(V(segW * 6.0f, yPos));
    window.draw(a.lavaSpr);

    a.lavaSpr.setColor(Color::White);
}

#pragma endregion

// score board & ammotext
#pragma region scoreboard & ammo text
void drawHUD(RenderWindow &window, Assets &a)
{
    unsigned int fontSize = static_cast<unsigned int>(static_cast<float>(cell) * 0.55f);
    if (fontSize < 16)
        fontSize = 16;

    float topY = static_cast<float>(cell) * 0.35f;
    float marginX = static_cast<float>(cell) * 0.5f;

    // 1. AMMO (Top-Left)
    string ammoStr = isReloading
                         ? ("RELOADING... " + to_string(bulletsLeft) + "/" + to_string(BULLETS_PER_MAG))
                         : ("AMMO: " + to_string(bulletsLeft) + "/" + to_string(BULLETS_PER_MAG));
#ifdef SFML3
    Text ammoText(a.font, ammoStr, fontSize);
#else
    Text ammoText(ammoStr, a.font, fontSize);
#endif
    ammoText.setFillColor(isReloading ? Color::Yellow : Color::White);
    ammoText.setOutlineColor(Color::Black);
    ammoText.setOutlineThickness(2.0f);
    ammoText.setPosition(V(marginX, topY));
    window.draw(ammoText);

    // 2. LEVEL (Top-Center)
    string lvlStr = "LEVEL: " + to_string(level);
#ifdef SFML3
    Text lvlText(a.font, lvlStr, fontSize);
#else
    Text lvlText(lvlStr, a.font, fontSize);
#endif
    lvlText.setFillColor(Color::Cyan);
    lvlText.setOutlineColor(Color::Black);
    lvlText.setOutlineThickness(2.0f);
    centerTextX(lvlText, resolutionX, topY);
    window.draw(lvlText);

    // 3. SCORE (Top-Right)
    string scoreStr = "SCORE: " + to_string(score);
#ifdef SFML3
    Text scoreText(a.font, scoreStr, fontSize);
#else
    Text scoreText(scoreStr, a.font, fontSize);
#endif
    scoreText.setFillColor(Color::Yellow);
    scoreText.setOutlineColor(Color::Black);
    scoreText.setOutlineThickness(2.0f);

    FloatRect sBounds = scoreText.getLocalBounds();
#ifdef SFML3
    float scoreX = resolutionX - sBounds.size.x - sBounds.position.x - marginX;
#else
    float scoreX = resolutionX - sBounds.width - sBounds.left - marginX;
#endif
    scoreText.setPosition(V(scoreX, topY));
    window.draw(scoreText);
}
#pragma endregion
// screens for game ends
#pragma region midlevel Screens
static void startLevel(Assets &a, int chosenLevel)
{
    resetSession();
    level = chosenLevel;
    resetPlayer(a);
    resetBees(chosenLevel);
    resetCombs(chosenLevel);
    resetHiveEnemy();
    resetBushSystem();
    gameState = STATE_PLAYING;
}
void updateEndStates(Assets &a, float dt, bool &running, RenderWindow &window)
{
    if (keyCooldown > 0.0f)
    {
        keyCooldown -= dt;
        if (keyCooldown < 0.0f)
            keyCooldown = 0.0f;
        return;
    }

    bool altHeld = Keyboard::isKeyPressed(Keyboard::Key::LAlt) || Keyboard::isKeyPressed(Keyboard::Key::RAlt);
    bool retryKey = (!altHeld && Keyboard::isKeyPressed(KEY_ENTER)) || Keyboard::isKeyPressed(Keyboard::Key::R);
    bool menuKey = Keyboard::isKeyPressed(Keyboard::Key::M) || Keyboard::isKeyPressed(Keyboard::Key::Backspace);

    if (gameState == STATE_LEVEL_COMPLETE)
    {
        if (retryKey)
        {
            keyCooldown = 0.25f;
            if (level < 3)
                startLevel(a, level + 1);
            else
                gameState = STATE_VICTORY;
        }
        else if (menuKey)
        {
            keyCooldown = 0.25f;
            gameState = STATE_MENU;
            menuInder = 0;
        }
        return;
    }

    // STATE_GAME_OVER or STATE_VICTORY
    if (retryKey)
    {
        keyCooldown = 0.25f;
        startLevel(a, (gameState == STATE_VICTORY) ? 1 : level);
    }
    else if (menuKey)
    {
        keyCooldown = 0.25f;
        gameState = STATE_MENU;
        menuInder = 0;
    }
    else if (Keyboard::isKeyPressed(Keyboard::Key::Q))
    {
        running = false;
        window.close();
    }
}
void drawEndStates(RenderWindow &window, Assets &a)
{
    // Dim the frozen gameplay slightly without hiding the level
    RectangleShape dim(V(resolutionX, resolutionY));
    dim.setFillColor(Color(10, 14, 26, 110));
    window.draw(dim);

    // Centered card behind the end-state text
    float boxW = resolutionX * 0.68f;
    float boxH = resolutionY * 0.42f;
    RectangleShape panel(V(boxW, boxH));
    panel.setPosition(V((resolutionX - boxW) * 0.5f, resolutionY * 0.22f));
    panel.setFillColor(Color(12, 18, 32, 205));
    panel.setOutlineColor(Color(235, 70, 70));
    panel.setOutlineThickness(3.0f);

    string headingStr = "GAME OVER";
    Color headingColor = Color(235, 70, 70);
    string actionStr = "Press ENTER or R to Retry   |   M for Menu   |   Q to Quit";

    if (gameState == STATE_LEVEL_COMPLETE)
    {
        headingStr = "LEVEL " + to_string(level) + " COMPLETE";
        headingColor = Color(90, 230, 140);
        panel.setOutlineColor(Color(90, 230, 140));
        actionStr = (level < 3)
                        ? "Press ENTER or R for Next Level   |   M for Menu"
                        : "Press ENTER for Victory   |   M for Menu";
    }
    else if (gameState == STATE_VICTORY)
    {
        headingStr = "VICTORY!";
        headingColor = Color::Yellow;
        panel.setOutlineColor(Color::Yellow);
        actionStr = "Press ENTER or R to Play Again   |   M for Menu   |   Q to Quit";
    }

    window.draw(panel);

    unsigned int titleSize = static_cast<unsigned int>(cell * 1.25f);
    unsigned int bodySize = static_cast<unsigned int>(cell * 0.65f);
    unsigned int hintSize = static_cast<unsigned int>(cell * 0.45f);

#ifdef SFML3
    Text heading(a.font, headingStr, titleSize);
    Text stats(a.font, "FINAL SCORE: " + to_string(score) + "    LEVEL: " + to_string(level), bodySize);
    Text hint(a.font, actionStr, hintSize);
#else
    Text heading(headingStr, a.font, titleSize);
    Text stats("FINAL SCORE: " + to_string(score) + "    LEVEL: " + to_string(level), a.font, bodySize);
    Text hint(actionStr, a.font, hintSize);
#endif

    heading.setFillColor(headingColor);
    heading.setOutlineColor(Color::Black);
    heading.setOutlineThickness(3.0f);
    centerTextX(heading, resolutionX, resolutionY * 0.26f);

    stats.setFillColor(Color::White);
    stats.setOutlineColor(Color::Black);
    stats.setOutlineThickness(2.0f);
    centerTextX(stats, resolutionX, resolutionY * 0.41f);

    hint.setFillColor(Color(210, 222, 240));
    hint.setOutlineColor(Color::Black);
    hint.setOutlineThickness(1.5f);
    centerTextX(hint, resolutionX, resolutionY * 0.54f);

    window.draw(heading);
    window.draw(stats);
    window.draw(hint);
}
#pragma endregion
// seed & bush
#pragma region Bush Obstacle Defn
struct SeedDrop
{
    bool active;
    float x;
    float y;
    float swayPhase;
};

struct BushObstacle
{
    bool active;
    float x;
    float y;
    int hp;
};

SeedDrop seeds[MAX_SEED_DROPS];
BushObstacle bushes[MAX_BUSHES];
float seedSpawnTimer = 6.0f;

static float getSeedWidth(Assets &a)
{
    float w = static_cast<float>(a.seedTex.getSize().x / 5) * a.seedSpr.getScale().x;
    return (w > 0.0f) ? w : static_cast<float>(cell) * 0.6f;
}

static float getSeedHeight(Assets &a)
{
    float h = static_cast<float>(a.seedTex.getSize().y) * a.seedSpr.getScale().y;
    return (h > 0.0f) ? h : static_cast<float>(cell) * 0.85f;
}

static float getBushWidth(Assets &a)
{
    float w = static_cast<float>(a.bushTex.getSize().x) * a.bushSpr.getScale().x;
    return (w > 0.0f) ? w : static_cast<float>(cell) * 1.0f;
}

static float getBushHeight(Assets &a)
{
    float h = static_cast<float>(a.bushTex.getSize().y) * a.bushSpr.getScale().y;
    return (h > 0.0f) ? h : static_cast<float>(cell) * 1.1f;
}

void resetBushSystem()
{
    for (int i = 0; i < MAX_SEED_DROPS; i++)
    {
        seeds[i].active = false;
        seeds[i].x = 0.0f;
        seeds[i].y = 0.0f;
        seeds[i].swayPhase = 0.0f;
    }
    for (int i = 0; i < MAX_BUSHES; i++)
    {
        bushes[i].active = false;
        bushes[i].x = 0.0f;
        bushes[i].y = 0.0f;
        bushes[i].hp = 0;
    }
    seedSpawnTimer = 5.5f;
}

static void spawnSeedDrop(Assets &a)
{
    float seedW = getSeedWidth(a);
    float seedH = getSeedHeight(a);

    for (int i = 0; i < MAX_SEED_DROPS; i++)
    {
        if (!seeds[i].active)
        {
            float margin = static_cast<float>(cell) * 1.2f;
            float usableW = resolutionX - margin * 2.0f - seedW;
            if (usableW < 1.0f)
                usableW = 1.0f;

            seeds[i].active = true;
            seeds[i].x = margin + static_cast<float>(rand() % static_cast<int>(usableW));
            seeds[i].y = -seedH;
            seeds[i].swayPhase = static_cast<float>(rand() % 628) * 0.01f;
            return;
        }
    }
}

static void plantBushAt(Assets &a, float x)
{
    float bushW = getBushWidth(a);
    float bushH = getBushHeight(a);
    float groundY = getPlayerGroundY() + getPlayerHeight(a);

    // Keep bushes off the outer lava edges in Levels 2 & 3
    float segW = resolutionX / 7.0f;
    float minX = (level == 2 || level == 3) ? (segW + 8.0f) : (cell * 0.5f);
    float maxX = (level == 2 || level == 3) ? (resolutionX - segW - bushW - 8.0f) : (resolutionX - bushW - cell * 0.5f);
    if (x < minX)
        x = minX;
    if (x > maxX)
        x = maxX;

    int slot = -1;
    for (int i = 0; i < MAX_BUSHES; i++)
    {
        if (!bushes[i].active)
        {
            slot = i;
            break;
        }
    }
    if (slot == -1)
        slot = 0; // recycle oldest bush so the arena doesn't lock up

    bushes[slot].active = true;
    bushes[slot].x = x;
    bushes[slot].y = groundY - bushH;
    bushes[slot].hp = 2;
}

void checkBulletBushSeedCollision(Assets &a)
{
    float bulletW = static_cast<float>(a.bulletTex.getSize().x) * a.bulletSpr.getScale().x;
    float bulletH = static_cast<float>(a.bulletTex.getSize().y) * a.bulletSpr.getScale().y;
    if (bulletW <= 0.0f)
        bulletW = static_cast<float>(cell) * 0.2f;
    if (bulletH <= 0.0f)
        bulletH = static_cast<float>(cell) * 0.4f;

    float seedW = getSeedWidth(a);
    float seedH = getSeedHeight(a);

    for (int b = 0; b < MAX_ACTIVE_BULLETS; b++)
    {
        if (!bullets[b].active)
            continue;

        for (int s = 0; s < MAX_SEED_DROPS; s++)
        {
            if (!seeds[s].active)
                continue;

            bool overlapX = (bullets[b].x < seeds[s].x + seedW) && (bullets[b].x + bulletW > seeds[s].x);
            bool overlapY = (bullets[b].y < seeds[s].y + seedH) && (bullets[b].y + bulletH > seeds[s].y);

            if (overlapX && overlapY)
            {
                bullets[b].active = false;
                seeds[s].active = false;
                score += 75;
                a.hitSnd.play();
                break;
            }
        }
    }
}

void updateBushSystem(Assets &a, float dt)
{
    if (gameState != STATE_PLAYING)
        return;

    seedSpawnTimer -= dt;
    if (seedSpawnTimer <= 0.0f)
    {
        spawnSeedDrop(a);
        float span = SEED_SPAWN_MAX - SEED_SPAWN_MIN;
        seedSpawnTimer = SEED_SPAWN_MIN + static_cast<float>(rand() % (static_cast<int>(span * 10.0f) + 1)) * 0.1f;
    }

    float seedW = getSeedWidth(a);
    float seedH = getSeedHeight(a);
    float groundY = getPlayerGroundY() + getPlayerHeight(a);

    for (int s = 0; s < MAX_SEED_DROPS; s++)
    {
        if (!seeds[s].active)
            continue;

        seeds[s].swayPhase += dt * 4.5f;
        seeds[s].y += SEED_FALL_SPEED * dt;
        seeds[s].x += sin(seeds[s].swayPhase) * 28.0f * dt;

        if (seeds[s].y + seedH >= groundY)
        {
            seeds[s].active = false;
            plantBushAt(a, seeds[s].x);
            a.obstacleSnd.play();
        }
    }

    checkBulletBushSeedCollision(a);

    // Block horizontal player movement against grounded bushes (jumping over clears them)
    float playerW = getPlayerWidth(a);
    float playerH = getPlayerHeight(a);
    float pLeft = playerX + playerW * 0.18f;
    float pRight = playerX + playerW * 0.82f;
    float pBottom = playerY + playerH;

    for (int i = 0; i < MAX_BUSHES; i++)
    {
        if (!bushes[i].active)
            continue;

        float bW = getBushWidth(a);
        float bH = getBushHeight(a);
        float bLeft = bushes[i].x;
        float bRight = bushes[i].x + bW;
        float bTop = bushes[i].y + bH * 0.25f; // slight forgiveness so jumping feels fair

        bool verticallyBlocked = (pBottom > bTop);
        bool overlapX = (pRight > bLeft) && (pLeft < bRight);

        if (verticallyBlocked && overlapX)
        {
            float centerPlayer = (pLeft + pRight) * 0.5f;
            float centerBush = (bLeft + bRight) * 0.5f;

            if (centerPlayer < centerBush)
                playerX = bLeft - playerW * 0.82f;
            else
                playerX = bRight - playerW * 0.18f;
        }
    }

    a.playerSpr.setPosition(V(playerX, playerY));
}

void drawBushSystem(RenderWindow &window, Assets &a)
{
    for (int i = 0; i < MAX_BUSHES; i++)
    {
        if (!bushes[i].active)
            continue;
        a.bushSpr.setPosition(V(bushes[i].x, bushes[i].y));
        window.draw(a.bushSpr);
    }

    int frameW = static_cast<int>(a.seedTex.getSize().x / 5);
    int frameH = static_cast<int>(a.seedTex.getSize().y);

    for (int s = 0; s < MAX_SEED_DROPS; s++)
    {
        if (!seeds[s].active)
            continue;
        // pick the tilt that matches the sway direction
        int frame = static_cast<int>((sin(seeds[s].swayPhase) + 1.0f) * 2.0f + 0.5f);
#ifdef SFML3
        a.seedSpr.setTextureRect(IntRect(Vector2i(frame * frameW, 0), Vector2i(frameW, frameH)));
#else
        a.seedSpr.setTextureRect(IntRect(frame * frameW, 0, frameW, frameH));
#endif
        a.seedSpr.setPosition(V(seeds[s].x, seeds[s].y));
        window.draw(a.seedSpr);
    }
}
#pragma endregion
//---------------------------------------------------
#pragma endregion
//===================================================