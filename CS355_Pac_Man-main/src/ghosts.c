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

/ set the starting positions for the four ghosts
void setup_ghosts(void)
{
    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        int x;
        int y;

        // keep generating positions until an open space is found
        // Used 21 and 7 based off Dyamond's maze
        do
        {
            x = rand() % 21 + 1;
            y = rand() % 7 + 1;

        } while (maze[y][x] != '.');

        // save the ghost's position
        ghosts[i].x = x;
        ghosts[i].y = y;
    }
}
