#include <cstdlib>
#include <cstddef>
#include <vector>
#include <deque>

constexpr int N = 12;
struct Cell { int x, z; };
using std::size_t;

std::vector<Cell> snake;
Cell food, dir;
std::deque<Cell> turns;
bool gameOver, win, paused;

// Проверяем, занята ли клетка телом змейки.
bool occupied(Cell p) {
    for (Cell c : snake)
        if (c.x == p.x && c.z == p.z) return true;
    return false;
}

// Выбираем свободную клетку для еды.
void spawnFood() {
    if (snake.size() == N * N) { win = true; return; }
    std::vector<Cell> freeCells;
    for (int z = 0; z < N; z++)
        for (int x = 0; x < N; x++)
            if (!occupied({x, z})) freeCells.push_back({x, z});
    food = freeCells[rand() % freeCells.size()];
}

// Начальное состояние игры.
void restart() {
    snake = {{6, 6}, {5, 6}, {4, 6}};
    dir = {1, 0};
    turns.clear();
    gameOver = win = false;
    paused = true;
    spawnFood();
}

// Один шаг игры: движение, столкновение, рост.
void moveSnake() {
    if (gameOver || win || paused) return;
    if (!turns.empty()) {
        dir = turns.front();
        turns.pop_front();
    }
    Cell head = {snake[0].x + dir.x, snake[0].z + dir.z};
    if (head.x < 0 || head.x >= N || head.z < 0 || head.z >= N) {
        gameOver = true;
        return;
    }
    bool eat = head.x == food.x && head.z == food.z;
    // Если еды нет, хвост освобождает свою клетку на этом шаге.
    size_t count = snake.size() - (eat ? 0 : 1);
    for (size_t i = 0; i < count; i++) {
        if (snake[i].x == head.x && snake[i].z == head.z) {
            gameOver = true;
            return;
        }
    }
    if (!eat) snake.pop_back();
    snake.insert(snake.begin(), head);
    if (eat) spawnFood();
}

// Запоминаем до двух поворотов; применяем один за игровой шаг.
void changeDirection(int x, int z) {
    if (gameOver || win || paused || turns.size() >= 2) return;
    Cell last = turns.empty() ? dir : turns.back();
    if ((x == last.x && z == last.z) ||
        (x == -last.x && z == -last.z)) return;
    turns.push_back({x, z});
}

// Заполняем поле непрерывной змейкой, оставляя одну клетку для яблока.
void testWin() {
    snake.clear();
    for (int z = 0; z < N; z++) {
        for (int i = 0; i < N; i++) {
            int x = z % 2 == 0 ? i : N - 1 - i;
            if (z == 0 && x == 0) continue;
            snake.push_back({x, z});
        }
    }
    food = {0, 0};
    dir = {-1, 0};
    turns.clear();
    gameOver = win = false;
    paused = true;
}
