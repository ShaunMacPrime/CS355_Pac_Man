// Purpose: Manage ghost positions, movement, and interactions.
// Shaun is working on the four ghosts and their movement

#include <stdio.h>
#include <stdlib.h>
#include <curses.h>
#include "maze.h"

#define NUM_GHOSTS 4

// stores the x and y position of each ghost
typedef struct
{
    int x;
    int y;
} Ghost;

// array to store the four ghosts
Ghost ghosts[NUM_GHOSTS];

// set the starting positions for the four ghosts
void setup_ghosts(void)
{
    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        int x;
        int y;
        int taken;

        // keep generating positions until an open space is found
        do
        {
            x = rand() % (COLS - 2) + 1;
            y = rand() % (ROWS - 2) + 1;

            taken = 0;

            // check if the position is where Pac-Man starts
            if (x == player_x && y == player_y)
            {
                taken = 1;
            }

            // check if another ghost is already at this position
            for (int j = 0; j < i; j++)
            {
                if (x == ghosts[j].x && y == ghosts[j].y)
                {
                    taken = 1;
                }
            }
        //  keep trying if the position is a wall or already taken
        } while (maze[y][x] != '.' || taken == 1);

        // save the ghost's position
        ghosts[i].x = x;
        ghosts[i].y = y;
    }
}
 // display the four ghosts on the maze
void draw_ghosts(void)
{
    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        // draw each ghost at its x and y position
        mvaddch(ghosts[i].y, ghosts[i].x, 'G');
    }

    // update the screen
    refresh();
}
