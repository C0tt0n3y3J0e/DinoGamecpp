#ifndef VISUALIZACION_H
#define VISUALIZACION_H

#include <raylib.h>
#include <string>

// Maneja todo lo relacionado con el HUD (interfaz de usuario):
// puntaje, vidas, mensajes de Game Over e instrucciones.
class Visualizacion {
public:
    void dibujarHUD(int puntaje, int vidas) {
        std::string textoPuntaje = "Puntaje: " + std::to_string(puntaje);
        DrawText(textoPuntaje.c_str(), 1650, 40, 40, DARKGRAY);

        std::string textoVidas = "Vidas: " + std::to_string(vidas);
        DrawText(textoVidas.c_str(), 40, 40, 40, MAROON);

        // Crédito en esquina inferior derecha (resolución virtual 1920×1080)
        const char* credito = "Created by Daniel Martin Duque";
        int anchoCredito = MeasureText(credito, 25);
        DrawText(credito, 1920 - anchoCredito - 20, 1080 - 40, 25, DARKGRAY);
    }

    void dibujarGameOver(int puntaje) {
        DrawRectangle(0, 0, 1920, 1080, Fade(BLACK, 0.5f));

        DrawText("GAME OVER", 650, 350, 120, RED);

        std::string textoFinal = "Puntaje final: " + std::to_string(puntaje);
        DrawText(textoFinal.c_str(), 750, 530, 55, WHITE);

        DrawText("Presiona R para reiniciar", 680, 650, 45, LIGHTGRAY);
    }

    void dibujarInstrucciones() {
        DrawText("Presiona ESPACIO para saltar", 650, 120, 40, GRAY);
        DrawText("Mantén ABAJO para agacharse", 650, 170, 40, GRAY);
    }
};

#endif
