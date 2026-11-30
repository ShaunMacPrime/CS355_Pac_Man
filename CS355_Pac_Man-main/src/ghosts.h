// Purpose: Declare ghost-related types and functions.
// Shaun is working on the ghosts

#ifndef GHOSTS_H
#define GHOSTS_H

// set the starting positions for the four ghosts
void setup_ghosts(void);

// display the ghosts on the maze
void draw_ghosts(void);

// move the ghosts in random directions
void move_ghosts(void);

// check if a ghost touches Pac-Man
int check_ghost_collision(void);

// check if a ghost is at a specific position
int is_ghost_at(int x, int y);

#endif
