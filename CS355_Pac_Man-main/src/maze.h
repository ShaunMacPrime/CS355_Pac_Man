// Purpose: Declare maze-related types and functions.
#ifndef MAZE_H
#define MAZE_H

#define ROWS 30
#define COLS 30

extern char maze[ROWS][COLS + 1];

void draw_maze(void);
int count_dots(void);

#endif
// Dyamond
