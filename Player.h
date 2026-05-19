#ifndef PLAYER_H
#define PLAYER_H

#include <raylib.h>
#include <cstdio>

// Representa al dinosaurio que controla el jugador.
// Solo se mueve verticalmente (saltar). En X siempre está fijo.
class Player {
public:
    float x;              // posición horizontal (fija)
    float y;              // posición vertical (cambia al saltar)
    float velocidadY;     // velocidad en Y (para la gravedad)
    bool enSuelo;         // true si está pisando el suelo
    int numVida;          // vidas restantes
    float tiempoInvulnerable; // segundos restantes sin recibir daño tras un golpe
    bool agachado;            // true mientras el jugador mantiene presionado ABAJO

    static constexpr float ANCHO = 80.0f;
    static constexpr float ALTO = 80.0f;
    static constexpr float ALTO_AGACHADO = 45.0f;  // hitbox más bajo al agacharse
    static constexpr float SUELO_Y = 840.0f;   // y donde se apoya el dino (fondo = 920)

private:
    Texture2D spriteSheet;
    int frameActual;
    float frameTimer;
    float frameW;   // ancho de un frame (calculado del texture real)
    float frameH;   // alto de un frame

    static constexpr int RUN_FRAMES    = 3;  // columnas animación correr
    static constexpr int CROUCH_FRAMES = 3;  // columnas animación agacharse
    static constexpr int TOTAL_ROWS    = 3;  // fila 0=correr, fila 1=muerte, fila 2=agacharse

public:
    Player() {
        x = 100.0f;
        y = SUELO_Y;
        velocidadY = 0.0f;
        enSuelo = true;
        numVida = 3;
        tiempoInvulnerable = 0.0f;
        frameActual = 0;
        frameTimer  = 0.0f;
        agachado    = false;
        const char* path = TextFormat("%sPlayerSprite.png", GetApplicationDirectory());
        printf("[DEBUG] Cargando sprite desde: %s\n", path);
        spriteSheet = LoadTexture(path);
        printf("[DEBUG] Texture id=%d  width=%d  height=%d\n",
               spriteSheet.id, spriteSheet.width, spriteSheet.height);
        SetTextureFilter(spriteSheet, TEXTURE_FILTER_POINT);
        frameW = (float)spriteSheet.width  / RUN_FRAMES;
        frameH = (float)spriteSheet.height / TOTAL_ROWS;
        printf("[DEBUG] frameW=%.1f  frameH=%.1f\n", frameW, frameH);
    }

    ~Player() {
        UnloadTexture(spriteSheet);
    }

    // Resetea el estado sin recargar la textura (usar en lugar de player = Player())
    void reiniciar() {
        x = 100.0f;
        y = SUELO_Y;
        velocidadY = 0.0f;
        enSuelo = true;
        numVida = 3;
        tiempoInvulnerable = 0.0f;
        frameActual = 0;
        frameTimer  = 0.0f;
        agachado    = false;
    }

    // Previene copias accidentales que destruirían la textura
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    void agacharse() { if (enSuelo) agachado = true; }
    void levantarse() { agachado = false; }

    void saltar() {
        if (enSuelo && !agachado) {
            velocidadY = -25.0f;
            enSuelo = false;
        }
    }

    // Se llama cada frame: aplica gravedad y actualiza posición
    void actualizar() {
        velocidadY += 1.0f;   // gravedad escalada a 1080p
        y += velocidadY;

        if (y >= SUELO_Y) {   // tocó el suelo
            y = SUELO_Y;
            velocidadY = 0.0f;
            enSuelo = true;
        }

        if (tiempoInvulnerable > 0) {
            tiempoInvulnerable -= GetFrameTime();
        }

        // Animar mientras está en el suelo (correr o agacharse)
        if (enSuelo) {
            frameTimer += GetFrameTime();
            if (frameTimer >= 0.1f) {
                int maxFrames = agachado ? CROUCH_FRAMES : RUN_FRAMES;
                frameActual = (frameActual + 1) % maxFrames;
                frameTimer  = 0.0f;
            }
        }
    }

    void dibujar() {
        // Si está invulnerable, parpadea para dar feedback visual
        if (tiempoInvulnerable > 0 && ((int)(tiempoInvulnerable * 10)) % 2 == 0) {
            return;
        }

        // fila 0=correr, fila 1=muerte, fila 2=agacharse
        float filaY;
        if (!estaVivo())      filaY = frameH;          // muerte
        else if (agachado)    filaY = 2.0f * frameH;   // agacharse
        else                  filaY = 0.0f;             // correr

        Rectangle src = { frameActual * frameW, filaY, frameW, frameH };
        Rectangle dst = { x - 25.0f, y + ALTO - 130.0f, 130.0f, 130.0f };
        DrawTexturePro(spriteSheet, src, dst, { 0, 0 }, 0.0f, WHITE);
    }

    Rectangle hitbox() {
        if (agachado)
            return { x, y + (ALTO - ALTO_AGACHADO), ANCHO, ALTO_AGACHADO };
        return { x, y, ANCHO, ALTO };
    }

    // Devuelve true si el dino choca con otro rectángulo
    bool colision(Rectangle otro) {
        if (tiempoInvulnerable > 0) return false; // invulnerable: ignora golpes
        return CheckCollisionRecs(hitbox(), otro);
    }

    void perderVida() {
        numVida--;
        tiempoInvulnerable = 1.5f; // 1.5s de gracia
    }

    bool estaVivo() {
        return numVida > 0;
    }
};

#endif
