/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** fork
*/

#include "my.h"

static void copy_header(champion_t *champion, champion_t *child)
{
    if (champion->header) {
        child->header = malloc(sizeof(header_t));
        if (child->header)
            *child->header = *champion->header;
    }
}

int fork_op(champion_t *champion, vm_t *vm)
{
    int val = read_signed_bytes(vm, (champion->pc + 1) % MEM_SIZE, IND_SIZE);
    champion_t *child = malloc(sizeof(champion_t));
    int new_pc = (champion->pc + (val % IDX_MOD));

    new_pc += 3;
    if (new_pc < 0)
        new_pc += MEM_SIZE;
    new_pc = new_pc % MEM_SIZE;
    *child = *champion;
    child->pc = new_pc;
    child->next = NULL;
    for (int i = 0; i < REG_NUMBER; i++)
        for (int j = 0; j < REG_SIZE; j++)
            child->registers[i][j] = champion->registers[i][j];
    copy_header(champion, child);
    add_champ_end(vm, child);
    champion->pc = (champion->pc + 3) % MEM_SIZE;
    return 0;
}
