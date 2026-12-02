// Purpose: Manage ghost positions, movement, and interactions.
// Shaun is working on the four ghosts and their movement
#include <stdio.h>
#include <curses.h>
#include <stdlib.h>
#include "maze.h"
#include "player.h"
#include "game.h"
#include "ghosts.h"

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
        
            // keep trying if the position is a wall or already taken
            } while ((maze[y][x] != '.' && maze[y][x] != ' ') || taken == 1);


            // save the ghost's position
            ghosts[i].x = x;
            ghosts[i].y = y;
        }
    }

// display the four ghosts on the maze
// changed this so ghosts look different during power mode
void draw_ghosts(void)
{
    attron(COLOR_PAIR(3)); // Set color for ghosts

    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        // display lowercase g when power-up is active
        if (is_power_active() == 1)
        {
            mvaddch(ghosts[i].y, ghosts[i].x, 'g');
        }
        else
        {
            // display normal ghosts
            mvaddch(ghosts[i].y, ghosts[i].x, 'G');
        }
    }
    attroff(COLOR_PAIR(3)); // Reset color for ghosts
    refresh();
}

 
 // move the four ghosts in random directions
void move_ghosts(void)
{
    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        int new_x = ghosts[i].x;
        int new_y = ghosts[i].y;

        // generate a random direction from 0 to 3
        int direction = rand() % 4;

        switch (direction)
        {
        case 0:
            new_y--;
            break;
        case 1:
            new_y++;
            break;
        case 2:
            new_x--;
            break;
        case 3:
            new_x++;
            break;
        }

        // check that the ghost stays inside the maze
        if (new_x >= 0 && new_x < COLS &&
            new_y >= 0 && new_y < ROWS)
        {
            
        // check if another ghost is already at the new position
        int taken = 0;

        for (int j = 0; j < NUM_GHOSTS; j++)
        {
            if (j != i && ghosts[j].x == new_x &&
                ghosts[j].y == new_y)
            {
            taken = 1;
            }
    }

// move ghost only if the space is open and not taken
if ((maze[new_y][new_x] == '.' ||
     maze[new_y][new_x] == ' ') && taken == 0)
{
    ghosts[i].x = new_x;
    ghosts[i].y = new_y;
}

        }
    }
}

// give an eaten ghost a new random position
void respawn_ghost(int i)
{
    int x;
    int y;
    int taken;

    do
    {
        x = rand() % (COLS - 2) + 1;
        y = rand() % (ROWS - 2) + 1;

        taken = 0;

        // do not respawn on Pac-Man
        if (x == player_x && y == player_y)
        {
            taken = 1;
        }

        // do not respawn on another ghost
        for (int j = 0; j < NUM_GHOSTS; j++)
        {
            if (j != i && ghosts[j].x == x && ghosts[j].y == y)
            {
                taken = 1;
            }
        }

    } while ((maze[y][x] != '.' && maze[y][x] != ' ') || taken == 1);

    // move the eaten ghost to its new position
    ghosts[i].x = x;
    ghosts[i].y = y;
}
// check if Pac-Man touches a ghost
int check_ghost_collision(void)
{
    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        if (ghosts[i].x == player_x && ghosts[i].y == player_y)
        {
            // Pac-Man eats the ghost during power mode
            if (is_power_active() == 1)
            {
                respawn_ghost(i);
            }
            else
            {
                return 1; // ghost caught Pac-Man
            }
        }
    }

    return 0; // Pac-Man was not caught
}
// check if a ghost is at a specific position
int is_ghost_at(int x, int y)
{
    // check the position of all four ghosts
    for (int i = 0; i < NUM_GHOSTS; i++)
    {
        if (ghosts[i].x == x && ghosts[i].y == y)
        {
            return 1; // ghost is at this position
        }
    }

    return 0; // no ghost at this position
}
