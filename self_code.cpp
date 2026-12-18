#include <iostream>
#include <string>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <optional>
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
    if (a.groundTex.getSize().x > 0)
    {
        float groundScaleX = static_cast<float>(resolutionX) / static_cast<float>(a.groundTex.getSize().x);
        float groundScaleY = GROUND_TARGET_HEIGHT / static_cast<float>(a.groundTex.getSize().y);
        a.groundSpr.setScale(V(groundScaleX, groundScaleY));
    }
    a.groundSpr.setPosition(V(0.0f, static_cast<float>(GROUND_ROW * cell)));
    //-----------------------------------------
    // player
    float s = getPlayerScale(a);
    a.playerSpr.setTexture(a.playerTex, true);
    a.playerSpr.setScale(V(s, s));
    //-----------------------------------------
    // bullet
    a.bulletSpr.setTexture(a.bulletTex, true);
    //-----------------------------------------
    // regular bee
    Vector2f beeCenter(
        static_cast<float>(a.beeTex.getSize().x) * 0.5f,
        static_cast<float>(a.beeTex.getSize().y) * 0.5f);

    a.beeSpr.setTexture(a.beeTex, true);
    a.beeSpr.setOrigin(beeCenter);
    //-----------------------------------------
    // FAST BEE
    Vector2f fastCenter(
        static_cast<float>(a.fastTex.getSize().x) * 0.5f,
        static_cast<float>(a.fastTex.getSize().y) * 0.5f);
    a.fastSpr.setTexture(a.fastTex, true);
    a.fastSpr.setOrigin(fastCenter);
    //----------------------------------------
    // Bird
    a.birdSpr.setTexture(a.birdTex, true);
    a.birdSpr.setOrigin(V(16, 0));
    //-----------------------------------------
    // Honey Comb
    a.combSpr.setTexture(a.combTex, true);
    a.combSpr.setScale(V(0.5f, 0.5f));
    //-----------------------------------------
    // red Comb
    a.redCombSpr.setTexture(a.redCombTex, true);
    a.redCombSpr.setScale(V(0.5f, 0.5f));
    //-----------------------------------------
    // hive
    a.hiveSpr.setTexture(a.hiveTex, true);
    a.hiveSpr.setScale(V(0.5f, 0.5f));
    //-----------------------------------------
    // flower
    a.flowerSpr.setTexture(a.flowerTex, true);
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
        drawBees(window, a);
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
        bulletW = 8.0f;
    if (bulletH <= 0.0f)
        bulletH = 16.0f;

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

            // bool to check
            bool overlapX = (bullets[b].x < bees[i].x + beeHalfW) &&
                            (bullets[b].x + bulletW > bees[i].x - beeHalfW);
            bool overlapY = (bullets[b].y < bees[i].y + beeHalfH) &&
                            (bullets[b].y + bulletH > bees[i].y - beeHalfH);
            if (overlapX && overlapY)
            {
                bullets[b].active = false;
                bees[i].active = false;
                score += (bees[i].type == BEE_TYPE_FAST) ? 250 : 100;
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
    float maxX = static_cast<float>(resolutionX - cell);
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
//---------------------------------------------------
#pragma endregion
//===================================================