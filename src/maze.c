#include "maze.h"
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>

char maze[HEIGHT][WIDTH];

static int visited[HEIGHT][WIDTH];

static void shuffle(int dirs[4][2]) {
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int tmp0 = dirs[i][0];
        int tmp1 = dirs[i][1];
        dirs[i][0] = dirs[r][0];
        dirs[i][1] = dirs[r][1];
        dirs[r][0] = tmp0;
        dirs[r][1] = tmp1;
    }
}

static void carve(int y, int x) {
    int dirs[4][2] = {{0,2},{0,-2},{2,0},{-2,0}};
    shuffle(dirs);
    visited[y][x] = 1;

    for (int i = 0; i < 4; i++) {
        int ny = y + dirs[i][0];
        int nx = x + dirs[i][1];

        if (ny > 0 && ny < HEIGHT-1 && nx > 0 && nx < WIDTH-1 && !visited[ny][nx]) {
            maze[y + dirs[i][0]/2][x + dirs[i][1]/2] = ' ';
            maze[ny][nx] = ' ';
            carve(ny, nx);
        }
    }
}

void init_maze() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#';
            visited[y][x] = 0;
        }
    }

    maze[1][1] = ' ';
    carve(1,1);

    maze[1][1] = 'S';
    maze[HEIGHT-2][WIDTH-2] = 'E';
}

void draw_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {

            if (maze[y][x] == '#') {
                attron(COLOR_PAIR(1));
                mvaddch(y, x, '#');
                attroff(COLOR_PAIR(1));
            }
            else if (maze[y][x] == 'E') {
                attron(COLOR_PAIR(3));
                mvaddch(y, x, 'E');
                attroff(COLOR_PAIR(3));
            }
            else if (maze[y][x] == '.') {
                attron(COLOR_PAIR(4));
                mvaddch(y, x, '.');
                attroff(COLOR_PAIR(4));
            }
            else {
                mvaddch(y, x, maze[y][x]);
            }
        }
    }
}

