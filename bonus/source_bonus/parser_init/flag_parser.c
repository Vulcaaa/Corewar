/*
** EPITECH PROJECT, 2025
** Corewar
** File description:
** flag parsing at the start of the program
*/

#include "bonus.h"

const flag_parser_t flag_parsers[] = {
    {"-dump", handle_dump},
    {"-n", handle_prog_number},
    {"-a", handle_load_address},
    {NULL, NULL}
};

void reset_champion_config(champion_config_t *champ)
{
    champ->prog_number = -1;
    champ->load_address = -1;
    champ->prog_name = NULL;
}

static int handle_champion_arg(char *arg, parser_config_t *config,
    champion_config_t champs[], champion_config_t *temp_champ)
{
    if (config->champ_count >= MAX_CHAMPIONS)
        return -1;
    if (my_strcmp(&arg[my_strlen(arg) - 4], ".cor") != 0)
        return -1;
    temp_champ->prog_name = arg;
    champs[config->champ_count] = *temp_champ;
    config->champ_count++;
    reset_champion_config(temp_champ);
    return 0;
}

static bool try_handle_flag(int *i, int argc, char **argv, flag_context_t *ctx)
{
    for (int j = 0; flag_parsers[j].flag != NULL; j++) {
        if (my_strcmp(argv[*i], flag_parsers[j].flag) != 0)
            continue;
        if (flag_parsers[j].handler(i, argc, argv, ctx) != 0)
            return false;
        return true;
    }
    return false;
}

int parse_args(int argc, char **argv,
    parser_config_t *config, champion_config_t champs[])
{
    champion_config_t *temp_champ = malloc(sizeof(champion_config_t));
    flag_context_t *ctx = malloc(sizeof(flag_context_t));

    config->dump_cycle = -1;
    config->champ_count = 0;
    reset_champion_config(temp_champ);
    ctx->config = config;
    ctx->champ = temp_champ;
    for (int i = 1; i < argc; i++) {
        if (try_handle_flag(&i, argc, argv, ctx))
            continue;
        if (handle_champion_arg(argv[i], config, champs, temp_champ) != 0)
            return -1;
    }
    free(temp_champ);
    free(ctx);
    return (config->champ_count >= 1 &&
        config->champ_count <= MAX_CHAMPIONS) ? 0 : -1;
}

static void increment_id(int *id, int *used_ids)
{
    while (*id < MAX_CHAMPIONS && used_ids[*id])
        (*id)++;
}

void assign_dynamic_values(champion_config_t champs[], int champ_count)
{
    int used_ids[MAX_CHAMPIONS] = {0};
    int id;

    for (int i = 0; i < champ_count; i++)
        if (champs[i].prog_number >= 0 &&
            champs[i].prog_number < MAX_CHAMPIONS)
            used_ids[champs[i].prog_number] = 1;
    for (int i = 0; i < champ_count; i++) {
        id = 1;
        if (champs[i].prog_number == -1) {
            increment_id(&id, used_ids);
            champs[i].prog_number = id < MAX_CHAMPIONS ? id : 0;
            used_ids[champs[i].prog_number] = 1;
        }
        if (champs[i].load_address == -1)
            champs[i].load_address = (MEM_SIZE / champ_count) * i;
    }
}
