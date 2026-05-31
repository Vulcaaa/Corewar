/*
** EPITECH PROJECT, 2025
** Corewar
** File description:
** check who is alive
*/

#include "bonus.h"

void kill_champ(champion_t *champ, vm_t *vm, champion_t *prev)
{
    if (prev == NULL) {
        vm->champion = champ->next;
        free(champ);
        champ = vm->champion;
    } else {
        prev->next = champ->next;
        free(champ);
        champ = prev->next;
    }
}

int check_live(vm_t *vm)
{
    champion_t *champ = vm->champion;
    champion_t *prev = NULL;
    int count = 0;
    int last_alive = -1;

    while (champ) {
        if (champ->is_alive == false) {
            kill_champ(champ, vm, prev);
            champ = (prev == NULL) ? vm->champion : prev->next;
        } else {
            champ->is_alive = false;
            count++;
            last_alive = champ->id;
            prev = champ;
            champ = champ->next;
        }
    }
    if (count == 1 && last_alive != -1)
        return last_alive;
    return -1;
}
