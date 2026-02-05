#include "score.h"
#include "maze.h"
#include <time.h>
#include <ncurses.h>

static time_t start_time;
static int score = 0;

void init_score() {
    start_time = time(NULL);
    score = 0;
}

void update_score_move() {
    score += 10;
}

void update_timer() {
    int elapsed = (int)(time(NULL) - start_time);
    score -= elapsed;
}

int get_time_elapsed() {
    return (int)(time(NULL) - start_time);
}

int get_score() {
    return score;
}

void draw_score() {
    mvprintw(HEIGHT + 3, 0,
             "Time: %d sec | Score: %d",
             get_time_elapsed(), score);
}
