#include "Camera.h"
#include <GL/freeglut.h>
#include <cmath>
#include<iostream>

static float camYaw = 45.0f;
static float camPitch = 30.0f;
static float camDistance = 80.0f;
static int   lastX, lastY;
static bool  rotating;

void initCamera() {
    rotating = false;
}

void applyCameraTransform() {
    glLoadIdentity();
    float radYaw = camYaw * (3.14159265f / 180.0f);
    float radPitch = camPitch * (3.14159265f / 180.0f);
    float x = camDistance * cosf(radPitch) * sinf(radYaw);
    float y = camDistance * sinf(radPitch);
    float z = camDistance * cosf(radPitch) * cosf(radYaw);
    gluLookAt(x, y, z, 0, 0, 0, 0, 1, 0);
}

void cameraMouseButton(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        rotating = (state == GLUT_DOWN);
        lastX = x; lastY = y;
    }
    else if (button == 3) {
        camDistance = std::max(10.0f, camDistance - 2.0f);
        glutPostRedisplay();
    }
    else if (button == 4) {
        camDistance = std::min(200.0f, camDistance + 2.0f);
        glutPostRedisplay();
    }
}

void cameraMouseMotion(int x, int y) {
    if (!rotating) return;
    int dx = x - lastX;
    int dy = y - lastY;
    camYaw += dx * 0.5f;
    camPitch -= dy * 0.5f;
    // Ограничиваем наклон камеры вручную
    if (camPitch > 89.0f) camPitch = 89.0f;
    if (camPitch < -5.0f) camPitch = -5.0f;
    lastX = x; lastY = y;
    glutPostRedisplay();
}