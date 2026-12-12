#include <iostream>
#include <string>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <optional>
using namespace std;
using namespace sf;
//===================================================
#pragma region FUNCTION DECLARATION & VARIABLES
//==========================================
//       Defining which SFML Version
//==========================================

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

//==========================================
//        All Constants-in logic
//==========================================

#pragma region Global Constants
// screen and grid
const int resolutionX = 960;
const int resolutionY = 640;
const int cell = 32;
const int COLS = resolutionX / cell;
const int ROWS = resolutionY / cell;
// Important ROWS
const int FIRST_TIER_ROW = 1;
const int LAST_BEE_ROW = 16;
const int FLOWER_ROW = 17;
const int GROUND_ROW = 18;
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
// levels difficulties
const int levelRegularBees[3] = {20, 15, 20};
const int levelFastBees[3] = {0, 5, 10};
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

string banner = "";
float bannerTimer = 0;
#pragma endregion

//==========================================
//       ASSET STRUCT FOR LOADING WINDOW
//==========================================

struct Assets
{
    // Texture class in SFML stored loaded image pixel data
    Texture playerTex, bulletTex, beeTex, fastTex, birdTex, combTex, redCombTex, hiveTex, flowerTex;
    // sprite class representing drawable 2D images
    Sprite playerSpr, bulletSpr, beeSpr, fastSpr, birdSpr, combSpr, redCombSpr, hiveSpr, flowerSpr;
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
               fireSnd(fireBuf), hitSnd(hitBuf), obstacleSnd(obstacleBuf) {}
};

//==========================================
//           LOADING ENVIRONMENT -DECLR
//==========================================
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
    while (running & window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f)
            dt = 0.05f;

        handleWindowEvents(window, running);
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
    return ok;
}
// small sounds loading
bool loadSounds(Assets &a)
{
    bool ok = 1;
    ok &= a.fireBuf.loadFromFile("Sound Effects/fire.wav"); // fire sound
    ok &= a.hitBuf.loadFromFile("Sound Effects/hit.wav");   // beehit sound effect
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
    // player
    a.playerSpr.setTexture(a.playerTex, true);
    a.playerSpr.setScale(V(0.5f, 0.5f));
    // bullet
    a.bulletSpr.setTexture(a.bulletTex, true);
    // BEE
    a.beeSpr.setTexture(a.beeTex, true);
    a.beeSpr.setOrigin(V(23, 11));
    // Fast BEE
    a.fastSpr.setTexture(a.fastTex, true);
    a.fastSpr.setOrigin(V(23, 11));
    // Bird
    a.birdSpr.setTexture(a.birdTex, true);
    a.birdSpr.setOrigin(V(16, 0));
    // Honey Comb
    a.combSpr.setTexture(a.combTex, true);
    a.combSpr.setScale(V(0.5f, 0.5f));
    // red Comb
    a.redCombSpr.setTexture(a.redCombTex, true);
    a.redCombSpr.setScale(V(0.5f, 0.5f));
    // hive
    a.hiveSpr.setTexture(a.hiveTex, true);
    a.hiveSpr.setScale(V(0.5f, 0.5f));
    // flower
    a.flowerSpr.setTexture(a.flowerTex, true);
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
#ifdef SFML3
    //(font,text,size in px)
    Text titleText(a.font, "BUZZ BOMBERS", 42);
#else
    Text titleText("BUZZBOMBERS", a.font, 32);
#endif
    // Now setting text other things
    titleText.setFillColor(Color::White);
    titleText.setPosition(V(resolutionX / 3, resolutionY / 6));
    window.draw(titleText);
    window.display();
}
#pragma endregion
//-----------------------------------------------
#pragma endregion
//===================================================