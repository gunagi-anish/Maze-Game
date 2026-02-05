#include <ncurses.h>
#include "maze.h"
#include "player.h"
#include "pathfinding.h"
#include "enemy.h"
#include "score.h"

/* -------- GAME OVER SCREEN -------- */
void show_game_over(const char *result) {
    clear();

    mvprintw(HEIGHT / 2 - 2, (WIDTH - 20) / 2, "===== GAME OVER =====");
    mvprintw(HEIGHT / 2 - 1, (WIDTH - 20) / 2, "Result: %s", result);
    mvprintw(HEIGHT / 2,     (WIDTH - 20) / 2,
             "Final Time : %d sec", get_time_elapsed());
    mvprintw(HEIGHT / 2 + 1, (WIDTH - 20) / 2,
             "Final Score: %d", get_score());

    mvprintw(HEIGHT / 2 + 3, (WIDTH - 30) / 2,
             "Press any key to exit");

    refresh();

    timeout(-1);   // 🔥 block input
    getch();       // wait for user
}

/* -------- MAIN -------- */
int main() {
    initscr();

    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(1, COLOR_BLUE, -1);    // Walls
        init_pair(2, COLOR_GREEN, -1);  // Player
        init_pair(3, COLOR_YELLOW, -1); // Exit
        init_pair(4, COLOR_CYAN, -1);   // Path
        init_pair(5, COLOR_RED, -1);    // Enemy
    }

    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(120);   // real-time movement

    /* ---- INIT ORDER IS IMPORTANT ---- */
    init_maze();
    init_player();
    init_enemies();
    init_score();

    int ch;
    while ((ch = getch()) != 'q') {
        clear();

        if (ch == 'p')
            show_shortest_path();

        if (ch == KEY_UP || ch == KEY_DOWN ||
            ch == KEY_LEFT || ch == KEY_RIGHT) {
            move_player(ch);
            update_score_move();
        }

        move_enemies();
        update_timer();

        draw_maze();
        draw_player();
        draw_enemies();
        draw_score();

        if (enemy_hit_player()) {
            show_game_over("YOU LOST");
            break;
        }

        if (at_exit()) {
            show_game_over("YOU WON");
            break;
        }

        mvprintw(HEIGHT + 4, 0,
                 "Controls: Arrow keys | p = path | q = quit");

        refresh();
    }

    endwin();
    return 0;
}
