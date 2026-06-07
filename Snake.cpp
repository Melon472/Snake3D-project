#include "Snake.h"
#include <GL/freeglut.h>
#include <cmath>

Snake::Snake()
    : dirX(1.0f), dirY(0.0f), dirZ(0.0f), pendingGrowth(0)
{
    body.push_back({ 0.0f, 0.5f, 0.0f });
}

void Snake::move() {
    Segment head = body.front();
    head.x += dirX;
    head.y += dirY;
    head.z += dirZ;
    body.push_front(head);

    if (pendingGrowth > 0) {
        --pendingGrowth;
    }
    else {
        body.pop_back();
    }
}

void Snake::grow() {
    ++pendingGrowth;
}

void Snake::draw() const {
    for (size_t i = 0; i < body.size(); ++i) {
        if (i == 0) glColor3f(1.0f, 0.0f, 0.0f);
        else glColor3f(1.0f, 1.0f, 0.0f);

        glPushMatrix();
        glTranslatef(body[i].x, body[i].y, body[i].z);
        glutSolidCube(1.0f);
        glPopMatrix();
    }
}

bool Snake::checkSelfCollision() const {
    if (body.size() < 5) return false;
    const Segment& head = body.front();
    for (auto it = std::next(body.begin()); it != body.end(); ++it) {
        if (fabs(it->x - head.x) < 0.1f &&
            fabs(it->y - head.y) < 0.1f &&
            fabs(it->z - head.z) < 0.1f) {
            return true;
        }
    }
    return false;
}

void Snake::setDirection(float dx, float dy, float dz) {
    if (std::fabs(dx + dirX) < 1e-5f &&
        std::fabs(dz + dirZ) < 1e-5f) return;
    dirX = dx;
    dirY = dy;
    dirZ = dz;
}

const Segment& Snake::getHead() const {
    return body.front();
}