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
// stores when Pac-Man's power-up will end
time_t pp_end_time = 0;
// randomly choose positions for the four power pellets
void setup_power_pellets(void)
{
    for (int i = 0; i < NUM_POWER_PELLETS; i++)
    {
        int x;
        int y;
        int taken;

        // keep looking until a valid position is found
        do
        {
            x = rand() % (COLS - 2) + 1;
            y = rand() % (ROWS - 2) + 1;

            taken = 0;

            // do not place a pellet where Pac-Man starts
            if (x == player_x && y == player_y)
            {
                taken = 1;
            }
            
            // do not place a power pellet where a ghost is located
            if (is_ghost_at(x, y) == 1)
            {
            taken = 1;
            }

            // prevent two power pellets from sharing a position
            for (int j = 0; j < i; j++)
            {
                if (x == power_pellets[j].x &&
                    y == power_pellets[j].y)
                {
                    taken = 1;
                }
            }

        } while ((maze[y][x] != '.' &&
                  maze[y][x] != ' ') || taken == 1);

        // save the pellet's position
        power_pellets[i].x = x;
        power_pellets[i].y = y;

        // mark the pellet as available
        power_pellets[i].active = 1;
    }
}
// display the four power pellets that have not been collected
void draw_power_pellets(void)
{
    attron(COLOR_PAIR(4)); // Set color for power pellets
    for (int i = 0; i < NUM_POWER_PELLETS; i++)
    {
        // only display pellets that are still active
        if (power_pellets[i].active == 1)
        {
            // keep Pac-Man visible if he is on a pellet
            if (power_pellets[i].x != player_x || power_pellets[i].y != player_y)
            {
                mvaddch(power_pellets[i].y, power_pellets[i].x, 'O');
            }
        }
    }
    attroff(COLOR_PAIR(4)); // Reset color for power pellets
}


// check if Pac-Man collects a power pellet
// and start his 10-second power-up
void check_power_pellet(void)
{
    for (int i = 0; i < NUM_POWER_PELLETS; i++)
    {
        // check if Pac-Man is on an active power pellet
        if (power_pellets[i].active == 1 &&
            power_pellets[i].x == player_x &&
            power_pellets[i].y == player_y)
        {
            // mark the pellet as collected
            power_pellets[i].active = 0;

            // set the power-up to end after 10 seconds
            pp_end_time = time(NULL) + 10;

            break;
        }
    }
}

// added this function to check if Pac-Man's
// 10-second power-up is still active
int is_power_active(void)
{
    // check if the current time is before the power-up ends
    if (time(NULL) < pp_end_time)
    {
        return 1; // power-up is active
    }

    return 0; // power-up has ended
}

// display the maze, ghosts, and player's score
void draw_game(void)
{
    // draw the maze and Pac-Man
    draw_maze();
    
    // draw the power pellets on the maze
    draw_power_pellets();

    // draw the four ghosts
    draw_ghosts();

     // display score and dots remaining
    attron(COLOR_PAIR(5)); // Set color for score
    mvprintw(ROWS, 0, "Score: %d", score);
    mvprintw(ROWS + 1, 0, "Dots Left: %d", dot_left);
    attroff(COLOR_PAIR(5)); // Reset color for score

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

    
    // set up the power pellets after the ghosts so
    // they do not spawn in the same positions
    setup_power_pellets();
}
// move the player and ghosts and check for collisions
int update_game(int key)
{
    // move player when a key is pressed
    if (key != ERR)
    {
        move_player(key);
    }
    
    // check if Pac-Man collected a power pellet
    check_power_pellet();
   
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
