#include "mbed.h"
#include "TM1638.h"
#include <cstdint>

TM1638 tm(D10, D13, D11); // STB, CLK, DIO

const int stableCycles = 8; // Número de ciclos para considerar botón estable
int counterBtn1 = 0;
int counterBtn2 = 0;

int main() {
    tm.init();
    tm.clearDisplay();
    tm.clearLeds();

    uint8_t nivel = 0;         // Nivel actual 0-8
    float pico = 0.0f;         // Pico residual flotante
    const float decayRate = 0.2f; // Decaimiento por ciclo
    bool parpadeo = false;      // Para efecto onda del nivel

    while (true) {
        uint8_t keys = tm.readKeys();

        // Botón 1 → subir nivel
        if (keys & 0x01) {
            counterBtn1++;
            if (counterBtn1 >= stableCycles) {
                counterBtn1 = 0;
                if (nivel < 8) {
                    nivel++;
                } else {
                    nivel = 0; // Reset al máximo
                }
                if (nivel > pico) pico = (float)nivel; // Actualizar pico
            }
        } else {
            counterBtn1 = 0;
        }

        // Botón 2 → bajar nivel
        if (keys & 0x02) {
            counterBtn2++;
            if (counterBtn2 >= stableCycles) {
                counterBtn2 = 0;
                if (nivel > 0) nivel--;
            }
        } else {
            counterBtn2 = 0;
        }

        // Alternar parpadeo para efecto onda
        parpadeo = !parpadeo;

        // Mostrar LEDs con nivel y pico residual
        for (int i = 0; i < 8; i++) {
            if (i < nivel) {
                tm.displayLed(i, parpadeo);       // Nivel actual con parpadeo
            } else if (i < (int)(pico + 0.5f)) {
                tm.displayLed(i, true);           // Pico residual
            } else {
                tm.displayLed(i, false);
            }
        }

        // Mostrar nivel en display
        tm.displayNumber(nivel);

        // Decaimiento suave del pico
        if (pico > nivel) {
            pico -= decayRate;
            if (pico < nivel) pico = (float)nivel;
        }

        thread_sleep_for(50); // Ciclo rápido para animación fluida
    }
}
