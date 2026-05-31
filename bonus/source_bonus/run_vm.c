/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** run_vm.c
*/

#include "bonus.h"

bool is_over(vm_t *vm)
{
    if (vm->cycle_to_die <= 0)
        return true;
    return false;
}

int exec_op(champion_t *champ, vm_t *vm)
{
    int op_code = vm->memory[champ->pc % MEM_SIZE];

    for (int i = 0; op_tab[i].mnemonique != NULL; i++) {
        if (op_tab[i].code == op_code && champ->cooldown == 0) {
            op_tab[i].function(champ, vm);
            champ->cooldown--;
            break;
        }
        if (op_tab[i].code == op_code && champ->cooldown > 0) {
            champ->cooldown--;
            break;
        }
        if (op_tab[i].code == op_code && champ->cooldown < 0) {
            champ->cooldown = op_tab[i].nbr_cycles - 1;
            break;
        }
    }
    return 0;
}

int exec_champ(vm_t *vm)
{
    champion_t *champ = vm->champion;

    while (champ) {
        exec_op(champ, vm);
        champ = champ->next;
    }
    return 0;
}

static void verif_live(vm_t *vm, int *winner, int *cycle)
{
    if (vm->nbr_live == NBR_LIVE) {
        vm->cycle_to_die -= CYCLE_DELTA;
        vm->nbr_live = 0;
    }
    if (*cycle == vm->cycle_to_die) {
        *cycle = 0;
        *winner = check_live(vm);
    }
}

int corewar(vm_t *vm)
{
    int winner = -1;
    int cycle = 0;
    int scroll_offset = 0;
    int input_action = 0;

    init_ncurses_window();
    keypad(stdscr, TRUE);
    while (!is_over(vm)) {
        verif_live(vm, &winner, &cycle);
        if (winner != -1) {
            vm->last_alive = winner;
            break;
        }
        exec_champ(vm);
        if (is_dump(vm))
            break;
        cycle++;
        vm->cycle++;
        print_ncurses(vm, scroll_offset);
        input_action = handle_ncurses_input();
        if (input_action == -1) {
            exit_ncurses_window();
            return 0;
        } else if (input_action == 1)
            scroll_offset--;
        else if (input_action == 2)
            scroll_offset++;
    }
    return 0;
}
