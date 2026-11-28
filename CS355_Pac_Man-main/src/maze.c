// Purpose: Manage the maze layout and Pac-Dots.
// Dyamond is working on the maze layout the the dots to collect
#include <stdio.h>
#include <curses.h>

#define ROWS 9
#define COLS 23

char maze[ROWS][COLS + 1] =
    {
        "_______________________",
        "|...........|.........|",
        "|.________....______..|",
        "|........__...........|",
        "|.___.|.....|.___.....|",
        "|.....................|",
        "|.___|.......|___.....|",
        "|......|......|.......|",
        "_______________________"};

int player_x = 1; // horizontal position of the player
int player_y = 1; // vertical position of the player

void draw_maze()
{
    // use mvaddch to put the player at a specific position on the maze
    clear();

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            mvaddch(i, j, maze[i][j]);
        }
    }

    mvaddch(player_y, player_x, 'P');

    refresh();
}

// will work on player movement and collision detection next DT 11/21~
// seperate file for player movement and collision detection? DT 11/24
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

    if (maze[new_y][new_x] != '_' && maze[new_y][new_x] != '|')
    {
        player_x = new_x;
        player_y = new_y;
    }
}

// test to see if its working DT - move to main evenntually
int main()
{
    initscr(); // initilize terminal in curses mode
    keypad(stdscr, TRUE);
    noecho(); // no typing
    curs_set(0);

    draw_maze();

    int ch;
    while ((ch = getch()) != 'q')
    {
        move_player(ch);
        draw_maze();
    }

    endwin();
    return 0;
}