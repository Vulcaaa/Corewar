/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** aff
*/

#include "bonus.h"

int aff(champion_t *champion, vm_t *vm)
{
    int offset = 2;
    int reg = vm->memory[(champion->pc + offset) % MEM_SIZE];
    int value;

    offset += 1;
    if (reg < 1 || reg > REG_NUMBER)
        return 0;
    value = 0;
    for (int i = 0; i < REG_SIZE; i++) {
        value = (value << 8) | champion->registers[reg - 1][i];
    }
    value = value % 256;
    if (value == 42)
        write(1, "*", 1);
    else
        write(1, &value, 1);
    write(1, "\n", 1);
    champion->pc = (champion->pc + offset) % MEM_SIZE;
    return 0;
}
