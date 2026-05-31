/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** run_vm.c
*/

#include "my.h"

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
    }
    mini_printf("The player %d(%s) has won.\n",
        vm->last_alive, get_name_by_id(vm, vm->last_alive));
    return 0;
}
