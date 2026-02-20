// main.c
#include "raylib.h"
#include "microgame.h"
#include "assets.h"
#include <stdio.h>

// Estados del juego
typedef enum {
    STATE_PRE_GAME,      // Pantalla de inicio (Press Start)
    STATE_INTRO,         // Muestra la consigna del microjuego
    STATE_GAMEPLAY,      // El microjuego se ejecuta
    STATE_RESULT,        // Muestra acierto/fallo brevemente
    STATE_GAME_OVER      // Fin de la partida
} GameState;

// Variables globales del motor
static GameState currentState = STATE_PRE_GAME;
static float stateTimer = 0.0f;
static int lives = 3;
static int score = 0;
static int currentGameIndex = 0;
static float actualDuration = 0.0f; // Duración ajustada por dificultad
static bool lastResultWasSuccess = false; // Para STATE_RESULT

// Prototipos de funciones de estado
void UpdatePreGame(void);
void UpdateIntro(void);
void UpdateGameplay(void);
void UpdateResult(void);
void UpdateGameOver(void);
void DrawFrame(void);

int main(void) {
    // Inicializar ventana
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "WarioWare con raylib");
    InitAudioDevice();      // Inicializar sonido

    // Cargar assets
    LoadAssets();

    SetTargetFPS(60);

    // Bucle principal
    while (!WindowShouldClose()) {
        // Actualizar según estado
        switch (currentState) {
            case STATE_PRE_GAME:  UpdatePreGame(); break;
            case STATE_INTRO:     UpdateIntro(); break;
            case STATE_GAMEPLAY:  UpdateGameplay(); break;
            case STATE_RESULT:    UpdateResult(); break;
            case STATE_GAME_OVER: UpdateGameOver(); break;
        }

        // Dibujar
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawFrame();
        EndDrawing();
    }

    // Descargar assets y cerrar
    UnloadAssets();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

// ----------------------------------------------
// Implementación de cada estado
// ----------------------------------------------

void UpdatePreGame(void) {
    if (IsKeyPressed(KEY_ENTER)) {
        // Reiniciar variables
        lives = 3;
        score = 0;
        currentState = STATE_INTRO;
        stateTimer = 0.0f;
        // Elegir primer juego aleatorio
        currentGameIndex = GetRandomValue(0, gameCount - 1);
        games[currentGameIndex].init();
    }
}

void UpdateIntro(void) {
    stateTimer += GetFrameTime();
    if (stateTimer >= 1.0f) { // Mostrar instrucción 1 segundo
        currentState = STATE_GAMEPLAY;
        stateTimer = 0.0f;
        // Calcular duración con dificultad (más rápido con mayor puntuación)
        float base = games[currentGameIndex].duration;
        actualDuration = base / (1.0f + score * 0.1f); // Ejemplo: 10 puntos -> duración mitad
        if (actualDuration < 1.0f) actualDuration = 1.0f; // Mínimo 1 segundo
    }
}

void UpdateGameplay(void) {
    // Actualizar el microjuego actual
    games[currentGameIndex].update();

    // Comprobar si el jugador ya ganó (antes de que acabe el tiempo)
    if (games[currentGameIndex].check_success()) {
        // Éxito
        score++;
        lastResultWasSuccess = true;
        PlaySound(sfxSuccess);
        currentState = STATE_RESULT;
        stateTimer = 0.0f;
        return;
    }

    // Comprobar tiempo
    stateTimer += GetFrameTime();
    if (stateTimer >= actualDuration) {
        // Tiempo agotado -> fallo
        lives--;
        lastResultWasSuccess = false;
        PlaySound(sfxFail);
        currentState = STATE_RESULT;
        stateTimer = 0.0f;
    }
}

void UpdateResult(void) {
    stateTimer += GetFrameTime();
    if (stateTimer >= 0.8f) { // Mostrar resultado 0.8 segundos
        if (lives <= 0) {
            currentState = STATE_GAME_OVER;
        } else {
            // Siguiente ronda
            currentState = STATE_INTRO;
            stateTimer = 0.0f;
            // Seleccionar nuevo juego aleatorio (puede repetirse)
            currentGameIndex = GetRandomValue(0, gameCount - 1);
            games[currentGameIndex].init();
        }
    }
}

void UpdateGameOver(void) {
    if (IsKeyPressed(KEY_ENTER)) {
        currentState = STATE_PRE_GAME;
    }
}

// ----------------------------------------------
// Dibujado general (según estado)
// ----------------------------------------------
void DrawFrame(void) {
    // Dibujar elementos comunes: vidas, puntuación, etc.
    DrawText(TextFormat("Vidas: %d", lives), 10, 10, 20, DARKGRAY);
    DrawText(TextFormat("Puntos: %d", score), 10, 35, 20, DARKGRAY);

    switch (currentState) {
        case STATE_PRE_GAME:
            DrawText("WARIOWARE CLON", 250, 150, 40, DARKBLUE);
            DrawText("Presiona ENTER para comenzar", 200, 250, 20, GRAY);
            break;

        case STATE_INTRO:
            // Mostrar consigna
            DrawText(games[currentGameIndex].instruction, 300, 200, 50, MAROON);
            DrawText("¡PREPARATE!", 320, 270, 20, DARKGRAY);
            break;

        case STATE_GAMEPLAY:
            // Dibujar el microjuego
            games[currentGameIndex].draw();
            // Dibujar barra de tiempo
            float timeLeft = actualDuration - stateTimer;
            if (timeLeft < 0) timeLeft = 0;
            DrawRectangle(10, 400, (int)(780 * (stateTimer / actualDuration)), 20, RED);
            DrawRectangleLines(10, 400, 780, 20, BLACK);
            break;

        case STATE_RESULT:
            // Dibujar el juego de fondo (opcional)
            games[currentGameIndex].draw();
            // Mensaje de resultado
            if (lastResultWasSuccess) {
                DrawText("¡BIEN!", 350, 200, 60, GREEN);
            } else {
                DrawText("¡FALLO!", 340, 200, 60, RED);
            }
            break;

        case STATE_GAME_OVER:
            DrawText("GAME OVER", 280, 150, 50, RED);
            DrawText(TextFormat("Puntuacion final: %d", score), 280, 230, 30, DARKGRAY);
            DrawText("Presiona ENTER para volver al inicio", 200, 320, 20, GRAY);
            break;
    }
}
