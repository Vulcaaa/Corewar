/*
** EPITECH PROJECT, 2025
** corewar
** File description:
** parse_manage function
*/

#include "bonus.h"

int parse_manage(int argc, char **argv, vm_t *vm)
{
    champion_config_t champions[MAX_CHAMPIONS];
    parser_config_t *config = malloc(sizeof(parser_config_t));

    if (parse_args(argc, argv, config, champions) != 0) {
        mini_printstderr("Error: Invalid arguments\n");
        return 84;
    }
    assign_dynamic_values(champions, config->champ_count);
    return init_champions(champions, config, vm);
}
