// microgame.c
#include "microgame.h"

// Incluir las cabeceras de cada juego
#include "games/game_button.h"
#include "games/game_balance.h"
#include "games/game_roulette.h"
#include "games/game_maze.h"
#include "games/game_simon.h"

// Array con todos los juegos
MicroGame games[] = {
    {
        .instruction = "¡PULSA!",
        .init = init_button,
        .update = update_button,
        .draw = draw_button,
        .check_success = check_button,
        .duration = 3.0f
    },
    {
        .instruction = "EQUILIBRIO",
        .init = init_balance,
        .update = update_balance,
        .draw = draw_balance,
        .check_success = check_balance,
        .duration = 4.0f
    },
    {
        .instruction = "STOP",
        .init = init_roulette,
        .update = update_roulette,
        .draw = draw_roulette,
        .check_success = check_roulette,
        .duration = 3.5f
    },
    {
        .instruction = "SALIDA",
        .init = init_maze,
        .update = update_maze,
        .draw = draw_maze,
        .check_success = check_maze,
        .duration = 4.0f
    },
    {
        .instruction = "REPITE",
        .init = init_simon,
        .update = update_simon,
        .draw = draw_simon,
        .check_success = check_simon,
        .duration = 5.0f
    }
};

int gameCount = sizeof(games) / sizeof(games[0]);
