/**
 * @file utilitarios.c
 * @author Luiz Tiago Wilcke
 * @brief Implementação das funcionalidades utilitárias.
 */

#include "utilitarios.h"
#include <sys/time.h>

void inicializar_semente_aleatoria() {
    srand((unsigned int)time(NULL));
}

double gerar_aleatorio_uniforme() {
    return (double)rand() / (double)RAND_MAX;
}

int gerar_aleatorio_inteiro(int min, int max) {
    return min + rand() % (max - min + 1);
}

double gerar_aleatorio_gaussiano(double media, double desvio_padrao) {
    // Usando a transformação de Box-Muller
    static int tem_reserva = 0;
    static double reserva;
    
    if (tem_reserva) {
        tem_reserva = 0;
        return media + desvio_padrao * reserva;
    }
    
    double u1, u2, z1, z2;
    do {
        u1 = gerar_aleatorio_uniforme();
    } while (u1 <= 1e-10); // Evitar log(0)
    
    u2 = gerar_aleatorio_uniforme();
    
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

    z1 = sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
    z2 = sqrt(-2.0 * log(u1)) * sin(2.0 * M_PI * u2);
    
    reserva = z2;
    tem_reserva = 1;
    
    return media + desvio_padrao * z1;
}

double obter_tempo_atual() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1e6;
}
