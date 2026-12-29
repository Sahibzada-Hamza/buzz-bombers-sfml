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
    Texture playerTex, bulletTex, beeTex, fastTex, birdTex, combTex, redCombTex, hiveTex, flowerTex, bgTex, groundTex, heartTex;
    // sprite class representing drawable 2D images
    Sprite playerSpr, bulletSpr, beeSpr, fastSpr, birdSpr, combSpr, redCombSpr, hiveSpr, flowerSpr, bgSpr, groundSpr, heartSpr;
    // sound buffer stored short audio samples in memory
    SoundBuffer fireBuf, hitBuf, obstacleBuf;
    // sound represnts playable sound effect tied to sound buffer
    Sound fireSnd, hitSnd, obstacleSnd;
    // music streams longer bg music
    Music music[3];
    // has stored loaded font data
    Font font;

    // CONTRUCTOR
    Assets() : playerSpr(playerTex), bulletSpr(bulletTex), beeSpr(beeTex), fastSpr(fastTex), birdSpr(birdTex),
               combSpr(combTex), redCombSpr(redCombTex), hiveSpr(hiveTex), flowerSpr(flowerTex),
               bgSpr(bgTex), groundSpr(groundTex), heartSpr(heartTex),
               fireSnd(fireBuf), hitSnd(hitBuf), obstacleSnd(obstacleBuf) {}
};
//---------------------------------------
#pragma endregion
//===================================================
#pragma region FUNCTION DECLARATION & CONSTANTS
//---------------------------------------

// GLOBAL constants
#pragma region Global Constants
// screen and grid
const int resolutionY = 840;
const float resolutionX = static_cast<float>(resolutionY) * 1.5f;
const int cell = 32;
const int COLS = resolutionX / cell;
const int ROWS = resolutionY / cell;
// Important ROWS
const int FIRST_TIER_ROW = 1;
const int LAST_BEE_ROW = 16;
const int FLOWER_ROW = 17;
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
const float regularSpeed[3] = {100.0f, 120.0f, 140.0f};
const float fastSpeed[3] = {260.0f, 300.0f, 340.0f};
int level = 1;
float stateTimer = 0;
int levelBonus = 0;
// BULLETS
const int BULLETS_PER_MAG = 56;
int score = 0;
int MAGSLeft = 3;
int bulletsLeft = BULLETS_PER_MAG;
int nextBonus = 20000;
// Hearts
const int MAX_LIVES = 3;
int lives = MAX_LIVES;

string banner = "";
float bannerTimer = 0;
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
//        HONEYCOMB / HIVE - DECLR
#pragma region Comb System Declr
void resetCombs(int currentLevel);
float getCombWidth(Assets &a, bool isRed);
float getCombHeight(Assets &a, bool isRed);
void spawnCombAt(float x, float y, bool isRed);
void checkBulletCombCollision(Assets &a);
bool checkBeeCombCollision(Assets &a, float &x, float &y, int &dir, float halfW, float halfH, float cellH);
void drawCombs(RenderWindow &window, Assets &a);
#pragma endregion
//           BIRD SYSTEM - DECLR
#pragma region Bird System Declr
void resetBird();
void updateBird(Assets &a, float dt);
void drawBird(RenderWindow &window, Assets &a);
#pragma endregion
//==========================================
void drawHearts(RenderWindow &window, Assets &a);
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
    playMusic(assets, 1);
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
        if (gameState == STATE_PLAYING)
        {
            updatePlayer(assets, dt);
            updateBullets(assets, dt);
            updateBees(assets, dt);
            updateBird(assets, dt);
            checkBulletCombCollision(assets);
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
    ok &= a.birdTex.loadFromFile("Textures/bird.png");
    ok &= a.combTex.loadFromFile("Textures/honeycomb.png");
    ok &= a.redCombTex.loadFromFile("Textures/honeycomb_red.png");
    ok &= a.hiveTex.loadFromFile("Textures/hive.png");
    ok &= a.flowerTex.loadFromFile("Textures/obstacles.png");
    ok &= a.bgTex.loadFromFile("Textures/Background_lvl1.png");
    ok &= a.groundTex.loadFromFile("Textures/ground_lvl1.png");
    ok &= a.heartTex.loadFromFile("Textures/heart.png");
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
    ok &= a.music[0].openFromFile("Music/risk.ogg");            // level 1 music
    ok &= a.music[1].openFromFile("Music/magical_journey.ogg"); // starting & level 2 music
    ok &= a.music[2].openFromFile("Music/Music3.ogg");          // level 3 music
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
bool loadGameFont(Assets &a) // [C++ Core] Tries local project font first, then system fallback fonts
{
    bool ok = loadFont(a.font, "Fonts/font.ttf") ||                                       // [C++ Core logical OR] First checks project's Fonts/font.ttf
              loadFont(a.font, "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf") || // [C++ Core] Linux DejaVu fallback path
              loadFont(a.font, "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf") ||             // [C++ Core] Alternate Linux font path
              loadFont(a.font, "C:/Windows/Fonts/arial.ttf");                             // [C++ Core] Windows Arial fallback path
    if (!ok)                                                                              // [C++ Core] If no font file could be opened...
        cout << "Error: could not load a font (put a .ttf at Fonts/font.ttf)" << endl;    // [C++ Std Lib: <iostream>] ...print a helpful error message
    return ok;                                                                            // [C++ Core] Returns true if any font succeeded
}
//-----------------------------
//   now setting up
//-----------------------------
// images
void setupSprites(Assets &a)
{
    //-----------------------------------------
    // Background_Level1
    a.bgSpr.setTexture(a.bgTex, true);
    if (a.bgTex.getSize().x > 0 && a.bgTex.getSize().y > 0)
    {
        float bgScaleX = static_cast<float>(resolutionX) / static_cast<float>(a.bgTex.getSize().x);
        float bgScaleY = static_cast<float>(resolutionY) / static_cast<float>(a.bgTex.getSize().y);
        a.bgSpr.setScale(V(bgScaleX, bgScaleY));
    }
    a.bgSpr.setPosition(V(0.0f, 0.0f));
    //-----------------------------------------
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
    //-----------------------------------------
    // regular bee
    a.beeSpr.setTexture(a.beeTex, true);
    if (a.beeTex.getSize().x > 0 && a.beeTex.getSize().y > 0)
    {
        float beeScale = (static_cast<float>(cell) * 0.9f) / static_cast<float>(a.beeTex.getSize().y);
        a.beeSpr.setScale(V(beeScale, beeScale));
        a.beeSpr.setOrigin(V(static_cast<float>(a.beeTex.getSize().x) * 0.5f,
                             static_cast<float>(a.beeTex.getSize().y) * 0.5f));
    }
    //-----------------------------------------
    // FAST BEE
    a.fastSpr.setTexture(a.fastTex, true);
    if (a.fastTex.getSize().x > 0 && a.fastTex.getSize().y > 0)
    {
        float fastScale = (static_cast<float>(cell) * 0.9f) / static_cast<float>(a.fastTex.getSize().y);
        a.fastSpr.setScale(V(fastScale, fastScale));
        a.fastSpr.setOrigin(V(static_cast<float>(a.fastTex.getSize().x) * 0.5f,
                              static_cast<float>(a.fastTex.getSize().y) * 0.5f));
    }
    //----------------------------------------
    // Bird (supports 2-frame side-by-side sheet or single frame)
    a.birdSpr.setTexture(a.birdTex, true);
    Vector2u birdSize = a.birdTex.getSize();
    if (birdSize.x > 0 && birdSize.y > 0)
    {
        bool isSheet = (birdSize.x >= birdSize.y * 1.6f);
        float frameW = isSheet ? static_cast<float>(birdSize.x) * 0.5f : static_cast<float>(birdSize.x);
        float frameH = static_cast<float>(birdSize.y);

        float birdScale = (static_cast<float>(cell) * 1.3f) / frameH;
        a.birdSpr.setScale(V(birdScale, birdScale));
        a.birdSpr.setOrigin(V(frameW * 0.5f, frameH * 0.5f));
    }
    //-----------------------------------------
    // Honey Comb
    a.combSpr.setTexture(a.combTex, true);
    if (a.combTex.getSize().y > 0)
    {
        float combScale = (static_cast<float>(cell) * 0.85f) / static_cast<float>(a.combTex.getSize().y);
        a.combSpr.setScale(V(combScale, combScale));
    }
    //-----------------------------------------
    // red Comb
    a.redCombSpr.setTexture(a.redCombTex, true);
    if (a.redCombTex.getSize().y > 0)
    {
        float redCombScale = (static_cast<float>(cell) * 0.85f) / static_cast<float>(a.redCombTex.getSize().y);
        a.redCombSpr.setScale(V(redCombScale, redCombScale));
    }
    //-----------------------------------------
    // hive
    a.hiveSpr.setTexture(a.hiveTex, true);
    if (a.hiveTex.getSize().y > 0)
    {
        float hiveScale = (static_cast<float>(cell) * 1.1f) / static_cast<float>(a.hiveTex.getSize().y);
        a.hiveSpr.setScale(V(hiveScale, hiveScale));
    }
    //-----------------------------------------
    // flower
    a.flowerSpr.setTexture(a.flowerTex, true);
    if (a.flowerTex.getSize().y > 0)
    {
        float flowerScale = (static_cast<float>(cell) * 0.9f) / static_cast<float>(a.flowerTex.getSize().y);
        a.flowerSpr.setScale(V(flowerScale, flowerScale));
    }
    //-----------------------------------------
    // Heart icon scaled relative to cell size
    const float HEART_TARGET_HEIGHT = static_cast<float>(cell) * 0.85f;
    a.heartSpr.setTexture(a.heartTex, true);
    if (a.heartTex.getSize().y > 0)
    {
        float heartScale = HEART_TARGET_HEIGHT / static_cast<float>(a.heartTex.getSize().y);
        a.heartSpr.setScale(V(heartScale, heartScale));
    }
}
// music
void playMusic(Assets &a, int idx)
{
    for (int i = 0; i < 3; i++)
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
    resetBullets();
    resetBird();
}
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

        // if key was pressed, key is escape if
        auto key = event->getIf<Event::KeyPressed>();
        if (key != nullptr && key->code == Keyboard::Key::Escape)
        {
            running = false;
            window.close();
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

        if (event.type == Event::KeyPressed && event.key.code == Keyboard::Key::Escape)
        {
            running = false;
            window.close();
        }
    }
#endif
}
// starting window, with their postions..
void renderFrame(RenderWindow &window, Assets &a, float dt)
{
    (void)dt;
    window.clear(Color(15, 20, 35)); // previous screen cleared. new blue color added
    if (gameState == STATE_MENU || gameState == STATE_LEVEL_SELECT)
    {
        drawMenu(window, a);
    }
    if (gameState == STATE_PLAYING)
    {
        if (level == 1)
        {
            window.draw(a.bgSpr);
            window.draw(a.groundSpr);
        }
        drawPlayer(window, a);
        drawBullets(window, a);
        drawCombs(window, a);
        drawBees(window, a);
        drawBird(window, a);
        drawHearts(window, a);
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
    bool selectKey = Keyboard::isKeyPressed(KEY_ENTER) || Keyboard::isKeyPressed(Keyboard::Key::Space);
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
        Text controls(a.font, "W/S or UP/DOWN to move ,Enter/Space tp select", 18);
#else
        Text title("BUZZ BOMBERS", a.font, 44);
        Text optPlay(menuInder == 0 ? "> PLAY / LEVEL SELECT" : "  PLAY / LEVEL SELECT", a.font, 28);
        Text optQuit(menuInder == 1 ? "> QUIT" : "  QUIT", a.font, 28);
        Text controls("W/S or Up/Down to move, Enter/Space to select", a.font, 18);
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
        Text lvl1(a.font, (menuInder == 0 ? ">LEVEL 1" : " LEVEL 1"), 28);
        Text lvl2(a.font, (menuInder == 1 ? ">LEVEL 2" : " LEVEL 2"), 28);
        Text lvl3(a.font, (menuInder == 2 ? ">LEVEL 3" : " LEVEL 3"), 28);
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
// PLAYER SYSTEM
#pragma region Player System Defn

float playerX = 0.0f;
float playerY = 0.0f;
float playerVy = 0.0f;
bool onGround = true;

const float Player_Speed = 320.0f;
const float Jump_speed = -560.f;
const float Gravity = 1450.0f;
const float Player_target_height = static_cast<float>(cell) * 2.2f;
const float GROUND_SURFACE_OFFSET = 2.0f * cell;
// functions
// getting back to ground
float getPlayerGroundY()
{
    return static_cast<float>(GROUND_ROW * cell) - GROUND_SURFACE_OFFSET;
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
}
// printing player
void drawPlayer(RenderWindow &window, Assets &a)
{
    window.draw(a.playerSpr);
}
#pragma endregion
// Shooting & Ammo-DEFN
#pragma region Shooting System Defn
const int MAX_ACTIVE_BULLETS = 64;
const float BULLET_SPEED = 600.0f;
const float FIRE_COOLDOWN = 0.3f;
const float RELOAD_TIME = 0.60f;
struct Bullet
{
    bool active;
    float x;
    float y;
};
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
    string ammoStr = isReloading ? ("Reloading...(" + to_string(bulletsLeft) + to_string(BULLETS_PER_MAG) + ")") : ("AMMO: " + to_string(bulletsLeft) + "/" + to_string(BULLETS_PER_MAG));
#ifdef SFML3
    Text ammoText(a.font, ammoStr, static_cast<float>(cell) / 2.0f);
#else
    Text ammoText(ammoStr, a.font, 20);
#endif
    float size = ammoStr.size();
    ammoText.setFillColor(isReloading ? Color::Yellow : Color::White);
    ammoText.setPosition(V(static_cast<float>(cell) / 2.0f, static_cast<float>(cell) / 2.0f - 2.0f));
    window.draw(ammoText);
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

    float fullW = static_cast<float>(tex.getSize().x) * spr.getScale().x;
    float fullH = static_cast<float>(tex.getSize().y) * spr.getScale().y;

    // Slight forgiving for hits
    halfW = fullW * 0.4f;
    halfH = fullH * 0.4f;
}
// Checking the collision
void checkBulletBeeCollision(Assets &a)
{
    float bulletW = static_cast<float>(a.bulletTex.getSize().x) * a.bulletSpr.getScale().x;
    float bulletH = static_cast<float>(a.bulletTex.getSize().y) * a.bulletSpr.getScale().y;
    if (bulletW <= 0.0f)
        bulletW = static_cast<float>(cell) * 0.25f;
    if (bulletH <= 0.0f)
        bulletH = static_cast<float>(cell) * 0.5f;

    for (int b = 0; b < MAX_ACTIVE_BULLETS; b++)
    {
        if (!bullets[b].active)
            continue;

        for (int i = 0; i < MAX_BEES; i++)
        {
            if (!bees[i].active)
                continue;

            float beeHalfW = 0.0f;
            float beeHalfH = 0.0f;
            getBeeHalfExtents(a, bees[i].type, beeHalfW, beeHalfH);

            bool overlapX = (bullets[b].x < bees[i].x + beeHalfW) &&
                            (bullets[b].x + bulletW > bees[i].x - beeHalfW);
            bool overlapY = (bullets[b].y < bees[i].y + beeHalfH) &&
                            (bullets[b].y + bulletH > bees[i].y - beeHalfH);

            if (overlapX && overlapY)
            {
                bool isFast = (bees[i].type == BEE_TYPE_FAST);
                float combW = getCombWidth(a, isFast);
                float combH = getCombHeight(a, isFast);
                float combX = bees[i].x - combW * 0.5f;
                float combY = bees[i].y - combH * 0.5f;
                spawnCombAt(combX, combY, isFast);

                bullets[b].active = false;
                bees[i].active = false;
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
    float maxX = static_cast<float>(resolutionX) - static_cast<float>(cell);
    float maxBeeY = static_cast<float>(LAST_BEE_ROW * cell);

    for (int i = 0; i < MAX_BEES; i++)
    {
        if (!bees[i].active)
            continue;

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

        if (bees[i].y > maxBeeY)
        {
            bees[i].y = maxBeeY;
        }
    }

    checkBulletBeeCollision(a);
}
void drawBees(RenderWindow &window, Assets &a)
{
    for (int i = 0; i < MAX_BEES; i++)
    {
        if (!bees[i].active)
            continue;

        if (bees[i].type == BEE_TYPE_FAST)
        {
            a.fastSpr.setPosition(V(bees[i].x, bees[i].y));
            window.draw(a.fastSpr);
        }
        else
        {
            a.beeSpr.setPosition(V(bees[i].x, bees[i].y));
            window.draw(a.beeSpr);
        }
    }
}
#pragma endregion
void drawHearts(RenderWindow &window, Assets &a)
{
    float heartW = static_cast<float>(a.heartTex.getSize().x) * a.heartSpr.getScale().x;
    float heartH = static_cast<float>(a.heartTex.getSize().y) * a.heartSpr.getScale().y;

    float marginX = static_cast<float>(cell) * 0.5f;
    float gap = static_cast<float>(cell) * 0.25f;
    float bottomMargin = static_cast<float>(cell) * 0.35f;
    float posY = static_cast<float>(resolutionY) - heartH - bottomMargin + 8.0f;

    for (int i = 0; i < lives; i++)
    {
        float posX = marginX + static_cast<float>(i) * (heartW + gap);
        a.heartSpr.setPosition(V(posX, posY));
        window.draw(a.heartSpr);
    }
}
//==========================================
//         HONEYCOMB / HIVE - DEFN
//==========================================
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

    for (int b = 0; b < MAX_ACTIVE_BULLETS; b++)
    {
        if (!bullets[b].active)
            continue;

        for (int i = 0; i < MAX_COMBS; i++)
        {
            if (!combs[i].active)
                continue;

            float cw = getCombWidth(a, combs[i].isRed);
            float ch = getCombHeight(a, combs[i].isRed);

            bool overlapX = (bullets[b].x < combs[i].x + cw) && (bullets[b].x + bulletW > combs[i].x);
            bool overlapY = (bullets[b].y < combs[i].y + ch) && (bullets[b].y + bulletH > combs[i].y);

            if (overlapX && overlapY)
            {
                bullets[b].active = false;
                combs[i].hp--;
                a.obstacleSnd.play();

                if (combs[i].hp <= 0)
                {
                    combs[i].active = false;
                    score += combs[i].isRed ? 150 : 50;
                }
                break;
            }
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
            dir = -dir;
            x += static_cast<float>(dir) * (cellH * 0.25f);
            y += cellH;
            return true;
        }
    }
    return false;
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
#pragma endregion
//==========================================
//            BIRD SYSTEM - DEFN
//==========================================
#pragma region Bird System Defn
struct Bird
{
    bool active;
    float x;
    float y;
    float speed;
    float spawnTimer;
    float animTimer;
    int animFrame;     // 0 or 1 for 2-frame sprite sheet
    float hitCooldown; // Prevents instant multi-hit life drain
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
    if (bird.targetCombIdx < 0 || bird.targetCombIdx >= MAX_COMBS || !combs[bird.targetCombIdx].active)
    {
        bird.targetCombIdx = findNearestComb();
    }

    float goalX = static_cast<float>(resolutionX) * 0.5f;
    float goalY = static_cast<float>(GROUND_ROW * cell) - static_cast<float>(cell) * 2.0f;

    if (bird.targetCombIdx != -1)
    {
        float cw = getCombWidth(a, combs[bird.targetCombIdx].isRed);
        float ch = getCombHeight(a, combs[bird.targetCombIdx].isRed);
        goalX = combs[bird.targetCombIdx].x + cw * 0.5f;
        goalY = combs[bird.targetCombIdx].y + ch * 0.5f;
    }

    float dx = goalX - bird.x;
    float dy = goalY - bird.y;
    float distSq = dx * dx + dy * dy;

    if (distSq > 1.0f)
    {
        float invLen = 1.0f / sqrt(distSq);
        bird.x += dx * invLen * bird.speed * dt;
        bird.y += dy * invLen * bird.speed * dt;
    }

    // Collect/consume the target hive on arrival
    if (bird.targetCombIdx != -1)
    {
        float eatRadius = static_cast<float>(cell) * 0.75f;
        if (distSq <= eatRadius * eatRadius)
        {
            combs[bird.targetCombIdx].active = false;
            bird.targetCombIdx = findNearestComb();
            if (bird.targetCombIdx == -1)
            {
                bird.active = false;
                bird.spawnTimer = 5.0f;
            }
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
    a.birdSpr.setOrigin(V(static_cast<float>(frameW) * 0.5f, static_cast<float>(frameH) * 0.5f));
    a.birdSpr.setPosition(V(bird.x, bird.y));
    window.draw(a.birdSpr);
}
#pragma endregion

//---------------------------------------------------
#pragma endregion
//===================================================