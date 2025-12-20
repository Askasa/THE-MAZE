#include "../include/maze.h"
#include "../include/config.h"

int carryKey = 0;

char maze[MAX_MAZE_ROW][MAX_MAZE_COL] = {
    "####################",
    "#o            #    #",
    "#     ##    ###    #",
    "#   ###            #",
    "#         ##########",
    "####    #      #   #",
    "#     ###      #   #",
    "#  #  #    #     ###",
    "#  #  #    #       #",
    "#  #  #########    #",
    "#  #  #       #    #",
    "####  ##   k  # #  #",
    "#  #          # #  #",
    "#      ########   ##",
    "#####   #          #",
    "#       #     #    #",
    "#########   ###    #",
    "#   #   #   #      #",
    "#   #       #     x#",
    "####################"
};

int isCollision(int xpos, int ypos){

    int offsetx = WORLDX + 1;
    int offsety = WORLDY + 1;

    if(maze[xpos - offsetx][ypos - offsety] == WALL){
        return 1;
    }

    return 0;
}

void isKey(int xpos, int ypos){

    int offsetx = WORLDX + 1;
    int offsety = WORLDY + 1;

    if(maze[xpos - offsetx][ypos - offsety] == KEY){
        carryKey = 1;
    }
}

int isExit(int xpos, int ypos){

    int offsetx = WORLDX + 1;
    int offsety = WORLDY + 1;

    if(maze[xpos - offsetx][ypos - offsety] == EXIT){
        return 1;
    }

    return 0;
}

void resetM(){
    carryKey = 0;
    iniMaze();
}

void iniMaze(){
}


void drawTheMaze(WINDOW *win, char maze[MAX_MAZE_ROW][MAX_MAZE_COL], int lenx, int leny){

    int offsetx = WORLDX + 1;
    int offsety = WORLDY + 1;

    for (int i=0; i<lenx; i++){
        for (int j = 0; j<leny; j++){
            mvprintw( offsetx + i , offsety + j , "%c", maze[i][j]);
        }
    }

    wrefresh(win);

    move(offsetx + PINIX, offsety+ PINIY);

}