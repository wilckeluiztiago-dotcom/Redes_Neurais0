/**
 * @file utilitarios.h
 * @author Luiz Tiago Wilcke
 * @brief Funcionalidades utilitárias para o projeto TSP Hopfield-Metropolis.
 * 
 * Inclui gerador de números aleatórios avançado e funções de medição de tempo.
 */

#ifndef UTILITARIOS_H
#define UTILITARIOS_H

#include <stdlib.h>
#include <time.h>
#include <math.h>

/**
 * @brief Inicializa a semente do gerador de números aleatórios.
 * 
 */
void inicializar_semente_aleatoria();

/**
 * @brief Gera um número real aleatório no intervalo [0, 1].
 * 
 * @return double Valor aleatório entre 0.0 e 1.0.
 */
double gerar_aleatorio_uniforme();

/**
 * @brief Gera um número inteiro aleatório no intervalo [min, max].
 * 
 * @param min Valor mínimo.
 * @param max Valor máximo.
 * @return int Valor aleatório.
 */
int gerar_aleatorio_inteiro(int min, int max);

/**
 * @brief Gera um número aleatório com distribuição normal (Gaussiana).
 * 
 * @param media Média da distribuição.
 * @param desvio_padrao Desvio padrão da distribuição.
 * @return double Valor aleatório.
 */
double gerar_aleatorio_gaussiano(double media, double desvio_padrao);

/**
 * @brief Obtém o tempo atual em segundos com alta precisão.
 * 
 * @return double Tempo atual em segundos.
 */
double obter_tempo_atual();

#endif // UTILITARIOS_H
