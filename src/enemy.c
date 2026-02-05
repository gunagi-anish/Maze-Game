#include "enemy.h"
#include "maze.h"
#include "player.h"
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>

typedef struct {
    int y, x;
} Enemy;

static Enemy enemies[MAX_ENEMIES];

void init_enemies() {
    srand(time(NULL));

    for (int i = 0; i < MAX_ENEMIES; i++) {
        int y, x;
        do {
            y = rand() % HEIGHT;
            x = rand() % WIDTH;
        } while (maze[y][x] != ' ');

        enemies[i].y = y;
        enemies[i].x = x;
    }
}

void draw_enemies() {
    attron(COLOR_PAIR(5));
    for (int i = 0; i < MAX_ENEMIES; i++) {
        mvaddch(enemies[i].y, enemies[i].x, 'X');
    }
    attroff(COLOR_PAIR(5));
}

void move_enemies() {
    int dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};

    for (int i = 0; i < MAX_ENEMIES; i++) {
        int r = rand() % 4;
        int ny = enemies[i].y + dirs[r][0];
        int nx = enemies[i].x + dirs[r][1];

        if (ny >= 0 && ny < HEIGHT && nx >= 0 && nx < WIDTH && maze[ny][nx] != '#') {
            enemies[i].y = ny;
            enemies[i].x = nx;
        }
    }
}

int enemy_hit_player() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].x == player_x && enemies[i].y == player_y)
            return 1;
    }
    return 0;
}
