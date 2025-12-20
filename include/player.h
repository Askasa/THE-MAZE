#ifndef PLAYER_H
#define PLAYER_H

#include "../include/config.h"

extern int energy;
extern int freeze;

int UDPLY(int ch);
void movePLY(int xpos, int ypos, int dx, int dy);
void resetPLY();

#endif