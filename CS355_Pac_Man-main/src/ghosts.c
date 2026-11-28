// Purpose: Manage ghost positions, movement, and interactions.
// Shaun is working on the four ghosts and their movement

#include <stdio.h>
#include <stdlib.h>
#include <curses.h>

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
        // generate a random x and y position
        // 21 and 7 used based upon Dyamond's maze
        ghosts[i].x = rand() % 21 + 1;
        ghosts[i].y = rand() % 7 + 1;
    }
}
