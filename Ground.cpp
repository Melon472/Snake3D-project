#include "Ground.h"
#include <GL/freeglut.h>
#include "Utils.h"

void drawGround() {
    const float size = GAME_RANGE;
    glColor3f(0.0f, 0.6f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(-size, 0.0f, -size);
    glVertex3f(size, 0.0f, -size);
    glVertex3f(size, 0.0f, size);
    glVertex3f(-size, 0.0f, size);
    glEnd();
}

void drawWalls() {
    const float s = GAME_RANGE;
    const float h = 2.0f;

    glColor3f(0.55f, 0.27f, 0.07f);

    glBegin(GL_QUADS);

    glVertex3f(s, 0, s);  glVertex3f(s, h, s);
    glVertex3f(s, h, -s);  glVertex3f(s, 0, -s);

    glVertex3f(-s, 0, -s);  glVertex3f(-s, h, -s);
    glVertex3f(-s, h, s);  glVertex3f(-s, 0, s);

    glVertex3f(-s, 0, s);  glVertex3f(-s, h, s);
    glVertex3f(s, h, s);  glVertex3f(s, 0, s);

    glVertex3f(s, 0, -s);  glVertex3f(s, h, -s);
    glVertex3f(-s, h, -s);  glVertex3f(-s, 0, -s);
    glEnd();
}