#ifndef CONFIG_H
#define CONFIG_H

#include <curses.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#define ESC 27

// window config
#define WORLDX 1
#define WORLDY 1
#define winWidth 50
#define winHeight 24

// maze config
#define MAX_MASSAGE_LENGTH 100
#define MAX_MAZE_ROW 20
#define MAX_MAZE_COL 20
#define WALL '#'
#define EXIT 'x'
#define KEY 'k'
#define PATH ' '
#define PLAYER 'o'

// player config
#define PINIX 2
#define PINIY 2
#define EPOSX 18
#define EPOSY 18
#define KPOSX 10
#define KPOSY 10
#define MAX_ENERGY 100


#endif