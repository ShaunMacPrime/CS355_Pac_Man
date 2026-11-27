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
