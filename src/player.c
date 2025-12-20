#include "../include/config.h"
#include "../include/maze.h"
#include "../include/player.h"


void movePLY(int xpos, int ypos, int dx, int dy){
    if(isExit(xpos, ypos) && !carryKey){
        addch(EXIT);
    }
    else addch(PATH);
    move(xpos, ypos);
    mvaddch(xpos + dx, ypos + dy, PLAYER);
    move(xpos + dx, ypos + dy);
}


int UDPLY(int ch){

    int endGame = 0;
    
    int xpos, ypos;
    getyx(stdscr, xpos, ypos);

    isKey(xpos, ypos);

    switch (ch) {
        case 'w':
            if(!isCollision(xpos-1, ypos)) movePLY(xpos, ypos, -1, 0);
            break;
        case 'a':
            if(!isCollision(xpos, ypos-1)) movePLY(xpos, ypos, 0, -1);
            break;
        case 's':
            if(!isCollision(xpos+1, ypos)) movePLY(xpos, ypos, 1, 0);
            break;
        case 'd':
            if(!isCollision(xpos, ypos+1)) movePLY(xpos, ypos, 0, 1);
            break;
        default:
            break;
    }

    getyx(stdscr, xpos, ypos);

    if(isExit(xpos, ypos) && carryKey) {
        addch(PATH);
        endGame = 1;
    }

    return endGame;
}
