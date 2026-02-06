#include <windows.h>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <cstdio>
using namespace std;

#define GRID_SIZE 20
#define CELL_SIZE 20
#define WINDOW_WIDTH (GRID_SIZE * CELL_SIZE)
#define WINDOW_HEIGHT (GRID_SIZE * CELL_SIZE + 35)

enum Direction { UP, DOWN, LEFT, RIGHT };
enum GameState { MENU, PLAYING, PAUSED, GAME_OVER };

struct Point {
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class SnakeGame {
private:
    HWND hwnd;
    HDC hdc;
    HBRUSH snakeBrush, foodBrush, bgBrush;
    HPEN pen;
    
    vector<Point> snake;
    Point food;
    Direction direction;
    GameState gameState;
    int score;
    bool gameRunning;
    
public:
    SnakeGame() : direction(RIGHT), gameState(MENU), score(0), gameRunning(true) {
        snakeBrush = CreateSolidBrush(RGB(0, 255, 0));
        foodBrush = CreateSolidBrush(RGB(255, 0, 0));
        bgBrush = CreateSolidBrush(RGB(0, 0, 0));
        pen = CreatePen(PS_SOLID, 1, RGB(128, 128, 128));
        
        initGame();
    }
    
    ~SnakeGame() {
        DeleteObject(snakeBrush);
        DeleteObject(foodBrush);
        DeleteObject(bgBrush);
        DeleteObject(pen);
    }
    
    void initGame() {
        snake.clear();
        snake.push_back(Point(10, 10));
        snake.push_back(Point(9, 10));
        snake.push_back(Point(8, 10));
        direction = RIGHT;
        score = 0;
        generateFood();
    }
    
    void generateFood() {
        srand(time(0));
        do {
            food.x = rand() % GRID_SIZE;
            food.y = rand() % GRID_SIZE;
        } while (isSnakePosition(food.x, food.y));
    }
    
    bool isSnakePosition(int x, int y) {
        for (const Point& segment : snake) {
            if (segment.x == x && segment.y == y) {
                return true;
            }
        }
        return false;
    }
    
    void moveSnake() {
        if (gameState != PLAYING) return;
        
        Point newHead = snake[0];
        
        switch (direction) {
            case UP: newHead.y--; break;
            case DOWN: newHead.y++; break;
            case LEFT: newHead.x--; break;
            case RIGHT: newHead.x++; break;
        }
        
        // 穿透边缘功能
        if (newHead.x < 0) newHead.x = GRID_SIZE - 1;
        if (newHead.x >= GRID_SIZE) newHead.x = 0;
        if (newHead.y < 0) newHead.y = GRID_SIZE - 1;
        if (newHead.y >= GRID_SIZE) newHead.y = 0;
        
        if (isSnakePosition(newHead.x, newHead.y)) {
            gameState = GAME_OVER;
            return;
        }
        
        snake.insert(snake.begin(), newHead);
        
        if (newHead.x == food.x && newHead.y == food.y) {
            score += 10;
            Beep(1000, 100); // 播放吃到食物的音效
            generateFood();
        } else {
            snake.pop_back();
        }
    }
    
    void changeDirection(Direction newDirection) {
        if (gameState != PLAYING) return;
        
        if ((direction == UP && newDirection != DOWN) ||
            (direction == DOWN && newDirection != UP) ||
            (direction == LEFT && newDirection != RIGHT) ||
            (direction == RIGHT && newDirection != LEFT)) {
            direction = newDirection;
        }
    }
    
    void draw(HDC hdc) {
        RECT bgRect = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
        FillRect(hdc, &bgRect, bgBrush);
        
        if (gameState == MENU) {
            drawMenu(hdc);
        } else if (gameState == GAME_OVER) {
            drawGameOver(hdc);
        } else {
            drawGrid(hdc);
            drawSnake(hdc);
            drawFood(hdc);
            drawScore(hdc);
        }
        
        if (gameState == PAUSED) {
            drawPaused(hdc);
        }
    }
    
    void drawGrid(HDC hdc) {
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        for (int i = 0; i <= GRID_SIZE; i++) {
            MoveToEx(hdc, i * CELL_SIZE, 0, NULL);
            LineTo(hdc, i * CELL_SIZE, GRID_SIZE * CELL_SIZE);
            MoveToEx(hdc, 0, i * CELL_SIZE, NULL);
            LineTo(hdc, GRID_SIZE * CELL_SIZE, i * CELL_SIZE);
        }
        SelectObject(hdc, oldPen);
    }
    
    void drawSnake(HDC hdc) {
        for (const Point& segment : snake) {
            RECT rect = {segment.x * CELL_SIZE + 2, segment.y * CELL_SIZE + 2,
                        (segment.x + 1) * CELL_SIZE - 2, (segment.y + 1) * CELL_SIZE - 2};
            FillRect(hdc, &rect, snakeBrush);
        }
    }
    
    void drawFood(HDC hdc) {
        RECT rect = {food.x * CELL_SIZE + 2, food.y * CELL_SIZE + 2,
                    (food.x + 1) * CELL_SIZE - 2, (food.y + 1) * CELL_SIZE - 2};
        FillRect(hdc, &rect, foodBrush);
    }
    
    void drawScore(HDC hdc) {
        SetTextColor(hdc, RGB(255, 255, 255));
        SetBkMode(hdc, TRANSPARENT);
        char scoreText[50];
        sprintf(scoreText, "Score: %d", score);
        TextOut(hdc, 10, GRID_SIZE * CELL_SIZE + 10, scoreText, strlen(scoreText));
    }
    
    void drawMenu(HDC hdc) {
        SetTextColor(hdc, RGB(0, 255, 0));
        SetBkMode(hdc, TRANSPARENT);
        
        const char* title = "SNAKE GAME";
        int titleX = (GRID_SIZE * CELL_SIZE - 100) / 2;
        TextOut(hdc, titleX, 150, title, strlen(title));
        
        SetTextColor(hdc, RGB(255, 255, 255));
        const char* startMsg = "Press SPACE to Start";
        int startX = (GRID_SIZE * CELL_SIZE - 160) / 2;
        TextOut(hdc, startX, 250, startMsg, strlen(startMsg));
        
        const char* controlMsg = "Use WASD or Arrow Keys";
        int controlX = (GRID_SIZE * CELL_SIZE - 175) / 2;
        TextOut(hdc, controlX, 290, controlMsg, strlen(controlMsg));
    }
    
    void drawGameOver(HDC hdc) {
        SetTextColor(hdc, RGB(255, 0, 0));
        SetBkMode(hdc, TRANSPARENT);
        TextOut(hdc, WINDOW_WIDTH/2 - 50, WINDOW_HEIGHT/2 - 40, "GAME OVER", 9);
        
        char scoreText[50];
        sprintf(scoreText, "Final Score: %d", score);
        SetTextColor(hdc, RGB(255, 255, 255));
        TextOut(hdc, WINDOW_WIDTH/2 - 60, WINDOW_HEIGHT/2, scoreText, strlen(scoreText));
        TextOut(hdc, WINDOW_WIDTH/2 - 80, WINDOW_HEIGHT/2 + 40, "Press SPACE to Restart", 21);
    }
    
    void drawPaused(HDC hdc) {
        SetTextColor(hdc, RGB(255, 255, 0));
        SetBkMode(hdc, TRANSPARENT);
        TextOut(hdc, WINDOW_WIDTH/2 - 40, WINDOW_HEIGHT/2 - 20, "PAUSED", 6);
        TextOut(hdc, WINDOW_WIDTH/2 - 80, WINDOW_HEIGHT/2 + 20, "Press P to Resume", 17);
    }
    
void handleKeyPress(WPARAM key) {
        switch (key) {
            case VK_SPACE:
                if (gameState == MENU || gameState == GAME_OVER) {
                    initGame();
                    gameState = PLAYING;
                } else if (gameState == PAUSED) {
                    gameState = PLAYING;
                } else if (gameState == PLAYING) {
                    // Space can act as pause if desired
                }
                break;
            case VK_UP:
            case 'W':
            case 'w':
                changeDirection(UP); 
                break;
            case VK_DOWN:
            case 'S':
            case 's':
                changeDirection(DOWN); 
                break;
            case VK_LEFT:
            case 'A':
            case 'a':
                changeDirection(LEFT); 
                break;
            case VK_RIGHT:
            case 'D':
            case 'd':
                changeDirection(RIGHT); 
                break;
            case 'P':
            case 'p':
                if (gameState == PLAYING) gameState = PAUSED;
                else if (gameState == PAUSED) gameState = PLAYING;
                break;
            case VK_ESCAPE: gameRunning = false; break;
        }
    }
    
    bool isGameRunning() const { return gameRunning; }
    GameState getGameState() const { return gameState; }
};

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

SnakeGame* game = nullptr;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char* className = "SnakeGameWindow";
    
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(hInstance, "IDI_ICON1");
    wc.hIconSm = LoadIcon(hInstance, "IDI_ICON1");
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = className;
    
    RegisterClassEx(&wc);
    
    // Calculate the actual window size needed for the client area
    RECT clientRect = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
    DWORD windowStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&clientRect, windowStyle, FALSE);
    
    int actualWindowWidth = clientRect.right - clientRect.left;
    int actualWindowHeight = clientRect.bottom - clientRect.top;
    
    HWND hwnd = CreateWindowEx(
        0,
        className,
        "Snake Game",
        windowStyle,
        CW_USEDEFAULT, CW_USEDEFAULT,
        actualWindowWidth, actualWindowHeight,
        NULL, NULL, hInstance, NULL
    );
    
    if (hwnd == NULL) {
        return 0;
    }
    
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    
    game = new SnakeGame();
    // Use timer for smoother gameplay
    SetTimer(hwnd, 1, 80, NULL); // 80ms per tick ~ 12.5 FPS
    
    // Force initial paint to show menu immediately
    InvalidateRect(hwnd, NULL, FALSE);
    
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    KillTimer(hwnd, 1);
    
    delete game;
    return (int)msg.wParam;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_TIMER:
            if (wParam == 1 && game) {
                if (game->getGameState() == PLAYING) {
                    game->moveSnake();
                    InvalidateRect(hwnd, NULL, FALSE);
                }
            }
            return 0;
        
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            if (game) {
                game->draw(hdc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        
        case WM_KEYDOWN:
            if (game) {
                game->handleKeyPress(wParam);
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;
        
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}