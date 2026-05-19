#include <raylib.h>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include "GameController.h"

int main() {
    srand((unsigned)time(NULL));

    const int VIRT_W = 1920;
    const int VIRT_H = 1080;

    // Ventana temporal para poder leer la resolución del monitor
    InitWindow(VIRT_W, VIRT_H, "Dino Runner - C++");
    SetTargetFPS(60);

    // Ventana al 75% del monitor, máximo la resolución virtual, aspecto 16:9
    int monW = GetMonitorWidth(GetCurrentMonitor());
    int monH = GetMonitorHeight(GetCurrentMonitor());
    float escala = fminf((float)monW / VIRT_W, (float)monH / VIRT_H);
    escala = fminf(escala, 0.75f);  // máximo 75% del monitor para que no tape todo

    int winW = (int)(VIRT_W * escala);
    int winH = (int)(VIRT_H * escala);
    SetWindowSize(winW, winH);
    SetWindowPosition((monW - winW) / 2, (monH - winH) / 2);

    // Render target fijo en 1920×1080; se escala al dibujar en pantalla
    RenderTexture2D target = LoadRenderTexture(VIRT_W, VIRT_H);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);

    GameController juego;

    while (!WindowShouldClose()) {
        juego.manejarInput();
        juego.actualizar();

        // Renderizar lógica del juego a resolución virtual
        BeginTextureMode(target);
            ClearBackground(RAYWHITE);
            juego.dibujar();
        EndTextureMode();

        // Escalar el render target a la ventana real (RenderTexture está volteada en Y)
        BeginDrawing();
            ClearBackground(BLACK);
            Rectangle src = { 0, 0, (float)VIRT_W, -(float)VIRT_H };
            Rectangle dst = { 0, 0, (float)winW,   (float)winH    };
            DrawTexturePro(target.texture, src, dst, { 0, 0 }, 0.0f, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(target);
    CloseWindow();
    return 0;
}
