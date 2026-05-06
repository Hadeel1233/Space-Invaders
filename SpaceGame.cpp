#include <GL/glut.h>
#include <vector>
#include <string>
#include <sstream>

// --- إعدادات اللعبة ---
bool isGameOver = false;
int score = 0;
int timeLeft = 60; // المؤقت بالثواني
float enemyStep = 0.01f;
float enemyYOffset = 0.0f;
bool movingRight = true;

// دالة لكتابة النصوص على الشاشة
void drawText(std::string text, float x, float y, void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

class Bullet {
public:
    float x, y;
    bool active;
    Bullet(float xP, float yP) : x(xP), y(yP), active(true) {}
    void update() { y += 0.04f; if (y > 1.0f) active = false; }
    void draw() {
        if (!active) return;
        glColor3f(1.0f, 1.0f, 0.0f);
        glRectf(x - 0.01f, y - 0.02f, x + 0.01f, y + 0.02f);
    }
};

class Enemy {
public:
    float x, y, startX;
    bool alive;
    Enemy(float xP, float yP) : x(xP), y(yP), startX(xP), alive(true) {}
    void draw() {
        if (!alive) return;
        glColor3f(0.8f, 0.2f, 0.2f); // أحمر داكن قليلاً
        glPushMatrix();
        glTranslatef(x, y, 0);
        glutSolidCube(0.12);
        glPopMatrix();
    }
};

class Game {
public:
    float shipX = 0.0f;
    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;

    Game() {
        for (float r = 0.8f; r > 0.3f; r -= 0.2f) { // صفوف من الأعداء
            for (float c = -0.7f; c <= 0.7f; c += 0.3f) {
                enemies.push_back(Enemy(c, r));
            }
        }
    }

    void update() {
        if (isGameOver) return;

        // حركة الأعداء
        bool shiftDown = false;
        for (auto &e : enemies) {
            if (!e.alive) continue;
            if (movingRight) e.x += enemyStep; else e.x -= enemyStep;
            if (e.x > 0.9f || e.x < -0.9f) shiftDown = true;
            if (e.y < -0.7f) isGameOver = true; // الخسارة إذا وصلوا للسفينة
        }

        if (shiftDown) {
            movingRight = !movingRight;
            for (auto &e : enemies) e.y -= 0.05f;
        }

        // تحديث الطلقات والتصادم
        for (auto &b : bullets) {
            if (!b.active) continue;
            b.update();
            for (auto &e : enemies) {
                if (e.alive && b.active && (b.x > e.x - 0.06f && b.x < e.x + 0.06f) && (b.y > e.y - 0.06f && b.y < e.y + 0.06f)) {
                    e.alive = false;
                    b.active = false;
                    score += 10;
                }
            }
        }
    }

    void render() {
        if (isGameOver) {
            glClearColor(0.96f, 0.94f, 0.89f, 1.0f); // خلفية بيج هادئة عند النهاية
            glClear(GL_COLOR_BUFFER_BIT);
            glColor3f(0.2f, 0.2f, 0.2f);
            drawText("GAME OVER", -0.15f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24);
            drawText("Score: " + std::to_string(score), -0.1f, -0.15f);
            return;
        }

        // رسم السفينة
        glColor3f(0.0f, 0.6f, 0.0f);
        glBegin(GL_TRIANGLES);
            glVertex2f(shipX - 0.1f, -0.85f);
            glVertex2f(shipX + 0.1f, -0.85f);
            glVertex2f(shipX, -0.7f);
        glEnd();

        for (auto &e : enemies) e.draw();
        for (auto &b : bullets) b.draw();

        // واجهة المستخدم (UI)
        glColor3f(1.0f, 1.0f, 1.0f);
        drawText("Time: " + std::to_string(timeLeft), -0.9f, 0.9f);
        drawText("Score: " + std::to_string(score), 0.7f, 0.9f);
    }
};

Game game;

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    game.render();
    glutSwapBuffers();
}

void timer(int v) {
    game.update();
    glutPostRedisplay();
    glutTimerFunc(20, timer, 0);
}

void clockTimer(int v) {
    if (!isGameOver && timeLeft > 0) {
        timeLeft--;
        if (timeLeft == 0) isGameOver = true;
        glutTimerFunc(1000, clockTimer, 0);
    }
}

void specialKeys(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT && game.shipX > -0.9f) game.shipX -= 0.07f;
    if (key == GLUT_KEY_RIGHT && game.shipX < 0.9f) game.shipX += 0.07f;
}

void keyboard(unsigned char key, int x, int y) {
    if (key == ' ') game.bullets.push_back(Bullet(game.shipX, -0.75f));
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Space Invaders Pro ++C");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(20, timer, 0);
    glutTimerFunc(1000, clockTimer, 0);
    glutMainLoop();
    return 0;
}
