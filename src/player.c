#include "../include/config.h"
#include "../include/maze.h"
#include "../include/player.h"

int energy = MAX_ENERGY;
int freeze = 0;
int location[2] = {WORLDX + PINIX, WORLDY + PINIY};

void resetPLY(){
    energy = MAX_ENERGY;
    freeze = 0;
    location[0] = WORLDX + PINIX;
    location[1] = WORLDY + PINIY;  
}

void movePLY(int xpos, int ypos, int dx, int dy){
    if(energy > 0) energy--;
    if(isExit(xpos, ypos) && !carryKey){
        addch(EXIT);
    }
    else addch(PATH);
    move(xpos, ypos);
    mvaddch(xpos + dx, ypos + dy, PLAYER);
    move(xpos + dx, ypos + dy);
    location[0] = xpos + dx;
    location[1] = ypos + dy;
}


int UDPLY(int ch){

    int endGame = 0;
    
    move(location[0], location[1]);

    int xpos, ypos;
    getyx(stdscr, xpos, ypos);

    isKey(xpos, ypos);

    if(energy == 0) freeze = 1;


    switch (ch) {
        case 'w':
            if(!isCollision(xpos-1, ypos) && !freeze) movePLY(xpos, ypos, -1, 0);
            break;
        case 'a':
            if(!isCollision(xpos, ypos-1) && !freeze) movePLY(xpos, ypos, 0, -1);
            break;
        case 's':
            if(!isCollision(xpos+1, ypos) && !freeze) movePLY(xpos, ypos, 1, 0);
            break;
        case 'd':
            if(!isCollision(xpos, ypos+1) && !freeze) movePLY(xpos, ypos, 0, 1);
            break;
        default:
            break;
    }

    getyx(stdscr, xpos, ypos);

    if(isExit(xpos, ypos) && carryKey) {
        addch(PATH);
        endGame = 1;
    }

    if (freeze) {
        endGame = -1;
    }

    return endGame;
}
