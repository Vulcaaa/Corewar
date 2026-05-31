/*
** EPITECH PROJECT, 2025
** Corewar bonus
** File description:
** print in the ncurse window
*/

#include "bonus.h"

void print_ncurses(vm_t *vm, int scroll_offset)
{
    champion_t *champ = vm->champion;
    int x = 0;
    int count = 1;
    int map_height = LINES - 8;
    int max_offset = (MEM_SIZE / 64) - map_height;
    int row = 0;

    clear();
    while (champ) {
        attron(COLOR_PAIR(count));
        mvprintw(0, x, "%s", champ->header->prog_name);
        mvprintw(1, x, "\"%s\"", champ->header->comment);
        mvprintw(2, x, "State: %s", champ->is_alive ? "Alive" : "Dead");
        mvprintw(3, x, "Next in: %d cycles", champ->cooldown);
        attroff(COLOR_PAIR(count));
        x += 30;
        count++;
        champ = champ->next;
    }
    mvprintw(5, 0, "Cycle: %d", vm->cycle);
    mvprintw(6, 0, "Cycle to die: %d", vm->cycle_to_die);
    if (max_offset < 0)
        max_offset = 0;
    if (scroll_offset < 0)
        scroll_offset = 0;
    if (scroll_offset > max_offset)
        scroll_offset = max_offset;
    for (int i = 0; i < MEM_SIZE; i++) {
        row = 8 + (i / 64) - scroll_offset;
        if (row < 8 || row >= LINES)
            continue;
        if (vm->color[i] != 0) {
            attron(COLOR_PAIR(vm->color[i]));
            mvprintw(row, (i % 64) * 3, "%.2X", vm->memory[i] & 0xFF);
            attroff(COLOR_PAIR(vm->color[i]));
        } else
            mvprintw(row, (i % 64) * 3, "%.2X", vm->memory[i] & 0xFF);
    }
}
