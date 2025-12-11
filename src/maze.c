#include "../include/maze.h"
#include "../include/config.h"

char maze[MAX_MAZE_ROW][MAX_MAZE_COL] = {
    "####################",
    "#o                 #",
    "#                  #",
    "#                  #",
    "#           ########",
    "#                  #",
    "#    ##            #",
    "#    ##            #",
    "#            ##    #",
    "#            ##    #",
    "#                  #",
    "#                  #",
    "#        ##        #",
    "#        ##        #",
    "#                  #",
    "#                  #",
    "#########          #",
    "#                  #",
    "#                 x#",
    "####################"
};

int isCollision(int xpos, int ypos){

    int lx, ly;
    getmaxyx(stdscr, lx,ly);
    int offsetx = (lx - MAX_MAZE_ROW)/2;
    int offsety = (ly - MAX_MAZE_COL)/2;

    if(maze[xpos - offsetx][ypos - offsety] == WALL){
        return 1;
    }

    return 0;
}

int isExit(int xpos, int ypos){

    int lx, ly;
    getmaxyx(stdscr, lx,ly);
    int offsetx = (lx - MAX_MAZE_ROW)/2;
    int offsety = (ly - MAX_MAZE_COL)/2;

    if(maze[xpos - offsetx][ypos - offsety] == EXIT){
        return 1;
    }

    return 0;
}

void iniMaze(){
    /*
    for (int i=0; i < MAX_MAZE_ROW; i++){
        for (int j=0; j < MAX_MAZE_COL; j++){
            if (i == 0 || j == 0 || i == MAX_MAZE_ROW - 1 || j == MAX_MAZE_COL - 1){
                maze[i][j] = '#';
            }
            else maze[i][j] = ' ';
        }
    }
    maze[PINIX][PINIY] = 'o';
    maze[EPOSX][EPOSY] = 'x';
    */
}


void drawTheMaze(WINDOW *win, char maze[MAX_MAZE_ROW][MAX_MAZE_COL], int lenx, int leny){

    int lx, ly;
    getmaxyx(stdscr, lx,ly);
    int offsetx = (lx - lenx)/2;
    int offsety = (ly - leny)/2;

    for (int i=0; i<lenx; i++){
        for (int j = 0; j<leny; j++){
            mvprintw( offsetx + i , offsety + j , "%c", maze[i][j]);
        }
    }

    wrefresh(win);

    move(offsetx + PINIX, offsety+ PINIY);

}