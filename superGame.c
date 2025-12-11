#include <curses.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#define MAX_MASSAGE_LENGTH 100
#define MAX_MAZE_ROW 20
#define MAX_MAZE_COL 20
#define ESC 27

#define PINIX 1
#define PINIY 1
#define EPOSX 18
#define EPOSY 18

void drawTheMaze(WINDOW *win, char maze[MAX_MAZE_ROW][MAX_MAZE_COL], int lenx, int leny);
void UDPLY(int ch);

int main(void){

    // config user local setting
    setlocale(LC_ALL, "");

    // initalize the ncurses.
    /* 
        1. resize terminal
        2. show title screem
        3. press enter to start
    */

    char mesg[][MAX_MASSAGE_LENGTH] = {"THE MAZE","(Press enter to start)"};
    char maze[MAX_MAZE_ROW][MAX_MAZE_COL];

    for (int i=0; i<20; i++){
        for (int j=0; j<20; j++){
            if (i == 0 || j == 0 || i == 19 || j == 19){
                maze[i][j] = '#';
            }
            else maze[i][j] = ' ';
        }
    }
    maze[PINIX][PINIY] = 'o';
    maze[EPOSX][EPOSY] = 'x';


    int ch;
    int row, col;
    int startx, starty, width, height;
    WINDOW *win;
    
    initscr();
    refresh(); 

    keypad(stdscr, TRUE);
    raw();
    //cbreak(); // raw() for passing CTRL-C to terminate the program
    noecho(); // prevent unnescessary echoing while taking user input
    getmaxyx(stdscr, row, col);


    height = 24;
    width = 50;
    starty = (row - height)/2;// > 0 ? (row - height)/2 : row/2;
    startx = (col - width)/2;// > 0 ? (row - width)/2 : row/2;
    
    win = newwin(height, width, starty, startx); 
    
    if(win == NULL){
		endwin(); // Clean up ncurses environment before exiting
		printf("newwin() failed!\n"); // Corrected message for newwin failure
        printf("Please enlarge your terminal size\n");
		exit(1);
	}

    // game play
    /*
        1. press ESC to exit the game
        2. have the ability to restart the game 
        3. print the maze after the game start
        4. move the Player thoughh the corridor by WASD, not pass though the wall
        5. end the game when step on the exit, print a congratulation message.
        0. ask the user to press ESC to go back to the title
    */
    do {
        werase(win);

        mvprintw(row/2, (col-strlen(mesg[0]))/2, "%s", mesg[0]);
        mvprintw(row/2 + 1, (col-strlen(mesg[1]))/2, "%s", mesg[1]);
        wborder(win, '|','|','-','-','/','\\','\\','/');
        
        wrefresh(win);

        ch = getch();

        if (ch == '\n' || ch == KEY_ENTER || ch == 10 || ch == '\r'){
           
            werase(win);
            wborder(win, '|','|','-','-','/','\\','\\','/');
            wrefresh(win);

            // game start
            drawTheMaze(win, maze, MAX_MAZE_COL, MAX_MAZE_ROW);

            while ((ch=getch()) != ESC){
                UDPLY(ch);
            }


        }

    } while (ch != 'q');


    /*end curses mode*/
    endwin();
    printf("\n");

    return 0;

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

void UDPLY(int ch){
    
    int xpos, ypos;
    getyx(stdscr, xpos, ypos);
    switch (ch) {
        case 'w':
            addch(' ');
            move(xpos, ypos);
            mvaddch(xpos-1, ypos, 'o');
            move(xpos-1, ypos);
            break;
        case 'a':
            addch(' ');
            move(xpos, ypos);
            mvaddch(xpos, ypos-1, 'o');
            move(xpos, ypos-1);
            break;
        case 's':
            addch(' ');
            move(xpos, ypos);
            mvaddch(xpos+1, ypos, 'o');
            move(xpos+1, ypos);
            break;
        case 'd':
            addch(' ');
            move(xpos, ypos);
            mvaddch(xpos, ypos+1, 'o');
            move(xpos, ypos+1);
            break;
        default:
            break;
    }
}
