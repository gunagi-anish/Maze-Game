#include "pathfinding.h"
#include "maze.h"
#include <string.h>

typedef struct {
    int y, x;
} Node;

static int visited[HEIGHT][WIDTH];
static Node parent[HEIGHT][WIDTH];

void show_shortest_path() {
    memset(visited, 0, sizeof(visited));

    Node queue[HEIGHT * WIDTH];
    int front = 0, rear = 0;

    queue[rear++] = (Node){1,1};
    visited[1][1] = 1;

    while (front < rear) {
        Node cur = queue[front++];

        if (cur.y == HEIGHT-2 && cur.x == WIDTH-2)
            break;

        int dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
        for (int i = 0; i < 4; i++) {
            int ny = cur.y + dirs[i][0];
            int nx = cur.x + dirs[i][1];

            if (!visited[ny][nx] && maze[ny][nx] != '#') {
                visited[ny][nx] = 1;
                parent[ny][nx] = cur;
                queue[rear++] = (Node){ny,nx};
            }
        }
    }

    Node p = {HEIGHT-2, WIDTH-2};
    while (!(p.y == 1 && p.x == 1)) {
        if (maze[p.y][p.x] == ' ')
            maze[p.y][p.x] = '.';
        p = parent[p.y][p.x];
    }
}
