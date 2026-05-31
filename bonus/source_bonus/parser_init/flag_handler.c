/*
** EPITECH PROJECT, 2025
** Corewar
** File description:
** handlers functions
*/

#include "bonus.h"

int handle_dump(int *index, int argc, char **argv, flag_context_t *ctx)
{
    if (*index + 1 >= argc)
        return -1;
    *index += 1;
    ctx->config->dump_cycle = my_atoi(argv[*index]);
    return 0;
}

int handle_prog_number(int *index, int argc, char **argv, flag_context_t *ctx)
{
    if (*index + 1 >= argc)
        return -1;
    *index += 1;
    ctx->champ->prog_number = my_atoi(argv[*index]);
    return 0;
}

int handle_load_address(int *index, int argc, char **argv, flag_context_t *ctx)
{
    if (*index + 1 >= argc)
        return -1;
    *index += 1;
    ctx->champ->load_address = my_atoi(argv[*index]);
    return 0;
}
