// Purpose: Implement the game loop and overall gameplay logic.
// Shaun is working on connecting the game functions

#include <stdio.h>
#include <stdlib.h>
#include <curses.h>
#include "maze.h"
#include "player.h"
#include "ghosts.h"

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
