// assets.h
#ifndef ASSETS_H
#define ASSETS_H

#include "raylib.h"

// Texturas (a reemplazar por las reales)
extern Texture2D texButton;
extern Texture2D texBackground;
// ... otras texturas

// Sonidos
extern Sound sfxSuccess;
extern Sound sfxFail;
extern Sound sfxTick;

// Fuentes
extern Font fontMain;

// Funciones de carga/descarga
void LoadAssets(void);
void UnloadAssets(void);

#endif
