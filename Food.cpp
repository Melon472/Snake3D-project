#include "Food.h"
#include <GL/freeglut.h>
#include <cstdlib>

Food::Food(float range)
    : range(range) {
    respawn();
}

void Food::respawn() {
    pos.x = (rand() / (float)RAND_MAX) * range * 2 - range;
    pos.y = 0.5f;
    pos.z = (rand() / (float)RAND_MAX) * range * 2 - range;
}

void Food::draw() const {
    glPushMatrix();
    glTranslatef(pos.x, pos.y, pos.z);
    glColor3f(1.0f, 0.0f, 0.0f);
    glutSolidSphere(0.5f, 16, 16);
    glPopMatrix();
}

const Segment& Food::getPosition() const {
    return pos;
}