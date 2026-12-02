// Purpose: Manage the maze layout and Pac-Dots.
// Dyamond is working on the maze layout the the dots to collect
#include <stdio.h>
#include <curses.h>
#include "maze.h"
#include "player.h"
#include "ghosts.h"
#include "game.h"

char maze[ROWS][COLS + 1] =
{
        "|____________________________|",
        "| .  . | .  . | .  . | .  .  |",
        "| .  .  .  .  |.  .  .  .  . |",
        "| .  .  .  .   .   .  .  .  .|",
        "|  .  .  .  . | .  .  .  .  .|",
        "|___  .|______|____  |  _____|",
        "|   .  |.  .  .  .  .|  .  . |",
        "| .  . | .  .  .  .  | .  .  |",
        "|.  .  |.  .  .  .  .|  .  . |",
        "| .  . | .   .|  .  .|  .  . |",
        "|____  |  ____|____  | . ____|",
        "| .  .  .  .  |.  .  .  .  . |",
        "|  .  .  .  . | .  .  .  .  .|",
        "|  .  .  .  . | .   .  .  .  |",
        "|.  .  |.  .   .  .  |.  .  .|",
        "|______|___  .  _____|_  ____|",
        "|  .   |.  .  .  .  .|  .  . |",
        "| .  . | .  .  .  .  |.   .  |",
        "|.  .  |.  .  |.  .  |.  .  .|",
        "|  .  .   .  .|  .    .  .  .|",
        "|___  ._______|   ___________|",
        "|  .  .  .  . | .  .  .  .  .|",
        "|  .   .  .  .|  .  .  .  .  |",
        "|.  .  |.  .  |.  .  |.   .  |",
        "|.  .  |.  .  .  .  .|  .  . |",
        "|  ____|   __________| . ____|",
        "| .  . | .   .  .  . | .  .  |",
        "|.  .  |.  .  |.  .  |.  .  .|",
        "|   .   .  .   .  .   .  .  .|",
        "|____________________________|"
};

int count_dots(void) // count dots fro score
{
    int count = 0;
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (maze[i][j] == '.')
            {
                count++;
            }
        }
    }
    return count;
}

void draw_maze()
{
    // use mvaddch to put the player at a specific position on the maze
    clear();

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            mvaddch(i, j, maze[i][j]);
        }
    }

   attron(COLOR_PAIR(1)); // Set color for Pac-Man
    mvaddch(player_y, player_x, 'P');
    attroff(COLOR_PAIR(1)); // Reset color for Pac-Man
    attroff(COLOR_PAIR(2)); // Reset color for maze

    refresh();
}

// will work on player movement and collision detection next DT 11/21~
// seperate file for player movement and collision detection? DT 11/24
// moved to player.c DT 11/27

// test to see if its working DT - move to main evenntually
// int main()
// {
//     initscr(); // initilize terminal in curses mode
//     keypad(stdscr, TRUE);
//     noecho(); // no typing
//     curs_set(0);

//     draw_maze();

//     int ch;
//     while ((ch = getch()) != 'q')
//     {
//         move_player(ch);
//         draw_maze();
//     }

//     endwin();
//     return 0;
// }
