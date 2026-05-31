/*
** EPITECH PROJECT, 2025
** Corewar instruction
** File description:
** ldi
*/

#include "bonus.h"

int get_ldi_value(vm_t *vm, champion_t *champion, int offset, int type)
{
    int reg = 0;
    int addr = 0;
    int addr_offset = 0;

    if (type == T_REG) {
        reg = vm->memory[(champion->pc + offset) % MEM_SIZE];
        if (reg < 1 || reg > REG_NUMBER)
            return 0;
        return read_int_from_register(champion->registers[reg - 1]);
    } else if (type == T_DIR) {
        return read_signed_bytes(vm,
            (champion->pc + offset) % MEM_SIZE, DIR_SIZE);
    } else {
        addr_offset = read_signed_bytes(vm,
            (champion->pc + offset) % MEM_SIZE, IND_SIZE);
        addr = (champion->pc + (addr_offset % IDX_MOD)) % MEM_SIZE;
        addr = (addr < 0) ? addr + MEM_SIZE : addr;
        return read_bytes(vm, addr, REG_SIZE);
    }
    return 0;
}

int get_address_ldi(champion_t *champion, vm_t *vm, int *offset)
{
    int coding_byte = vm->memory[(champion->pc + 1) % MEM_SIZE];
    int types[3] = {0};
    int val1 = 0;
    int val2 = 0;
    int final_addr = 0;

    get_param_types(coding_byte, types);
    val1 = get_ldi_value(vm, champion, *offset, types[0]);
    update_offset(offset, types[0], IND_SIZE);
    val2 = get_ldi_value(vm, champion, *offset, types[1]);
    update_offset(offset, types[1], IND_SIZE);
    final_addr = (champion->pc + (val1 + val2) % IDX_MOD) % MEM_SIZE;
    if (final_addr < 0)
        final_addr += MEM_SIZE;
    return final_addr;
}

int ldi(champion_t *champion, vm_t *vm)
{
    int offset = 2;
    int final_addr = 0;
    int reg = 0;
    int result = 0;

    final_addr = get_address_ldi(champion, vm, &offset);
    result = read_bytes(vm, final_addr, REG_SIZE);
    reg = vm->memory[(champion->pc + offset) % MEM_SIZE];
    if (reg >= 1 && reg <= REG_NUMBER)
        write_int_to_register(champion->registers[reg - 1], result);
    champion->carry = (result == 0) ? 1 : 0;
    champion->pc = (champion->pc + offset + 1) % MEM_SIZE;
    return 0;
}
