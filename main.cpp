#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <ctime>
#include <algorithm>

using namespace std;

// --- VECTOR FONT SYSTEM ---
void drawLine(float x1, float y1, float x2, float y2, float thick) {
    float dx = x2 - x1, dy = y2 - y1;
    float len = sqrt(dx * dx + dy * dy);
    if (len == 0) return;
    float ux = (dx / len) * (thick / 2.0f), uy = (dy / len) * (thick / 2.0f);
    glBegin(GL_QUADS);
    glVertex2f(x1 - uy, y1 + ux); glVertex2f(x2 - uy, y2 + ux);
    glVertex2f(x2 + uy, y2 - ux); glVertex2f(x1 + uy, y1 - ux);
    glEnd();
}

void drawLetter(char c, float x, float y, float s) {
    float w = 20.0f * s, h = 30.0f * s, t = 4.0f * s;
    float m = h / 2.0f, mw = w / 2.0f;
    c = toupper(c);
    if (c == 'A') { drawLine(x, y, x + mw, y + h, t); drawLine(x + w, y, x + mw, y + h, t); drawLine(x + mw/2, y + m, x + w - mw/2, y + m, t); }
    else if (c == 'B') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x, y + m, x + w, y + m, t); drawLine(x, y, x + w, y, t); drawLine(x + w, y, x + w, y + h, t); }
    else if (c == 'C') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x, y, x + w, y, t); }
    else if (c == 'D') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w * 0.7f, y + h, t); drawLine(x + w * 0.7f, y + h, x + w, y + m, t); drawLine(x + w, y + m, x + w * 0.7f, y, t); drawLine(x, y, x + w * 0.7f, y, t); }
    else if (c == 'E') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x, y + m, x + w * 0.7f, y + m, t); drawLine(x, y, x + w, y, t); }
    else if (c == 'F') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x, y + m, x + w * 0.7f, y + m, t); }
    else if (c == 'G') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x, y, x + w, y, t); drawLine(x + w, y, x + w, y + m, t); drawLine(x + mw, y + m, x + w, y + m, t); }
    else if (c == 'H') { drawLine(x, y, x, y + h, t); drawLine(x + w, y, x + w, y + h, t); drawLine(x, y + m, x + w, y + m, t); }
    else if (c == 'I') { drawLine(x + mw, y, x + mw, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x, y, x + w, y, t); }
    else if (c == 'J') { drawLine(x + w, y, x + w, y + h, t); drawLine(x, y, x + w, y, t); drawLine(x, y, x, y + m, t); }
    else if (c == 'K') { drawLine(x, y, x, y + h, t); drawLine(x, y + m, x + w, y + h, t); drawLine(x, y + m, x + w, y, t); }
    else if (c == 'L') { drawLine(x, y, x, y + h, t); drawLine(x, y, x + w, y, t); }
    else if (c == 'M') { drawLine(x, y, x, y + h, t); drawLine(x + w, y, x + w, y + h, t); drawLine(x, y + h, x + mw, y + m, t); drawLine(x + w, y + h, x + mw, y + m, t); }
    else if (c == 'N') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w, y, t); drawLine(x + w, y, x + w, y + h, t); }
    else if (c == 'O') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x + w, y, x + w, y + h, t); drawLine(x, y, x + w, y, t); }
    else if (c == 'P') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x + w, y + h, x + w, y + m, t); drawLine(x, y + m, x + w, y + m, t); }
    else if (c == 'Q') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x + w, y, x + w, y + h, t); drawLine(x, y, x + w, y, t); drawLine(x + mw, y + m, x + w, y - s*5, t); }
    else if (c == 'R') { drawLine(x, y, x, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x + w, y + h, x + w, y + m, t); drawLine(x, y + m, x + w, y + m, t); drawLine(x + mw, y + m, x + w, y, t); }
    else if (c == 'S') { drawLine(x, y + h, x + w, y + h, t); drawLine(x, y + h, x, y + m, t); drawLine(x, y + m, x + w, y + m, t); drawLine(x + w, y + m, x + w, y, t); drawLine(x, y, x + w, y, t); }
    else if (c == 'T') { drawLine(x, y + h, x + w, y + h, t); drawLine(x + mw, y, x + mw, y + h, t); }
    else if (c == 'U') { drawLine(x, y, x, y + h, t); drawLine(x + w, y, x + w, y + h, t); drawLine(x, y, x + w, y, t); }
    else if (c == 'V') { drawLine(x, y + h, x + mw, y, t); drawLine(x + w, y + h, x + mw, y, t); }
    else if (c == 'W') { drawLine(x, y, x, y + h, t); drawLine(x + w, y, x + w, y + h, t); drawLine(x, y, x + mw, y + m, t); drawLine(x + w, y, x + mw, y + m, t); }
    else if (c == 'X') { drawLine(x, y, x + w, y + h, t); drawLine(x + w, y, x, y + h, t); }
    else if (c == 'Y') { drawLine(x, y + h, x + mw, y + m, t); drawLine(x + w, y + h, x + mw, y + m, t); drawLine(x + mw, y, x + mw, y + m, t); }
    else if (c == 'Z') { drawLine(x, y + h, x + w, y + h, t); drawLine(x + w, y + h, x, y, t); drawLine(x, y, x + w, y, t); }
    else if (isdigit(c)) {
        if (c == '0') { drawLine(x, y, x + w, y, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x, y, x, y + h, t); drawLine(x + w, y, x + w, y + h, t); }
        else if (c == '1') { drawLine(x + w, y, x + w, y + h, t); }
        else if (c == '2') { drawLine(x, y + h, x + w, y + h, t); drawLine(x + w, y + m, x + w, y + h, t); drawLine(x, y + m, x + w, y + m, t); drawLine(x, y, x, y + m, t); drawLine(x, y, x + w, y, t); }
        else if (c == '3') { drawLine(x, y + h, x + w, y + h, t); drawLine(x + w, y, x + w, y + h, t); drawLine(x, y + m, x + w, y + m, t); drawLine(x, y, x + w, y, t); }
        else if (c == '4') { drawLine(x, y + m, x, y + h, t); drawLine(x + w, y, x + w, y + h, t); drawLine(x, y + m, x + w, y + m, t); }
        else if (c == '5') { drawLine(x, y + h, x + w, y + h, t); drawLine(x, y + m, x, y + h, t); drawLine(x, y + m, x + w, y + m, t); drawLine(x + w, y, x + w, y + m, t); drawLine(x, y, x + w, y, t); }
        else if (c == '6') { drawLine(x, y, x, y + h, t); drawLine(x, y, x + w, y, t); drawLine(x + w, y, x + w, y + m, t); drawLine(x, y + m, x + w, y + m, t); drawLine(x, y + h, x + w, y + h, t); }
        else if (c == '7') { drawLine(x, y + h, x + w, y + h, t); drawLine(x + w, y, x + w, y + h, t); }
        else if (c == '8') { drawLine(x, y, x + w, y, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x, y, x, y + h, t); drawLine(x + w, y, x + w, y + h, t); drawLine(x, y + m, x + w, y + m, t); }
        else if (c == '9') { drawLine(x, y + m, x, y + h, t); drawLine(x, y + h, x + w, y + h, t); drawLine(x + w, y, x + w, y + h, t); drawLine(x, y + m, x + w, y + m, t); }
    }
}


void renderString(string text, float x, float y, float size, float r, float g, float b) {
    glColor3f(r, g, b);
    for (char c : text) {
        if (c == ' ') { x += 25 * size; continue; }
        drawLetter(c, x, y, size);
        x += 32 * size;
    }
}

// --- GAME OBJECTS & STATE ---
struct Player { float x, y, health; int kills; float lastDx, lastDy; };
struct Zombie { float x, y, speed; };
struct Bullet { float x, y, dx, dy; };
struct HealthPack { float x, y, dx, dy; bool active; };

Player player = {400, 300, 100, 0, 0, -1};
vector<Zombie> zombies;
vector<Bullet> bullets;
HealthPack hpPack = {0, 0, 0, 0, false};

float lastShootTime = 0, lastFrame = 0, gameStartTime = 0, lastHpSpawnTime = 0;
bool gameStarted = false, menuMode = false, gameOver = false, continuousMode = false;
int currentLevel = 1;

// Helper to draw a filled heart shape
void drawHeart(float cx, float cy, float scale) {
    glBegin(GL_POLYGON);
    for (float t = 0; t < 2 * 3.14159f; t += 0.2f) {
        float x = 16 * pow(sin(t), 3);
        float y = 13 * cos(t) - 5 * cos(2 * t) - 2 * cos(3 * t) - cos(4 * t);
        glVertex2f(cx + x * scale, cy + y * scale);
    }
    glEnd();
}

void drawCircle(float cx, float cy, float r, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float angle = i * 2.0f * 3.14159f / segments;
        glVertex2f(cx + cos(angle) * r, cy + sin(angle) * r);
    }
    glEnd();
}


// NEW: Draws a human figure holding a gun pointing in direction (gdx, gdy)
void drawHumanPlayer(float px, float py, float gdx, float gdy) {
    glColor3f(0.1f, 0.5f, 1.0f);
    drawCircle(px, py + 15.0f, 7.0f, 20);
    glRectf(px - 4.0f, py - 6.0f, px + 4.0f, py + 6.0f);
    glRectf(px - 5.0f, py - 18.0f, px - 1.0f, py - 6.0f);
    glRectf(px + 1.0f, py - 18.0f, px + 5.0f, py - 6.0f);
    glColor3f(0.0f, 0.4f, 0.9f);
    float armLen = 14.0f, handX = px + gdx * armLen, handY = py + gdy * armLen;
    drawLine(px, py + 2.0f, handX, handY + 2.0f, 3.0f);
    glColor3f(0.2f, 0.2f, 0.2f);
    drawLine(handX, handY + 2.0f, handX + gdx * 8.0f, handY + 2.0f + gdy * 8.0f, 4.0f);
}

void spawnHealthPack() {
    int side = rand() % 4; // 0:Left, 1:Right, 2:Top, 3:Bottom
    float speed = 150.0f;
    if (side == 0) hpPack = {-50, (float)(rand()%600), speed, 0, true};
    else if (side == 1) hpPack = {850, (float)(rand()%600), -speed, 0, true};
    else if (side == 2) hpPack = {(float)(rand()%800), 650, 0, -speed, true};
    else hpPack = {(float)(rand()%800), -50, 0, speed, true};
}

void spawnZombie() {
    float angle = (rand() % 360) * 3.14159f / 180.0f;
    float zs = (currentLevel == 1) ? 100.0f : (currentLevel == 2 ? 170.0f : 260.0f);
    zombies.push_back({ 400 + cos(angle) * 480.0f, 300 + sin(angle) * 480.0f, zs + (rand() % 30) });
}

void updateLevelSettings() {
    int targetZombies = (currentLevel == 1) ? 5 : (currentLevel == 2 ? 8 : 15);
    while(zombies.size() < targetZombies) spawnZombie();
    while(zombies.size() > targetZombies) zombies.pop_back();
    for(auto &z : zombies) z.speed = (currentLevel == 1) ? 100.0f : (currentLevel == 2 ? 170.0f : 260.0f);
}

void resetGame(int level, bool continuous) {
    player = {400, 300, 100, 0, 0, -1};
    zombies.clear(); bullets.clear();
    hpPack.active = false; lastHpSpawnTime = (float)glfwGetTime();
    currentLevel = level; continuousMode = continuous;
    gameStartTime = (float)glfwGetTime();
    updateLevelSettings();
    gameOver = false; menuMode = false; gameStarted = true;
}

int main() {
    srand(time(0));
    if (!glfwInit()) return -1;
    GLFWwindow* window = glfwCreateWindow(800, 600, "LAST STAND", NULL, NULL);
    glfwMakeContextCurrent(window); glewInit();

    while (!glfwWindowShouldClose(window)) {
        float time = (float)glfwGetTime();
        float dt = time - lastFrame; lastFrame = time;
        int w, h; glfwGetFramebufferSize(window, &w, &h); glViewport(0, 0, w, h);
        glClearColor(0.01f, 0.01f, 0.04f, 1.0f); glClear(GL_COLOR_BUFFER_BIT);
        glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(0, 800, 0, 600, -1, 1);
        glMatrixMode(GL_MODELVIEW); glLoadIdentity();

        if (!gameStarted) {
            renderString("LAST STAND", 220, 350, 1.8f, 1.0f, 0.2f, 0.2f);
            renderString("PRESS ENTER", 280, 280, 0.6f, 1, 1, 1);
            if (glfwGetKey(window, GLFW_KEY_ENTER)) menuMode = true, gameStarted = true;
        } else if (menuMode) {
             renderString("SELECT LEVEL", 240, 480, 1.1f, 0, 0.8f, 1);
            renderString("PRESS 1 FOR LEVEL 1", 280, 400, 0.6f, 1, 1, 1);
            renderString("PRESS 2 FOR LEVEL 2", 280, 350, 0.6f, 1, 1, 1);
            renderString("PRESS 3 FOR LEVEL 3", 280, 300, 0.6f, 1, 1, 1);
            renderString("PRESS C FOR CONTINUOUS LEVEL", 250, 250, 0.5f, 1, 1, 0);
            renderString("PRESS E FOR EXIT GAME", 280, 180, 0.6f, 1, 0.3f, 0.3f);
            
            if (glfwGetKey(window, GLFW_KEY_1)) resetGame(1, false);
            if (glfwGetKey(window, GLFW_KEY_2)) resetGame(2, false);
            if (glfwGetKey(window, GLFW_KEY_3)) resetGame(3, false);
            if (glfwGetKey(window, GLFW_KEY_C)) resetGame(1, true);
            if (glfwGetKey(window, GLFW_KEY_E) || glfwGetKey(window, GLFW_KEY_ESCAPE)) break;
        } else if (gameOver) {
            renderString("GAME OVER", 270, 350, 1.5f, 1, 0, 0);
            renderString("KILLS " + to_string(player.kills), 340, 300, 0.8f, 1, 1, 1);
            renderString("PRESS M FOR MENU", 260, 240, 0.5f, 0.6f, 0.6f, 0.6f);
            if (glfwGetKey(window, GLFW_KEY_M)) menuMode = true;
        } else {
            if (continuousMode) {
                float elapsed = time - gameStartTime;
                int cycle = ((int)elapsed / 60) % 3;
                if (cycle + 1 != currentLevel) { currentLevel = cycle + 1; updateLevelSettings(); }
            }

            // Spawn Heart Pack every 30 seconds
            if (time - lastHpSpawnTime >= 30.0f) {
                spawnHealthPack();
                lastHpSpawnTime = time;
            }

            float pSpeed = 330.0f * dt;
            if (glfwGetKey(window, GLFW_KEY_UP)) { player.y += pSpeed; player.lastDy = 1; player.lastDx = 0; }
            if (glfwGetKey(window, GLFW_KEY_DOWN)) { player.y -= pSpeed; player.lastDy = -1; player.lastDx = 0; }
            if (glfwGetKey(window, GLFW_KEY_LEFT)) { player.x -= pSpeed; player.lastDx = -1; player.lastDy = 0; }
            if (glfwGetKey(window, GLFW_KEY_RIGHT)) { player.x += pSpeed; player.lastDx = 1; player.lastDy = 0; }
            
            player.x = max(15.0f, min(785.0f, player.x));
            player.y = max(20.0f, min(580.0f, player.y));

            if (glfwGetKey(window, GLFW_KEY_SPACE) && time - lastShootTime > 0.16f) {
                bullets.push_back({player.x, player.y + 2.0f, player.lastDx, player.lastDy});
                lastShootTime = time;
            }

            // Health Pack Logic (Recover 30 HP, max 100)
            if (hpPack.active) {
                hpPack.x += hpPack.dx * dt; hpPack.y += hpPack.dy * dt;
                float pulse = 0.8f + sin(time * 5.0f) * 0.1f; // Pulsing effect
                glColor3f(1.0f, 0.2f, 0.3f); drawHeart(hpPack.x, hpPack.y, pulse);
                
                float dx = player.x - hpPack.x, dy = player.y - hpPack.y;
                if (sqrt(dx*dx + dy*dy) < 30) {
                    player.health = min(100.0f, player.health + 30.0f);
                    hpPack.active = false;
                }
                if (hpPack.x < -100 || hpPack.x > 900 || hpPack.y < -100 || hpPack.y > 700) hpPack.active = false;
            }

            drawHumanPlayer(player.x, player.y, player.lastDx, player.lastDy);

            for (auto &z : zombies) {
                float dx = player.x - z.x, dy = player.y - z.y; float d = sqrt(dx*dx + dy*dy);
                z.x += (dx/d) * z.speed * dt; z.y += (dy/d) * z.speed * dt;
                glColor3f(1, 0.1f, 0.1f); glRectf(z.x-11, z.y-11, z.x+11, z.y+11);
                if (d < 22) player.health -= 70.0f * dt;
            }

            for (auto it = bullets.begin(); it != bullets.end(); ) {
                it->x += it->dx * 800 * dt; it->y += it->dy * 800 * dt; bool hit = false;
                for (auto &z : zombies) {
                    if (abs(it->x-z.x)<20 && abs(it->y-z.y)<20) { 
                        float angle = (rand()%360)*3.14f/180.0f;
                        z.x = 400 + cos(angle)*500; z.y = 300 + sin(angle)*500;
                        player.kills++; hit=true; break; 
                    }
                }
                if (hit || it->x<0 || it->x>800 || it->y<0 || it->y>600) it = bullets.erase(it);
                else { glColor3f(1, 1, 0); glRectf(it->x-4, it->y-4, it->x+4, it->y+4); ++it; }
            }
            if (player.health <= 0) gameOver = true;

            renderString("LEVEL " + to_string(currentLevel), 20, 560, 0.6f, 0, 1, 0);
            renderString("HP " + to_string((int)max(0.0f, player.health)), 20, 480, 0.5f, 1, 1, 1);
            renderString("KILLS " + to_string(player.kills), 20, 450, 0.5f, 1, 1, 1);
        }
        glfwSwapBuffers(window); glfwPollEvents();
    }
    glfwTerminate(); return 0;
}