#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <raylib.h>
#include <cstdlib>

class Obstacle {
public:
    float x;

    static constexpr float SUELO_Y  = 920.0f;
    static constexpr float DSP_W    = 42.0f;   // ancho de display uniforme
    static constexpr int   NUM_TIPOS = 6;

    // Coordenadas del contenido real en SpriteCactus.png: {sx, sy, sw, sh}
    static constexpr float SRC[NUM_TIPOS][4] = {
        {  33, 266, 267, 1099 },
        { 361, 233, 269, 1132 },
        { 672, 169, 274, 1196 },
        { 987, 202, 275, 1163 },
        {1308,  37, 271, 1328 },
        {1628,  37, 263, 1328 },
    };
    // Altura de display proporcional a DSP_W (DSP_W * sh/sw)
    static constexpr float DSP_H[NUM_TIPOS] = { 173, 177, 183, 178, 206, 212 };

private:
    const Texture2D* sprite;
    int   tipo;
    float velocidad;

public:
    Obstacle(float xInicial, float vel, const Texture2D& tex)
        : sprite(&tex), velocidad(vel)
    {
        x    = xInicial;
        tipo = rand() % NUM_TIPOS;
    }

    void actualizar(float vel) {
        velocidad = vel;
        x -= velocidad;
    }

    void dibujar() {
        const float* s = SRC[tipo];
        Rectangle src = { s[0], s[1], s[2], s[3] };
        Rectangle dst = { x, SUELO_Y - DSP_H[tipo], DSP_W, DSP_H[tipo] };
        DrawTexturePro(*sprite, src, dst, { 0, 0 }, 0.0f, WHITE);
    }

    bool fueraDePantalla() {
        return x + DSP_W < 0;
    }

    Rectangle hitbox() {
        float h = DSP_H[tipo];
        return { x + 5, SUELO_Y - h + 8, DSP_W - 10, h - 8 };
    }
};

#endif
