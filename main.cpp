#include <GL/freeglut.h>
#include <cstdlib>
#include <iostream>
#include <cmath>
#include "Scene.h"
#include "Ground.h"
#include "Camera.h"
#include "Snake.h"
#include "Food.h"
#include "Game.h"
#include "Utils.h"
#include "ScoreIO.h"

Snake snake;
Food  food(GAME_RANGE);
int score = 0;

void display();
void reshapeCallback(int w, int h);
void specialKey(int key, int x, int y);
void keyboardFunc(unsigned char key, int x, int y);
void timerCallback(int value);
void globalMouse(int button, int state, int x, int y);
void globalMotion(int x, int y);

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Snake3D");

    initScene();
    initCamera();

    glutDisplayFunc(display);
    glutReshapeFunc(reshapeCallback);
    glutSpecialFunc(specialKey);
    glutKeyboardFunc(keyboardFunc);
    glutMouseFunc(globalMouse);
    glutMotionFunc(globalMotion);

    glutMainLoop();
    return 0;
}

void display() {
    if (gameState == MENU) {
        drawMenu();
        return;
    }
    if (gameState == VICTORY) {
        drawVictory();
        return;
    }
    if (gameState == GAMEOVER) {
        drawGameOver();
        return;
    }
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    applyCameraTransform();
    drawGround();
    drawWalls();
    snake.draw();
    food.draw();
    glutSwapBuffers();
}

void reshapeCallback(int w, int h) {
    reshape(w, h);
}

void specialKey(int key, int x, int y) {
    if (gameState != PLAYING) return;
    switch (key) {
    case GLUT_KEY_UP:    snake.setDirection(0, 0, -1); break;
    case GLUT_KEY_DOWN:  snake.setDirection(0, 0, 1); break;
    case GLUT_KEY_LEFT:  snake.setDirection(-1, 0, 0); break;
    case GLUT_KEY_RIGHT: snake.setDirection(1, 0, 0); break;
    }
}

void keyboardFunc(unsigned char key, int x, int y) {
    if (gameState == MENU && key == '\r') {
        gameState = PLAYING;
        score = 0;
        snake = Snake();
        food = Food(GAME_RANGE);
        glutPostRedisplay();
        glutTimerFunc(TIMER_MS, timerCallback, 0);
    }
}

void timerCallback(int) {
    if (gameState != PLAYING) return;
    snake.move();
    const auto& h = snake.getHead();
    if (std::fabs(h.x) > GAME_RANGE || std::fabs(h.z) > GAME_RANGE) {
        std::cout << "Game Over: hit the wall!\n";
        gameState = GAMEOVER;
        saveScoreToFile(score);
        return;
    }
    if (std::fabs(h.x - food.getPosition().x) < 1.0f &&
        std::fabs(h.z - food.getPosition().z) < 1.0f) {
        snake.grow();
        score++;
        if (score >= WIN_SCORE) {
            std::cout << "You Win! Final Score: " << score << "\n";
            gameState = VICTORY;
            saveVictoryToFile(score);
            return; 
        }
        food.respawn();
        std::cout << "Score: " << score << "\n";
    }
    if (snake.checkSelfCollision()) {
        std::cout << "Game Over: you ran into yourself!\n";
        gameState = GAMEOVER;
        saveScoreToFile(score);
        return;
    }
    glutPostRedisplay();
    glutTimerFunc(TIMER_MS, timerCallback, 0);
}

void globalMouse(int button, int state, int x, int y) {
    if (gameState == MENU) {
        menuMouse(button, state, x, y);
        if (gameState == PLAYING) {
            score = 0;
            snake = Snake();
            food = Food(GAME_RANGE);
            glutTimerFunc(TIMER_MS, timerCallback, 0);
        }
    }
    else if (gameState == PLAYING) {
        cameraMouseButton(button, state, x, y);
    }
}

void globalMotion(int x, int y) {
    if (gameState == PLAYING) {
        cameraMouseMotion(x, y);
    }
}