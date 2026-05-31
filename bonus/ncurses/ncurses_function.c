/*
** EPITECH PROJECT, 2025
** Corewar
** File description:
** graphical bonus
*/

#include "bonus.h"

void init_ncurses_window(void)
{
    initscr();
    noecho();
    curs_set(0);
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_BLUE, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_GREEN, COLOR_BLACK);
    timeout(10);
}

void exit_ncurses_window(void)
{
    curs_set(1);
    endwin();
}

bool have_to_close(void)
{
    int ch = getch();

    if (ch == 'q' || ch == 'Q') {
        exit_ncurses_window();
        return true;
    }
    return false;
}

// Returns: -1 for quit, 1 for up, 2 for down, 0 for nothing
int handle_ncurses_input(void)
{
    int ch = getch();
    if (ch == 'q' || ch == 'Q') {
        exit_ncurses_window();
        return -1;
    }
    if (ch == KEY_UP)
        return 1;
    if (ch == KEY_DOWN)
        return 2;
    return 0;
}
