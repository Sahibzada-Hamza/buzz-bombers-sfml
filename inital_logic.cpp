#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
#include <iomanip>
#include <ctime>
using namespace std;
//====================================
//      Global Constants&Variables
//====================================
#pragma region Global constans & variables
const int height = 25, width = 79;
char background[height][width];
bool quitFromControls;
// dots on bg
const int numdots = 20;
int dotsx[numdots], dotsy[numdots];
// Player positions
int posX = width / 2;
int posYOffset = 0;
// Jumping Variables
int velY = 0;
bool isGrounded = true;
int jumpTimer = 0;
int jumpSpeedDelay = 3;
// Bullets
char bullet = '|';
int bulletX = -1;
int bulletY = -1;
int bulletSpeedDelay = 3;
int bulletTimer = 0;
// Bullets Magazine
const int MAG_SIZE = 40;
int ammoLeft = MAG_SIZE;
int fireCooldown = 0;
const int fireGapFrames = 10;
bool isReloading = false;
int reloadTimer = 0;
const int reloadDurationFrames = 90;
// bullets restore
const int MAX_BULLETS = 20;
int bullX[MAX_BULLETS];
int bullY[MAX_BULLETS];
bool bullActive[MAX_BULLETS];
// bees
const int MAX_BEES = 10;
int beeX[MAX_BEES];
int beeY[MAX_BEES];
int beeDir[MAX_BEES];
int beeSpeedDelay[MAX_BEES];
int beeTimer[MAX_BEES];
bool beeActive[MAX_BEES];
int beeSpawnTimer = 0;
int nextSpawnDelay = 60;
// bees hit
const int MAX_HITS = 15;
int hitX[MAX_HITS];
int hitY[MAX_HITS];
int hitTimer[MAX_HITS];
bool hitActive[MAX_HITS];
const int hitDurationFrames = 100;
#pragma endregion
//==================================
//            Output buffers
//===================================
#pragma region KEYBOARD INPUTS
void moveCursorTopLeft()
{
    COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void setCursorVisible(bool visible)
{
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(out, &info);
    info.bVisible = visible;
    SetConsoleCursorInfo(out, &info);
}
enum KeyInput
{
    NONE = 0,
    LEFT_ARROW,
    RIGHT_ARROW,
    UP_ARROW,
    KEY_W,
    KEY_A,
    KEY_D,
    SPACE,
    KEY_R,
    KEY_P,
    KEY_Q
};
KeyInput getKeyPressed()
{
    if (!_kbhit())
    {
        return NONE;
    }

    int ch = _getch();
    if (ch == 0 || ch == 224)
    {
        int ext = _getch();
        if (ext == 75)
            return LEFT_ARROW;
        if (ext == 77)
            return RIGHT_ARROW;
        if (ext == 72)
            return UP_ARROW;
        return NONE;
    }

    if (ch == 'w' || ch == 'W')
        return KEY_W;
    if (ch == 'a' || ch == 'A')
        return KEY_A;
    if (ch == 'd' || ch == 'D')
        return KEY_D;
    if (ch == ' ')
        return SPACE;
    if (ch == 'r' || ch == 'R')
        return KEY_R;
    if (ch == 'p' || ch == 'P')
        return KEY_P;
    if (ch == 'q' || ch == 'Q')
        return KEY_Q;

    return NONE;
}
// Printer of all
inline void print_2d_char(char arr[][width])
{
    string frame;
    frame.reserve((height * (width + 1)) + 64);
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            frame.push_back(arr[i][j]);
        }
        frame.push_back('\n');
    }

    moveCursorTopLeft();
    cout << frame;
}
#pragma endregion
//================================================================
//     Working directory -- Before Main(Only func Declaration)
//================================================================
#pragma region Function declarations
// Player&Background
inline void background_();
inline void player_print();
inline void showControlsInGrid();
inline void resetGame();
inline void drawTextInGrid(int row, int startCol, const string &text);
inline void stars_bg();
inline void running();
// Bullets
inline void bullet_print();
inline void bulletshoot();
inline void initBullets();
inline void spawnBullet(int x, int y);
// MAgazine reload
inline void updateWeapon();
// beeeees................
void initBees();
void spawnBee();
void updateBees();
inline void beeprint();
// bees hit...............
void initHits();
void spawnHit(int x, int y);
inline void updateHits();
inline void hit_print();
inline void checkCollisions();
#pragma endregion

//========================================
//             MAIN FUNCTION
//========================================
int main()
{
    system("cls");
    srand(static_cast<unsigned int>(time(0)));
    stars_bg();
    initBees();
    initHits();
    initBullets();

    quitFromControls = false;
    showControlsInGrid();

    if (quitFromControls)
    {
        while (GetAsyncKeyState('Q') & 0x8000)
        {
            Sleep(15);
        }
        setCursorVisible(true);
        return 0;
    }

    running();
}
//=========================================
//         working directory -After Main
//==========================================
// Player & Background
inline void resetGame()
{
    posX = width / 2;
    posYOffset = 0;
    velY = 0;
    isGrounded = true;
    jumpTimer = 0;

    bulletTimer = 0;
    fireCooldown = 0;
    ammoLeft = MAG_SIZE;
    isReloading = false;
    reloadTimer = 0;

    initBullets();
    initBees();
    initHits();
}
inline void showControlsInGrid()
{
    setCursorVisible(false);

    // 1. Clear grid
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            background[i][j] = ' ';
        }
    }

    // 2. Place star dots in their regions
    for (int i = 0; i < numdots; i++)
    {
        if (dotsy[i] > 0 && dotsy[i] < height - 3 &&
            dotsx[i] > 1 && dotsx[i] < width - 2)
        {
            background[dotsy[i]][dotsx[i]] = '.';
        }
    }

    // 3. Draw borders
    for (int i = 0; i < width; i++)
    {
        background[0][i] = '=';
        background[height - 1][i] = '=';
        background[height - 2][i] = '=';
        background[height - 3][i] = '-';
    }
    for (int i = 0; i < height; i++)
    {
        background[i][0] = '|';
        background[i][1] = '|';
        background[i][width - 1] = '|';
        background[i][width - 2] = '|';
    }

    // 4. Stamp button controls inside the grid (overwriting dots where text lands)
    drawTextInGrid(3, 18, "=== CONTROLS ===");
    drawTextInGrid(5, 10, "A / D  or  Left / Right  : Move Left / Right");
    drawTextInGrid(7, 10, "W      or  Up Arrow      : Jump");
    drawTextInGrid(9, 10, "SPACE                    : Shoot");
    drawTextInGrid(11, 10, "R                        : Reload Ammo");
    drawTextInGrid(13, 10, "P                        : Replay / Reset");
    drawTextInGrid(15, 10, "Q                        : Quit");
    drawTextInGrid(18, 12, "Wait 3s, then press any key to start...");

    print_2d_char(background);

    DWORD startTime = GetTickCount();
    const DWORD minWaitMs = 3000;

    // Phase 1: Hold for 3 seconds (still allow Q to quit)
    while (GetTickCount() - startTime < minWaitMs)
    {
        if (GetAsyncKeyState('Q') & 0x8000)
        {
            quitFromControls = true;
            return;
        }
        Sleep(20);
    }

    // Drain any buffered keys from during the 3-second hold
    while (_kbhit())
    {
        (void)_getch();
    }

    // Phase 2: Wait until a key is pressed after the 3 seconds
    while (true)
    {
        if (GetAsyncKeyState('Q') & 0x8000)
        {
            quitFromControls = true;
            break;
        }

        bool anyKeyPressed =
            (GetAsyncKeyState(VK_RETURN) & 0x8000) ||
            (GetAsyncKeyState(VK_SPACE) & 0x8000) ||
            (GetAsyncKeyState(VK_UP) & 0x8000) ||
            (GetAsyncKeyState(VK_LEFT) & 0x8000) ||
            (GetAsyncKeyState(VK_RIGHT) & 0x8000) ||
            (GetAsyncKeyState('W') & 0x8000) ||
            (GetAsyncKeyState('A') & 0x8000) ||
            (GetAsyncKeyState('D') & 0x8000) ||
            (GetAsyncKeyState('R') & 0x8000) ||
            (GetAsyncKeyState('P') & 0x8000) ||
            (_kbhit() != 0);

        if (anyKeyPressed)
        {
            quitFromControls = false;
            while (_kbhit())
            {
                (void)_getch();
            }
            break;
        }

        Sleep(20);
    }
}
inline void background_()
{
    // all empty
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            background[i][j] = ' ';
        }
    }
    // dots
    for (int i = 0; i < numdots; i++)
    {
        background[dotsy[i]][dotsx[i]] = '.';
    }
    // boundary
    for (int i = 0; i < width; i++)
    {
        background[0][i] = '=';
    }
    for (int i = 0; i < width; i++)
    {
        background[height - 1][i] = '=';
        background[height - 2][i] = '=';
        background[height - 3][i] = '-';
    }
    for (int i = 0; i < height; i++)
    {
        background[i][0] = '|';
        background[i][1] = '|';
    }
    for (int i = 0; i < height; i++)
    {
        background[i][width - 1] = '|';
        background[i][width - 2] = '|';
    }
    // boundarydone here ^
    // insider working here.
    // bees..
    beeprint();
    player_print();
    hit_print();
    // bullets print
    bullet_print();
    string hud;
    if (isReloading)
    {
        int pct = (reloadTimer * 100) / reloadDurationFrames;
        hud = " RELOADING... " + to_string(pct) + "% ";
    }
    else
    {
        hud = " AMMO: " + to_string(ammoLeft) + "/" + to_string(MAG_SIZE) + " ";
    }

    int hudRow = height - 2;
    for (size_t i = 0; i < hud.size() && (int)i + 3 < width - 3; i++)
    {
        background[hudRow][3 + i] = hud[i];
    }
    print_2d_char(background);
}
inline void drawTextInGrid(int row, int startCol, const string &text)
{
    if (row <= 0 || row >= height - 3)
        return;

    for (size_t i = 0; i < text.size(); i++)
    {
        int col = startCol + static_cast<int>(i);
        if (col >= 2 && col < width - 2)
        {
            background[row][col] = text[i];
        }
    }
}
inline void stars_bg()
{
    for (int i = 0; i < numdots; i++)
    {
        int x = rand() % (width - 5) + 3;
        int y = rand() % (height - 4) + 1;
        dotsx[i] = x;
        dotsy[i] = y;
    }
}
inline void player_print()
{
    if (posX < 4)
        posX = 4;
    if (posX > width - 4)
        posX = width - 4;
    // jumper
    int baseRow = (height - 4) - posYOffset;
    int noseRow = (height - 5) - posYOffset;
    if (noseRow < 1)
    {
        noseRow = 1;
        baseRow = 2;
    }
    background[baseRow][posX] = '_';
    background[baseRow][posX - 1] = '[';
    background[baseRow][posX + 1] = ']';
    background[noseRow][posX] = '^';
}
// Jumping logics
inline void jump()
{
    if (!isGrounded)
    {
        jumpTimer++;
        if (jumpTimer >= jumpSpeedDelay)
        {
            jumpTimer = 0;
            posYOffset += velY > 0 ? 1 : -1;

            if (velY > 0)
            {
                velY--; // Slow down ascent toward apex
                if (velY == 0)
                {
                    velY = -1; // Start falling
                }
            }
            else
            {
                if (posYOffset <= 0)
                {
                    posYOffset = 0;
                    velY = 0;
                    isGrounded = true;
                }
            }
        }
    }
}
// Bullets logics
inline void bulletshoot()
{
    bulletTimer++;
    if (bulletTimer >= bulletSpeedDelay)
    {
        bulletTimer = 0;
        for (int i = 0; i < MAX_BULLETS; i++)
        {
            if (bullActive[i])
            {
                if (bullY[i] > 1)
                {
                    bullY[i]--;
                }
                else
                {
                    bullActive[i] = false;
                }
            }
        }
    }
}
inline void bullet_print()
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (bullActive[i] && bullY[i] > 0 && bullY[i] < height - 1 &&
            bullX[i] > 1 && bullX[i] < width - 2)
        {
            background[bullY[i]][bullX[i]] = bullet;
        }
    }
}
inline void initBullets() // all bullets to false,and pos to -1
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        bullActive[i] = false;
        bullX[i] = -1;
        bullY[i] = -1;
    }
}
inline void spawnBullet(int x, int y) // bullets spawn here
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (!bullActive[i])
        {
            bullActive[i] = true;
            bullX[i] = x;
            bullY[i] = y;
            return;
        }
    }
}
// Magazine reload
inline void updateWeapon()
{
    if (fireCooldown > 0)
        fireCooldown--;

    if (isReloading)
    {
        reloadTimer++;
        if (reloadTimer >= reloadDurationFrames)
        {
            reloadTimer = 0;
            isReloading = false;
            ammoLeft = MAG_SIZE;
        }
    }
}
// beeess....................
inline void beeprint()
{
    for (int i = 0; i < MAX_BEES; i++)
    {
        if (beeActive[i] && beeY[i] > 0 && beeY[i] < height - 3 &&
            beeX[i] > 1 && beeX[i] < width - 2)
        {
            background[beeY[i]][beeX[i]] = '@';
        }
    }
}
inline void initBees()
{
    for (int i = 0; i < MAX_BEES; i++)
    {
        beeActive[i] = false;
        beeX[i] = -1;
        beeY[i] = -1;
        beeDir[i] = -1;
        beeSpeedDelay[i] = 3;
        beeTimer[i] = 0;
    }
    beeSpawnTimer = 0;
    nextSpawnDelay = rand() % 50 + 30;
}
inline void spawnBee()
{
    for (int i = 0; i < MAX_BEES; i++)
    {
        if (!beeActive[i])
        {
            beeActive[i] = true;
            beeX[i] = rand() % (width - 4) + 2;
            beeY[i] = (rand() % 2 == 0) ? 1 : (rand() % 3 == 0) ? 3
                                                                : 2;
            beeDir[i] = (rand() % 2 == 0) ? -1 : 1;
            beeSpeedDelay[i] = rand() % 5 + 1;
            beeTimer[i] = 0;
            return;
        }
    }
}
inline void updateBees()
{
    // 1. Random interval spawning
    beeSpawnTimer++;
    if (beeSpawnTimer >= nextSpawnDelay)
    {
        beeSpawnTimer = 0;
        nextSpawnDelay = rand() % 90 + 35;
        spawnBee();
    }

    //  Move each active bee at its own speed
    for (int i = 0; i < MAX_BEES; i++)
    {
        if (!beeActive[i])
            continue;

        beeTimer[i]++;
        if (beeTimer[i] < beeSpeedDelay[i])
            continue;

        beeTimer[i] = 0;

        if (beeDir[i] == -1)
        {
            if (beeX[i] > 2)
            {
                beeX[i]--;
            }
            else
            {
                if (beeY[i] < height - 2)
                {
                    beeY[i] += 2;
                }
                else
                {
                    // Reached bottom playable row; despawn or wrap
                    beeActive[i] = false;
                    continue;
                }
                beeDir[i] = 1;
                beeX[i] = 2;
            }
        }
        else // beeDir[i] == 1
        {
            if (beeX[i] < width - 3)
            {
                beeX[i]++;
            }
            else
            {
                if (beeY[i] + 1 < height - 3)
                {
                    beeY[i] += 2;
                }
                else
                {
                    beeActive[i] = false;
                    continue;
                }
                beeDir[i] = -1;
                beeX[i] = width - 3;
            }
        }
    }
}
// bees hit print
inline void initHits()
{
    for (int i = 0; i < MAX_HITS; i++)
    {
        hitActive[i] = false;
        hitX[i] = -1;
        hitY[i] = -1;
        hitTimer[i] = 0;
    }
}
inline void spawnHit(int x, int y)
{
    for (int i = 0; i < MAX_HITS; i++)
    {
        if (!hitActive[i])
        {
            hitActive[i] = true;
            hitX[i] = x;
            hitY[i] = y;
            hitTimer[i] = hitDurationFrames;
            return;
        }
    }
}
inline void updateHits()
{
    for (int i = 0; i < MAX_HITS; i++)
    {
        if (hitActive[i])
        {
            hitTimer[i]--;
            if (hitTimer[i] <= 0)
            {
                hitActive[i] = false;
            }
        }
    }
}
inline void hit_print()
{
    for (int i = 0; i < MAX_HITS; i++)
    {
        if (hitActive[i] && hitY[i] > 0 && hitY[i] < height - 3 &&
            hitX[i] > 1 && hitX[i] < width - 2)
        {
            background[hitY[i]][hitX[i]] = 'x';
        }
    }
}
inline void checkCollisions()
{
    for (int b = 0; b < MAX_BULLETS; b++)
    {
        if (!bullActive[b])
            continue;

        for (int k = 0; k < MAX_BEES; k++)
        {
            if (!beeActive[k])
                continue;

            bool exactHit = (bullX[b] == beeX[k] && bullY[b] == beeY[k]);
            bool passThroughHit = (bullX[b] == beeX[k] && bullY[b] + 1 == beeY[k]);

            if (exactHit || passThroughHit)
            {
                int impactX = beeX[k];
                int impactY = beeY[k];

                bullActive[b] = false;
                bullX[b] = -1;
                bullY[b] = -1;

                beeActive[k] = false;
                beeX[k] = -1;
                beeY[k] = -1;

                spawnHit(impactX, impactY);
                break; // This bullet is spent; move to next bullet
            }
        }
    }
}
//=========================================
//               loop runner
//==========================================
inline void running()
{
    setCursorVisible(false);
    int moveTimer = 0;
    const int moveSpeedDelay = 2;
    int replayCooldown = 0;

    bool running = true;
    while (running)
    {
        moveCursorTopLeft();
        KeyInput key_pressed = getKeyPressed();
        (void)key_pressed;

        bool upHeld = (GetAsyncKeyState(VK_UP) & 0x8000) || (GetAsyncKeyState('W') & 0x8000);
        bool leftHeld = (GetAsyncKeyState(VK_LEFT) & 0x8000) || (GetAsyncKeyState('A') & 0x8000);
        bool rightHeld = (GetAsyncKeyState(VK_RIGHT) & 0x8000) || (GetAsyncKeyState('D') & 0x8000);
        bool spaceHeld = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;

        if (replayCooldown > 0)
            replayCooldown--;

        if (GetAsyncKeyState('Q') & 0x8000)
        {
            running = false;
            break;
        }

        // Manual reload with R
        if ((GetAsyncKeyState('R') & 0x8000) && !isReloading && ammoLeft < MAG_SIZE)
        {
            isReloading = true;
            reloadTimer = 0;
        }

        // Full replay / reset with P
        if ((GetAsyncKeyState('P') & 0x8000) && replayCooldown == 0)
        {
            resetGame();
            quitFromControls = false;
            showControlsInGrid();

            if (quitFromControls)
            {
                running = false;
                break;
            }

            // Reset frame timers so gameplay starts cleanly after the pause
            moveTimer = 0;
            replayCooldown = 15;
            moveCursorTopLeft();
            continue;
        }

        moveTimer++;
        if (moveTimer >= moveSpeedDelay)
        {
            if (leftHeld || rightHeld)
            {
                moveTimer = 0;
                if (leftHeld)
                    posX--;
                if (rightHeld)
                    posX++;
            }
        }

        if (upHeld && isGrounded)
        {
            velY = 4;
            isGrounded = false;
            jumpTimer = 0;
        }

        // Shooting (independent of movement & jump)
        if (spaceHeld && !isReloading && fireCooldown == 0 && ammoLeft > 0)
        {
            int noseRow = (height - 5) - posYOffset;
            if (noseRow < 2)
                noseRow = 2;

            spawnBullet(posX, noseRow - 1);
            ammoLeft--;
            fireCooldown = fireGapFrames;

            if (ammoLeft <= 0)
            {
                ammoLeft = 0;
                isReloading = true;
                reloadTimer = 0;
            }
        }

        jump();
        bulletshoot();
        updateWeapon();
        updateBees();
        checkCollisions();
        updateHits();
        Sleep(16);
        background_();
    }

    setCursorVisible(true);
}