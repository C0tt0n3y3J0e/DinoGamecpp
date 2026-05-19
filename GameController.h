#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <raylib.h>
#include <vector>
#include <cstdlib>
#include "Player.h"
#include "Obstacle.h"
#include "Senora.h"
#include "Escenario.h"
#include "Visualizacion.h"

class GameController {
private:
    Player player;
    std::vector<Obstacle> obstaculos;
    std::vector<Senora>   senoras;
    Escenario escenario;
    Visualizacion vis;

    Texture2D spriteSenoras;
    Texture2D spriteCactus;

    int   puntaje;
    bool  juegoTerminado;
    float tiempoSpawn;
    float proximoSpawn;
    float velocidadJuego;
    float tiempoJuego;      // segundos acumulados desde el inicio

    static constexpr float TIEMPO_SENORAS = 20.0f;  // aparecen a los 20 s

public:
    GameController() {
        const char* dir = GetApplicationDirectory();
        spriteSenoras = LoadTexture(TextFormat("%sSpriteSenoras.png", dir));
        SetTextureFilter(spriteSenoras, TEXTURE_FILTER_POINT);
        spriteCactus  = LoadTexture(TextFormat("%sSpriteCactus.png",  dir));
        SetTextureFilter(spriteCactus,  TEXTURE_FILTER_POINT);
        reiniciar();
    }

    ~GameController() {
        UnloadTexture(spriteSenoras);
        UnloadTexture(spriteCactus);
    }

    // Impedir copia (la textura no debe duplicarse)
    GameController(const GameController&) = delete;
    GameController& operator=(const GameController&) = delete;

    void reiniciar() {
        player.reiniciar();
        obstaculos.clear();
        senoras.clear();
        escenario     = Escenario();
        puntaje       = 0;
        juegoTerminado = false;
        tiempoSpawn   = 0.0f;
        proximoSpawn  = 1.5f;
        velocidadJuego = 7.0f;
        tiempoJuego   = 0.0f;
    }

    void manejarInput() {
        if (juegoTerminado) {
            if (IsKeyPressed(KEY_R)) reiniciar();
            return;
        }
        if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP)) {
            player.saltar();
        }
        if (IsKeyDown(KEY_DOWN)) {
            player.agacharse();
        } else {
            player.levantarse();
        }
    }

    void actualizar() {
        if (juegoTerminado) return;

        float dt = GetFrameTime();
        tiempoJuego    += dt;
        velocidadJuego += 0.002f;

        player.actualizar();
        escenario.actualizar(velocidadJuego);

        // Actualizar y limpiar obstáculos cactus
        for (auto& obs : obstaculos) obs.actualizar(velocidadJuego);
        for (int i = (int)obstaculos.size() - 1; i >= 0; i--) {
            if (obstaculos[i].fueraDePantalla()) {
                obstaculos.erase(obstaculos.begin() + i);
                puntaje += 10;
            }
        }

        // Actualizar y limpiar señoras
        for (auto& s : senoras) s.actualizar(velocidadJuego);
        for (int i = (int)senoras.size() - 1; i >= 0; i--) {
            if (senoras[i].fueraDePantalla()) {
                senoras.erase(senoras.begin() + i);
                puntaje += 20;  // más puntos por esquivar señora
            }
        }

        // Spawn de obstáculos
        tiempoSpawn += dt;
        if (tiempoSpawn >= proximoSpawn) {
            // Después de TIEMPO_SENORAS hay 40% de probabilidad de que sea señora
            bool spawnSenora = (tiempoJuego >= TIEMPO_SENORAS) && (rand() % 10 < 4);
            if (spawnSenora)
                senoras.push_back(Senora(1970.0f, velocidadJuego, spriteSenoras));
            else
                obstaculos.push_back(Obstacle(1970.0f, velocidadJuego, spriteCactus));

            tiempoSpawn  = 0.0f;
            proximoSpawn = 1.0f + (rand() % 150) / 100.0f;
        }

        // Colisiones con cactus
        for (auto& obs : obstaculos) {
            if (player.colision(obs.hitbox())) {
                player.perderVida();
                if (!player.estaVivo()) gameOver();
                break;
            }
        }

        // Colisiones con señoras
        for (auto& s : senoras) {
            if (player.colision(s.hitbox())) {
                player.perderVida();
                if (!player.estaVivo()) gameOver();
                break;
            }
        }
    }

    void dibujar() {
        escenario.dibujar();
        for (auto& obs : obstaculos) obs.dibujar();
        for (auto& s   : senoras)    s.dibujar();
        player.dibujar();

        vis.dibujarHUD(puntaje, player.numVida);

        if (juegoTerminado) {
            vis.dibujarGameOver(puntaje);
        } else if (puntaje == 0 && obstaculos.empty() && senoras.empty()) {
            vis.dibujarInstrucciones();
        }
    }

    void gameOver() {
        juegoTerminado = true;
    }
};

#endif
