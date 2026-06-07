#pragma once
#ifndef GAME_H
#define GAME_H

#include "Utils.h"
#include <GL/freeglut.h>

enum GameState { MENU, PLAYING, VICTORY,GAMEOVER };
extern GameState gameState;
void drawMenu();
void drawGameOver();
void drawVictory();
void menuMouse(int button, int state, int x, int y);
int bitmapStringWidth(void* font, const char* str);

#endif // GAME_H
