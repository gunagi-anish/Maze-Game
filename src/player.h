#ifndef PLAYER_H
#define PLAYER_H

extern int player_x;
extern int player_y;

void init_player();
void draw_player();
void move_player(int key);
int at_exit();

#endif
