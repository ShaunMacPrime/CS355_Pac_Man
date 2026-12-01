// Purpose: Declare game-related types and functions.
// Shaun is working on connecting the game functions

#ifndef GAME_H
#define GAME_H

// display the maze, ghosts, and player's score
void draw_game(void);

// set up the game before it starts
void setup_game(void);

// move the player and ghosts and check for collisions
int update_game(int key);


// added this so other files can check if Pac-Man's power-up is active
int is_power_active(void);

#endif
