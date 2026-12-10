#include <windows.h>
#include <GL/freeglut.h>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <deque>

// Игровые данные и функции, реализованные в game.cpp.
struct Cell { int x, z; };
extern std::vector<Cell> snake;
extern Cell food, dir;
extern std::deque<Cell> turns;
extern bool gameOver, win, paused;
void restart();
void moveSnake();
void changeDirection(int x, int z);
void testWin();

// Функции построения сцены, реализованные в graphics.cpp.
void createEyeTexture();
void display();
void resize(int w, int h);

#ifndef GL_MULTISAMPLE
#define GL_MULTISAMPLE 0x809D
#endif

const int STEP_MS = 350;
const int INPUT_MS = 10;
int lastStep;
HWND gameWindow;

// Win32: проверяем физические клавиши через скан-коды.
// Скан-коды W/A/S/D/R не меняются при смене раскладки.
bool pressed(int key, int scan = 0) {
    if (scan) key = MapVirtualKeyW(scan, MAPVK_VSC_TO_VK_EX);
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

void pollInput() {
    const bool keys[] = {
        pressed(0, 0x11) || pressed(VK_UP),
        pressed(0, 0x1F) || pressed(VK_DOWN),
        pressed(0, 0x1E) || pressed(VK_LEFT),
        pressed(0, 0x20) || pressed(VK_RIGHT),
        pressed(0, 0x13), pressed(VK_SPACE), pressed(VK_ESCAPE), pressed(VK_F2)
    };
    static bool old[8] = {};
    for (int i = 0; i < 8; i++) {
        // Только новое нажатие, а не удержание клавиши.
        if (keys[i] && !old[i] && GetForegroundWindow() == gameWindow) {
            if (i == 0) changeDirection(0, -1);
            if (i == 1) changeDirection(0, 1);
            if (i == 2) changeDirection(-1, 0);
            if (i == 3) changeDirection(1, 0);
            if (i == 4) { restart(); lastStep = glutGet(GLUT_ELAPSED_TIME); }
            if (i == 5 && !gameOver && !win) {
                paused = !paused;
                lastStep = glutGet(GLUT_ELAPSED_TIME);
            }
            if (i == 6) glutLeaveMainLoop();
            if (i == 7) { testWin(); lastStep = glutGet(GLUT_ELAPSED_TIME); }
        }
        old[i] = keys[i];
    }
}

// Ввод проверяется каждые 10 мс, движение - каждые 350 мс.
void timer(int) {
    pollInput();
    int now = glutGet(GLUT_ELAPSED_TIME);
    if (GetForegroundWindow() != gameWindow && !gameOver && !win)
        paused = true;
    if (now - lastStep >= STEP_MS) {
        moveSnake();
        lastStep = now;
    }
    glutPostRedisplay();
    glutTimerFunc(INPUT_MS, timer, 0);
}

int main(int argc, char** argv) {
    srand((unsigned)time(nullptr));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_STENCIL | GLUT_MULTISAMPLE);
    glutSetOption(GLUT_MULTISAMPLE, 8);
    glutInitWindowSize(1280, 900);
    glutCreateWindow("Snake 3D");
    gameWindow = FindWindowA(nullptr, "Snake 3D");
    restart();
    glEnable(GL_MULTISAMPLE);
    glClearColor(0.09f, 0.12f, 0.16f, 1);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    const float ambient[] = {0.35f, 0.35f, 0.35f, 1};
    const float diffuse[] = {0.85f, 0.85f, 0.85f, 1};
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    createEyeTexture();
    glutDisplayFunc(display);
    glutReshapeFunc(resize);
    glutTimerFunc(INPUT_MS, timer, 0);
    glutMainLoop();
    return 0;
}
