#ifndef MAZE_H
#define MAZE_H

#include "../include/config.h"

extern char maze[MAX_MAZE_ROW][MAX_MAZE_COL];
extern int carryKey; 

void resetM();
void drawTheMaze(WINDOW *win, char maze[MAX_MAZE_ROW][MAX_MAZE_COL], int lenx, int leny);
int isCollision(int xpos, int ypos);
int isExit(int xpos, int ypos);
void isKey(int xpos, int ypos);
void iniMaze();

#endif