#include <stdio.h>
#include <curses.h>
#include "maze.h"
#include "player.h"
#include "ghosts.h"
#include "game.h"
// Dyamond

int player_x = 1; // horizontal position of the player
int player_y = 1; // vertical position of the player
int score = 0;
int dot_left = 0;

void move_player(int key)
{
    int new_x = player_x;
    int new_y = player_y;

    switch (key)
    {
    case KEY_UP:
        new_y--;
        break;
    case KEY_DOWN:
        new_y++;
        break;
    case KEY_LEFT:
        new_x--;
        break;
    case KEY_RIGHT:
        new_x++;
        break;
    }

    if (new_x < 0 || new_x >= COLS || new_y < 0 || new_y >= ROWS) // extra check for boundry 
    {
        return; 
    }

    if (maze[new_y][new_x] != '_' && maze[new_y][new_x] != '|') // pacman does not walk through walls
    {
        player_x = new_x;
        player_y = new_y;
    }

    if (maze[player_y][player_x] == '.')
    {
        maze[player_y][player_x] = ' ';
        score += 10;
        dot_left--;
    }
}
