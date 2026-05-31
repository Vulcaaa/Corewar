/*
** EPITECH PROJECT, 2025
** Corewar
** File description:
** get a robot name by his id
*/

#include "bonus.h"

char *get_name_by_id(vm_t *vm, int id)
{
    champion_t *champ = vm->champion;

    while (champ) {
        if (champ->id == id)
            return champ->header->prog_name;
        champ = champ->next;
    }
    return NULL;
}
