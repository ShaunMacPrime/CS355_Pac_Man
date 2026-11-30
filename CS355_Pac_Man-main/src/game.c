// Purpose: Implement the game loop and overall gameplay logic.
// Shaun is working on connecting the game functions

#include <stdio.h>
#include <stdlib.h>
#include <curses.h>
#include <time.h>
#include "maze.h"
#include "player.h"
#include "ghosts.h"
#include "game.h"

// number of power pellets in the maze
#define NUM_POWER_PELLETS 4

// stores each power pellet's position and whether its active or not
typedef struct
{
    int x;
    int y;
    int active;
} PowerPellet;

// array to store the four power pellets
PowerPellet power_pellets[NUM_POWER_PELLETS];

// display the maze, ghosts, and player's score
void draw_game(void)
{
    // draw the maze and Pac-Man
    draw_maze();

    // draw the four ghosts
    draw_ghosts();

    // display score and dots remaining
    mvprintw(ROWS, 0, "Score: %d", score);
    mvprintw(ROWS + 1, 0, "Dots Left: %d", dot_left);

    // update the screen
    refresh();
}
// set up the game before it starts
void setup_game(void)
{
    // start the player at the top left
    player_x = 1;
    player_y = 1;

    // reset the player's score
    score = 0;

    // count how many dots are in the maze
    dot_left = count_dots();

    // initialize random numbers for the ghost
    srand((unsigned int)time(NULL));

    // give the ghosts starting positions
    setup_ghosts();
}

// move the player and ghosts and check for collisions
int update_game(int key)
{
    // move player when a key is pressed
    if (key != ERR)
    {
        move_player(key);
    }

    // check if player moved into a ghost
    if (check_ghost_collision() == 1)
    {
        return 1;
    }

    // check if all the dots have been collected
    if (dot_left == 0)
    {
        return 2; // player wins
    }

    // move the ghosts
    move_ghosts();

    // check if a ghost caught the player
    if (check_ghost_collision() == 1)
    {
        return 1;
    }

    return 0; // game continues
}
