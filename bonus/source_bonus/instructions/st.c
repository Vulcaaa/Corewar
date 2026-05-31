/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** st
*/

#include "bonus.h"

static int st_reg_to_reg(
    vm_t *vm, champion_t *champion, int src_reg, int *offset)
{
    int dest = vm->memory[(champion->pc + *offset) % MEM_SIZE];

    *offset += T_REG;
    if (dest >= 1 && dest <= REG_NUMBER && src_reg >= 1 &&
        src_reg <= REG_NUMBER) {
        for (int i = 0; i < REG_SIZE; i++)
            champion->registers[dest - 1][i] =
            champion->registers[src_reg - 1][i];
    }
    return 0;
}

static int st_reg_to_mem(
    vm_t *vm, champion_t *champion, int src_reg, int *offset)
{
    int dest = read_signed_bytes(vm,
        (champion->pc + *offset) % MEM_SIZE, IND_SIZE);
    int addr = (champion->pc + (dest % IDX_MOD)) % MEM_SIZE;

    offset += IND_SIZE;
    addr = (addr < 0) ? addr + MEM_SIZE : addr;
    if (src_reg >= 1 && src_reg <= REG_NUMBER) {
        for (int i = 0; i < REG_SIZE; i++) {
            vm->color[(addr + i) % MEM_SIZE] = champion->color;
            vm->memory[(addr + i) % MEM_SIZE] =
                champion->registers[src_reg - 1][i];
        }
    }
    return 0;
}

int st_op(champion_t *champion, vm_t *vm)
{
    int coding_byte = vm->memory[(champion->pc + 1) % MEM_SIZE];
    int types[3] = {0, 0, 0};
    int offset = 2;
    int src_reg = vm->memory[(champion->pc + offset) % MEM_SIZE];

    get_param_types(coding_byte, types);
    offset += 1;
    if (types[1] == 0b01)
        st_reg_to_reg(vm, champion, src_reg, &offset);
    if (types[1] == 0b11)
        st_reg_to_mem(vm, champion, src_reg, &offset);
    champion->pc = (champion->pc + offset) % MEM_SIZE;
    return 0;
}
