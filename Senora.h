#ifndef SENORA_H
#define SENORA_H

#include <raylib.h>
#include <cstdlib>

// Obstáculo animado: señora caminando hacia el jugador.
// La textura es compartida (owned by GameController); aquí solo se referencia.
class Senora {
public:
    float x;

    static constexpr int   COLS      = 14;
    static constexpr int   ROWS      = 4;
    static constexpr float Y_OFFSET   = 54.0f;
    static constexpr float BOT_OFFSET = 22.0f;
    static constexpr float ANCHO_DSP  = 85.0f;
    static constexpr float ALTO_DSP   = 140.0f;
    static constexpr float SUELO_Y    = 920.0f;

    // Filas válidas: se excluye fila 1 (señor azul, sin animación correcta)
    static constexpr int FILAS_VALIDAS[]   = { 0, 2, 3 };
    static constexpr int NUM_FILAS_VALIDAS = 3;

private:
    const Texture2D* sprite;
    int   tipoFila;     // fila del sprite (0-3, tipo de señora)
    int   frameActual;
    float frameTimer;
    float frameW, frameH;
    float velocidad;

public:
    Senora(float xInicial, float vel, const Texture2D& tex)
        : sprite(&tex), velocidad(vel)
    {
        x           = xInicial;
        tipoFila    = FILAS_VALIDAS[rand() % NUM_FILAS_VALIDAS];
        frameActual = 0;
        frameTimer  = 0.0f;
        frameW = (float)sprite->width  / COLS;
        frameH = (float)sprite->height / ROWS;
    }

    void actualizar(float vel) {
        velocidad = vel;
        x -= velocidad;

        frameTimer += GetFrameTime();
        if (frameTimer >= 0.11f) {   // ~9 fps de caminata
            frameActual = (frameActual + 1) % COLS;
            frameTimer  = 0.0f;
        }
    }

    void dibujar() {
        // Recortamos padding superior e inferior para que los pies toquen el suelo
        float srcH = frameH - Y_OFFSET - BOT_OFFSET;
        Rectangle src = { frameActual * frameW, tipoFila * frameH + Y_OFFSET, frameW, srcH };
        Rectangle dst = { x, SUELO_Y - ALTO_DSP, ANCHO_DSP, ALTO_DSP };
        DrawTexturePro(*sprite, src, dst, { 0, 0 }, 0.0f, WHITE);
    }

    bool fueraDePantalla() {
        return x + ANCHO_DSP < 0;
    }

    // Hitbox recortado para no incluir el espacio transparente del sprite
    Rectangle hitbox() {
        return { x + 18, SUELO_Y - ALTO_DSP + 12, ANCHO_DSP - 36, ALTO_DSP - 18 };
    }
};

#endif
