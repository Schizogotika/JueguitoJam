// microgame.h
#ifndef MICROGAME_H
#define MICROGAME_H

#include <stdbool.h>

// Estructura de un microjuego
typedef struct {
    const char *instruction;      // Texto breve (ej: "¡PULSA!")
    void (*init)(void);            // Inicializa el juego
    void (*update)(void);          // Lógica del juego
    void (*draw)(void);            // Dibuja el juego
    bool (*check_success)(void);   // Retorna true si ganó
    float duration;                // Duración en segundos (base)
} MicroGame;

// Array de juegos (definido en microgame.c)
extern MicroGame games[];
extern int gameCount;

#endif
