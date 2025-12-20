#include "../include/config.h"
#include "../include/maze.h"
#include "../include/player.h"

int main(void){

    // config user local setting
    setlocale(LC_ALL, "");

    // initalize the ncurses.
    /* 
        1. resize terminal
        2. show title screem
        3. press enter to start
    */

    char mesg[][MAX_MASSAGE_LENGTH] = {
        "THE MAZE",
        "(Press ENTER to start)",
        "Congratulation !!!",
        "(Press ESC back to the main page)"
    
    };
    int winwin;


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

            winwin = 0;

            while ((ch=getch()) != ESC){

                winwin = UDPLY(ch);
                if(winwin) break;
 
            }

            if(winwin){


                werase(win);
                wborder(win, '|','|','-','-','/','\\','\\','/');
                wrefresh(win);


                mvprintw(row/2, (col-strlen(mesg[2]))/2, "%s", mesg[2]);
                mvprintw(row/2 + 1, (col-strlen(mesg[3]))/2, "%s", mesg[3]);

                while ((ch=getch()) != ESC);

            }

        }

    } while (ch != 'q');


    /*end curses mode*/
    endwin();
    printf("\n");

    return 0;

}
