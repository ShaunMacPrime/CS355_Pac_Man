// Purpose: Manage the maze layout and Pac-Dots.
// Dyamond is working on the maze layout the the dots to collect
#include <stdio.h>
#include <ncurses.h>

#define ROWS 9
#define COLS 23

char maze[ROWS][COLS + 1] =
    {
        "_______________________",
        "|...........|.........|",
        "|.________....______..|",
        "|........__...........|",
        "|.___.|.....|.___.....|",
        "|.....................|",
        "|.___|.......|___.....|",
        "|......|......|.......|",
        "_______________________"};

int player_x = 1; // horizontal position of the player
int player_y = 1; // vertical position of the player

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

    mvaddch(player_y, player_x, 'P');

    refresh();
}

// will work on player movement and collision detection next DT 11/12~