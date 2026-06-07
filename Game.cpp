#include "Game.h"
#include <iostream>

GameState gameState = MENU;

int bitmapStringWidth(void* font, const char* str) {
    int w = 0;
    while (*str) w += glutBitmapWidth(font, *str++);
    return w;
}

void drawMenu() {
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix(); glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix(); glLoadIdentity();

    glColor3f(0.0f, 0.0f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(WINDOW_WIDTH, 0);
    glVertex2f(WINDOW_WIDTH, WINDOW_HEIGHT);
    glVertex2f(0, WINDOW_HEIGHT);
    glEnd();

    const int bw = 200, bh = 50;
    int bx = (WINDOW_WIDTH - bw) / 2;
    int by = (WINDOW_HEIGHT - bh) / 2;
    glColor3f(0.2f, 0.6f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(bx, by);
    glVertex2f(bx + bw, by);
    glVertex2f(bx + bw, by + bh);
    glVertex2f(bx, by + bh);
    glEnd();

    const char* text = "Play";
    glColor3f(1, 1, 1);
    void* font = GLUT_BITMAP_HELVETICA_18;
    int tw = bitmapStringWidth(font, text);
    glRasterPos2i(bx + (bw - tw) / 2, by + (bh + 18) / 3);
    for (const char* c = text; *c; ++c)
        glutBitmapCharacter(font, *c);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);

    glutSwapBuffers();
}

void menuMouse(int button, int state, int x, int y) {
    if (gameState != MENU || button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
        return;
    }
    const int bw = 200, bh = 50;
    int bx = (WINDOW_WIDTH - bw) / 2;
    int by = (WINDOW_HEIGHT - bh) / 2;
    int iy = WINDOW_HEIGHT - y;
    if (x >= bx && x <= bx + bw && iy >= by && iy <= by + bh) {
        gameState = PLAYING;
        glutPostRedisplay();
    }
}

void drawGameOver() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix(); glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix(); glLoadIdentity();

    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(WINDOW_WIDTH, 0);
    glVertex2f(WINDOW_WIDTH, WINDOW_HEIGHT);
    glVertex2f(0, WINDOW_HEIGHT);
    glEnd();

    const char* overTxt = "Game Over";
    glColor3f(1.0f, 0.0f, 0.0f);
    void* font1 = GLUT_BITMAP_TIMES_ROMAN_24;
    int w1 = bitmapStringWidth(font1, overTxt);
    glRasterPos2i((WINDOW_WIDTH - w1) / 2, WINDOW_HEIGHT / 2 + 20);
    for (const char* c = overTxt; *c; ++c)
        glutBitmapCharacter(font1, *c);

    extern int score;
    char buf[64];
    std::snprintf(buf, sizeof(buf), "Your score: %d", score);
    glColor3f(1.0f, 1.0f, 1.0f);
    void* font2 = GLUT_BITMAP_HELVETICA_18;
    int w2 = bitmapStringWidth(font2, buf);
    glRasterPos2i((WINDOW_WIDTH - w2) / 2, WINDOW_HEIGHT / 2 - 20);
    for (const char* c = buf; *c; ++c)
        glutBitmapCharacter(font2, *c);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);

    glutSwapBuffers();
}

void drawVictory() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();  glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();  glLoadIdentity();

    glColor4f(0.0f, 0.0f, 0.2f, 0.7f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(WINDOW_WIDTH, 0);
    glVertex2f(WINDOW_WIDTH, WINDOW_HEIGHT);
    glVertex2f(0, WINDOW_HEIGHT);
    glEnd();

    const char* winTxt = "You Win!";
    glColor3f(1.0f, 1.0f, 0.0f);
    void* font1 = GLUT_BITMAP_TIMES_ROMAN_24;
    int w1 = bitmapStringWidth(font1, winTxt);
    glRasterPos2i((WINDOW_WIDTH - w1) / 2, WINDOW_HEIGHT / 2 + 30);
    for (const char* c = winTxt; *c; ++c) {
        glutBitmapCharacter(font1, *c);
    }

    extern int score;
    char buf[64];
    std::snprintf(buf, sizeof(buf), "Your score: %d", score);
    glColor3f(1.0f, 1.0f, 1.0f);
    void* font2 = GLUT_BITMAP_HELVETICA_18;
    int w2 = bitmapStringWidth(font2, buf);
    glRasterPos2i((WINDOW_WIDTH - w2) / 2, WINDOW_HEIGHT / 2 - 10);
    for (const char* c = buf; *c; ++c) {
        glutBitmapCharacter(font2, *c);
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);

    glutSwapBuffers();
}