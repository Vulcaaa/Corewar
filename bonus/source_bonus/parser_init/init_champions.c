/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** champ loader
*/

#include "bonus.h"
#include "flag.h"

static void init_new_champ(champion_t *new_champ, size_t total_size)
{
    new_champ->is_alive = false;
    new_champ->total_size = total_size;
    new_champ->carry = 0;
    new_champ->last_live_cycle = -1;
    new_champ->next = NULL;
}

champion_t *get_code_init_all(int fd, champion_t *new_champ, size_t total_size)
{
    size_t ret = 0;

    new_champ->code = malloc(total_size + 1);
    ret = read(fd, new_champ->code, total_size);
    if (ret != total_size)
        return NULL;
    init_new_champ(new_champ, total_size);
    for (int i = 0; i < REG_NUMBER; i++) {
        if (i == 0)
            new_champ->registers[0][0] = new_champ->id;
        else
            new_champ->registers[i][0] = 0;
        new_champ->registers[i][1] = 0;
        new_champ->registers[i][2] = 0;
        new_champ->registers[i][3] = 0;
    }
    close(fd);
    return new_champ;
}

champion_t *load_champions(champion_config_t champ)
{
    champion_t *new_champ = malloc(sizeof(champion_t));
    int fd = open(champ.prog_name, O_RDONLY);
    struct stat file_stat;
    size_t ret = 0;
    size_t total_size = 0;

    if (stat(champ.prog_name, &file_stat) == -1)
        return NULL;
    new_champ->id = champ.prog_number;
    new_champ->pc = champ.load_address;
    new_champ->cooldown = -1;
    new_champ->header = malloc(sizeof(header_t));
    ret = read(fd, new_champ->header, sizeof(header_t));
    if (ret != sizeof(header_t))
        return NULL;
    total_size = file_stat.st_size - sizeof(header_t);
    new_champ->load_address = champ.load_address;
    return get_code_init_all(fd, new_champ, total_size);
}

int init_champions(champion_config_t champ[], parser_config_t *config,
    vm_t *vm)
{
    champion_t *new_champ = NULL;

    vm->dump_cycle = config->dump_cycle;
    for (int i = 0; i < config->champ_count; i++) {
        new_champ = load_champions(champ[i]);
        if (!new_champ)
            return 84;
        add_champ_end(vm, new_champ);
    }
    free(config);
    return 0;
}
