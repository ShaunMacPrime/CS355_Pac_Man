// Purpose: Provide the entry point for the Pac-Man game.
#include <stdio.h>
#include <curses.h>
#include "maze.h"
#include "player.h"

int main()
{

    initscr(); // initilize terminal in curses mode
    keypad(stdscr, TRUE);
    noecho(); // no typing
    curs_set(0);

    dot_left = count_dots(); // for win condition

    draw_maze();

    int ch;
    while (1) // Dyamond
    {
        draw_maze();

        mvprintw(ROWS, 0, "Score: %d", score);
        mvprintw(ROWS, 20, "Dots Left: %d", dot_left);

        ch = getch();

        if (ch == 'q')
        {
            break;
        }

        move_player(ch);

        if (dot_left == 0)
        {
            mvprintw(ROWS, 0, "Score: %d", score);
            mvprintw(ROWS + 1, 0, "You win! Press "
                                  "q"
                                  " to exit.");
            refresh();
            getch();
            break;
        }
    }

    endwin();
    return 0;
}