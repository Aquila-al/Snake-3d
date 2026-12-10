#include <GL/freeglut.h>
#include <string>
#include <vector>

// Данные змейки используются для вычисления количества очков.
struct Cell { int x, z; };
extern std::vector<Cell> snake;
extern bool paused, gameOver, win;

// Рисуем прямоугольник в экранных координатах.
void panel(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x+w, y);
    glVertex2f(x+w, y+h); glVertex2f(x, y+h);
    glEnd();
}

// Выводим строку с помощью растрового шрифта FreeGLUT.
void text(float x, float y, const std::string& str) {
    glRasterPos2f(x, y);
    for (unsigned char c : str) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

// Вычисляем ширину надписи для выравнивания по центру.
int textWidth(const std::string& str) {
    int w = 0;
    for (unsigned char c : str) w += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, c);
    return w;
}

// Рисуем интерфейс поверх трехмерной сцены в ортографической проекции.
void drawUI() {
    int w = glutGet(GLUT_WINDOW_WIDTH), h = glutGet(GLUT_WINDOW_HEIGHT);
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix(); glLoadIdentity();
    glOrtho(0, w, h, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix(); glLoadIdentity();

    std::string score = "Score: " + std::to_string(snake.size() - 3);
    glColor4f(0.04f, 0.07f, 0.11f, 0.9f);
    panel(w-170, 15, 155, 44);
    glColor3f(1, 1, 1);
    text(w-92-textWidth(score)/2, 43, score);

    if (paused || gameOver || win) {
        std::string title = win ? "YOU WIN" : gameOver ? "GAME OVER" : "PAUSE";
        std::string hint = (win || gameOver) ? "R - Restart" : "Space - Continue";
        glColor4f(0.03f, 0.05f, 0.08f, 0.35f);
        panel(0, 0, w, h);
        glColor4f(0.06f, 0.10f, 0.15f, 0.95f);
        panel(w/2-145, h/2-55, 290, 110);
        if (win) glColor3f(0.55f, 1, 0.55f);
        else if (gameOver) glColor3f(1, 0.45f, 0.45f);
        else glColor3f(1, 1, 1);
        text(w/2-textWidth(title)/2, h/2-12, title);
        glColor3f(0.85f, 0.9f, 1);
        text(w/2-textWidth(hint)/2, h/2+24, hint);
    }
    glPopMatrix();
    glMatrixMode(GL_PROJECTION); glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}
