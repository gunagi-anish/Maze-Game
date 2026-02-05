#include "player.h"
#include "maze.h"
#include <ncurses.h>

int player_x = 1;
int player_y = 1;

void init_player() {
    player_x = 1;
    player_y = 1;
}

void draw_player() {
    attron(COLOR_PAIR(2));
    mvaddch(player_y, player_x, 'P');
    attroff(COLOR_PAIR(2));
}


void move_player(int key) {
    int nx = player_x;
    int ny = player_y;

    if (key == KEY_UP) ny--;
    if (key == KEY_DOWN) ny++;
    if (key == KEY_LEFT) nx--;
    if (key == KEY_RIGHT) nx++;

    if (maze[ny][nx] != '#') {
        player_x = nx;
        player_y = ny;
    }
}

int at_exit() {
    return (player_x == WIDTH-2 && player_y == HEIGHT-2);
}
