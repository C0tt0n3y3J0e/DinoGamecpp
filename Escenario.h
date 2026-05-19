#ifndef ESCENARIO_H
#define ESCENARIO_H

#include <raylib.h>

// Representa el escenario: el suelo y la decoración que se desplaza
// para dar la ilusión de movimiento (parallax).
class Escenario {
public:
    float offsetSuelo;
    float offsetNubes;

    static constexpr float SUELO_Y = 920.0f;
    static constexpr int ANCHO_PANTALLA = 1920;

    // 8 nubes con paso exacto de 1920/8=240 → el patrón repite sin salto
    static constexpr int   NUM_NUBES  = 8;
    static constexpr float NUBE_PASO  = ANCHO_PANTALLA / (float)NUM_NUBES; // 240

    static constexpr float NUBES_Y[NUM_NUBES]   = { 130, 250, 100, 300, 170, 220, 90, 270 };
    static constexpr float NUBES_ESC[NUM_NUBES] = { 1.0f, 0.7f, 1.2f, 0.6f, 0.9f, 1.1f, 0.8f, 0.65f };

    Escenario() : offsetSuelo(0.0f), offsetNubes(0.0f) {}

    void actualizar(float velocidad) {
        offsetSuelo -= velocidad;
        if (offsetSuelo <= -ANCHO_PANTALLA) offsetSuelo = 0.0f;

        offsetNubes -= velocidad * 0.2f;
        // Resetear cuando se desplazó un patrón completo (1920 px)
        if (offsetNubes <= -ANCHO_PANTALLA) offsetNubes = 0.0f;
    }

    // Nube punteada: tres filas de cuadraditos grises (mismo estilo que las piedritas)
    void dibujarNube(float x, float y, float esc) {
        int sz  = (int)(6 * esc);   // tamaño de cada punto
        int sep = (int)(11 * esc);  // separación entre puntos

        // fila 0 – corta (3 puntos), centrada respecto a fila 1
        for (int j = 1; j <= 3; j++)
            DrawRectangle((int)(x + j * sep), (int)y, sz, sz, GRAY);
        // fila 1 – media (5 puntos)
        for (int j = 0; j <= 4; j++)
            DrawRectangle((int)(x + j * sep), (int)(y + sep), sz, sz, GRAY);
        // fila 2 – base (4 puntos)
        for (int j = 0; j <= 3; j++)
            DrawRectangle((int)(x + j * sep + sep / 2), (int)(y + sep * 2), sz, sz, GRAY);
    }

    void dibujar() {
        // Dibujamos 2 sets de nubes para cubrir siempre la pantalla al resetear
        for (int set = 0; set < 2; set++) {
            for (int i = 0; i < NUM_NUBES; i++) {
                float cx = offsetNubes + (set * ANCHO_PANTALLA) + i * NUBE_PASO;
                dibujarNube(cx, NUBES_Y[i], NUBES_ESC[i]);
            }
        }

        // Línea del suelo
        DrawLine(0, SUELO_Y, ANCHO_PANTALLA, SUELO_Y, BLACK);

        // Piedritas del suelo
        for (int i = 0; i < 30; i++) {
            float px = offsetSuelo + i * 200;
            DrawRectangle(px,       SUELO_Y + 10, 15, 5, GRAY);
            DrawRectangle(px + 100, SUELO_Y + 25, 10, 5, GRAY);
        }
    }
};

#endif
