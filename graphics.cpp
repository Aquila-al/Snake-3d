#include <GL/freeglut.h>
#include <vector>

// Игровые данные, используемые при построении трехмерной сцены.
constexpr int N = 12;
struct Cell { int x, z; };
extern std::vector<Cell> snake;
extern Cell food, dir;
extern bool win;

// Функция двумерного интерфейса из ui.cpp.
void drawUI();
#include <cstddef>
using std::size_t;

GLuint eyeTexture;

// Рисуем куб: 8 вершин, 6 граней и нормали к ним.
void cube() {
    const float v[8][3] = {
        {-0.5,-0.5,-0.5}, {0.5,-0.5,-0.5}, {0.5,0.5,-0.5}, {-0.5,0.5,-0.5},
        {-0.5,-0.5,0.5}, {0.5,-0.5,0.5}, {0.5,0.5,0.5}, {-0.5,0.5,0.5}
    };
    const int faces[6][4] = {
        {0,3,2,1}, {4,5,6,7}, {0,4,7,3}, {1,2,6,5}, {0,1,5,4}, {3,7,6,2}
    };
    const float normals[6][3] = {
        {0,0,-1}, {0,0,1}, {-1,0,0}, {1,0,0}, {0,-1,0}, {0,1,0}
    };
    glBegin(GL_QUADS);
    for (int i = 0; i < 6; i++) {
        glNormal3fv(normals[i]);
        for (int j = 0; j < 4; j++) glVertex3fv(v[faces[i][j]]);
    }
    glEnd();
}

// Перенос и масштабирование единичного куба.
void block(float x, float y, float z, float w, float h, float d) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    cube();
    glPopMatrix();
}

// Рисуем клетки игрового поля в плоскости XZ.
void field() {
    glNormal3f(0, 1, 0);
    glBegin(GL_QUADS);
    for (int x = 0; x < N; x++) {
        for (int z = 0; z < N; z++) {
            float c = (x + z) % 2 == 0 ? 0.65f : 0.48f;
            glColor3f(c, c, c);
            glVertex3f(x, 0, z);
            glVertex3f(x, 0, z+1);
            glVertex3f(x+1, 0, z+1);
            glVertex3f(x+1, 0, z);
        }
    }
    glEnd();
}

// Создаем RGB-текстуру глаза: белый фон и черный круг-зрачок.
void createEyeTexture() {
    unsigned char pixels[32][32][3];
    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 32; x++) {
            int dx = x - 16, dy = y - 16;
            unsigned char color = dx*dx + dy*dy < 49 ? 15 : 255;
            for (int k = 0; k < 3; k++) pixels[y][x][k] = color;
        }
    }
    glGenTextures(1, &eyeTexture);
    glBindTexture(GL_TEXTURE_2D, eyeTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 32, 32, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, pixels);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

// Два текстурированных квадрата на верхней грани головы.
void eyes() {
    glPushMatrix();
    glTranslatef(snake[0].x + 0.5f, 0.801f, snake[0].z + 0.5f);
    // В локальных координатах голова смотрит вдоль +X.
    int angle = 0;
    if (dir.x == -1) angle = 180;
    if (dir.z == -1) angle = 90;
    if (dir.z == 1) angle = -90;
    glRotatef(angle, 0, 1, 0);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, eyeTexture);
    glColor3f(1, 1, 1);
    for (int i = -1; i <= 1; i += 2) {
        float z = i * 0.20f;
        glBegin(GL_QUADS);
        glTexCoord2f(0,0); glVertex3f(0.10f, 0, z-0.12f);
        glTexCoord2f(0,1); glVertex3f(0.10f, 0, z+0.12f);
        glTexCoord2f(1,1); glVertex3f(0.34f, 0, z+0.12f);
        glTexCoord2f(1,0); glVertex3f(0.34f, 0, z-0.12f);
        glEnd();
    }
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glPopMatrix();
}

// Яблоко: две красные доли, коричневая плодоножка и зеленый лист.
void apple(bool shadow) {
    glPushMatrix();
    glTranslatef(food.x + 0.5f, 0, food.z + 0.5f);
    if (!shadow) glColor3f(0.95f, 0.08f, 0.06f);
    for (int i = -1; i <= 1; i += 2) {
        glPushMatrix();
        glTranslatef(i * 0.10f, 0.32f, 0);
        glScalef(0.85f, 1.0f, 0.95f);
        glutSolidSphere(0.31, 32, 24);
        glPopMatrix();
    }
    if (!shadow) glColor3f(0.40f, 0.20f, 0.08f);
    block(0, 0.66f, 0, 0.065f, 0.22f, 0.065f);
    if (!shadow) glColor3f(0.15f, 0.65f, 0.12f);
    glPushMatrix();
    glTranslatef(0.12f, 0.73f, 0);
    glRotatef(25, 0, 0, 1);
    glScalef(0.16f, 0.035f, 0.08f);
    glutSolidSphere(1, 24, 16);
    glPopMatrix();
    glPopMatrix();
}

// Одна и та же геометрия используется для объектов и их теней.
void objects(bool shadow) {
    for (size_t i = 0; i < snake.size(); i++) {
        if (!shadow) {
            if (i == 0) glColor3f(0.65f, 0.95f, 0.20f);
            else {
                // Интерполяция цвета от зеленого тела к голубому хвосту.
                float t = float(i - 1) / float(snake.size() - 2);
                glColor3f(0.15f + 0.35f*t, 0.65f + 0.15f*t, 0.20f + 0.75f*t);
            }
        }
        block(snake[i].x + 0.5f, 0.4f, snake[i].z + 0.5f, 0.85f, 0.8f, 0.85f);
    }
    if (!win) {
        apple(shadow);
    }
}

// Параллельная проекция объектов на плоскость пола.
void shadows() {
    // x' = x + 0.55*y; y' = 0.01; z' = z + 0.35*y.
    const float matrix[16] = {
        1, 0, 0, 0,
        0.55f, 0, 0.35f, 0,
        0, 0, 1, 0,
        0, 0.01f, 0, 1
    };
    glDisable(GL_LIGHTING);
    // Ограничиваем тени игровым полем с помощью stencil-буфера.
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_EQUAL, 1, 0xff);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glColor3f(0.22f, 0.23f, 0.25f);
    glPushMatrix();
    glMultMatrixf(matrix);
    objects(true);
    glPopMatrix();
    glDisable(GL_STENCIL_TEST);
    glEnable(GL_LIGHTING);
}

// Отрисовка одного кадра.
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(6, 15, 17, 6, 0, 6, 0, 1, 0);
    // Направление к источнику света, согласованное с матрицей тени.
    const float light[] = {-0.55f, 1, -0.35f, 0};
    glLightfv(GL_LIGHT0, GL_POSITION, light);
    // Помечаем пиксели пола единицей, чтобы тени не выходили за край.
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS, 1, 0xff);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    field();
    glDisable(GL_STENCIL_TEST);
    shadows();
    objects(false);
    eyes();
    drawUI();
    glutSwapBuffers();
}

// Перспектива и изменение размеров окна.
void resize(int w, int h) {
    if (h == 0) h = 1;
    if (w == 0) w = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Сохраняем поле в кадре даже при узком окне.
    double aspect = double(w) / h;
    double half = 0.46;
    if (aspect < 1) half /= aspect;
    glFrustum(-half*aspect, half*aspect, -half, half, 1, 100);
    glMatrixMode(GL_MODELVIEW);
}

