// Purpose: Provide the entry point for the Pac-Man game.
#include <stdio.h>
#include <curses.h>
#include "maze.h"
#include "player.h"
#include "game.h"
#include "ghosts.h"


int main()
{

    initscr(); // initilize terminal in curses mode
    keypad(stdscr, TRUE);
    noecho(); // no typing
    curs_set(0);
// COLOR!
    if (has_colors())
    {
        start_color();

        init_pair(1, COLOR_YELLOW, COLOR_BLACK); //pacman
        init_pair(2, COLOR_BLUE, COLOR_BLACK); //border
        init_pair(3, COLOR_RED, COLOR_BLACK); //ghost
        init_pair(4, COLOR_MAGENTA, COLOR_BLACK); // power up
        init_pair(5, COLOR_CYAN, COLOR_BLACK); //score
    }
    // allows ghosts to move even when Pac-Man is not moving
    timeout(200);

    // changed this to setup_game() because it already sets up the
    // player, score, dots, and ghosts all in one function
    setup_game();

    // dot_left = count_dots(); // for win condition

    // draw_maze();

    int ch;
    while (1) // Dyamond
    {

        // changed this to draw_game() because it already draws the maze,
        // player, ghosts, score, and dots left in one function
        draw_game();

        // draw_maze();

        // mvprintw(ROWS, 0, "Score: %d", score);
        // mvprintw(ROWS, 20, "Dots Left: %d", dot_left);

        ch = getch();

        if (ch == 'q')
        {
            break;
        }
        
        int result;

        // press w to demonstrate the win screen
        if (ch == 'w')
        {
            dot_left = 0;
            result = 2;
    }
    else
    {
    // update the game once so the player and ghosts move normally
    result = update_game(ch);
    }

    
        // check if a ghost caught Pac-Man
        if (result == 1)
        {
            draw_game();
            mvprintw(ROWS + 2, 0, "Game Over! Press "
                                  "q"
                                  " to exit.");
            refresh();

            // wait for the player to press q
            timeout(-1);
            while (getch() != 'q')
            {
            }
            break;
        }

        // check if Pac-Man collected all the dots
        if (result == 2)
        {
            draw_game();
            mvprintw(ROWS + 2, 0, "You win! Press "
                                  "q"
                                  " to exit.");
            refresh();

            // wait for the player to press q
            timeout(-1);
            while (getch() != 'q')
            {
            }
            break;
        }
    }
    endwin();
    return 0;
}
