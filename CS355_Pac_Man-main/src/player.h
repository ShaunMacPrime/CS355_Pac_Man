#ifndef PLAYER_H
#define PLAYER_H

extern int player_x; // horizontal position of the player
extern int player_y; // vertical position of the player
extern int score;    // player's score
extern int dot_left; // number of dots left for win condition

void move_player(int key);

#endif
// Dyamond