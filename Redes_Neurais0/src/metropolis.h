/**
 * @file metropolis.h
 * @author Luiz Tiago Wilcke
 * @brief Algoritmo de Metropolis (Simulated Annealing) com Reaquecimento Adaptativo.
 */

#ifndef METROPOLIS_H
#define METROPOLIS_H

#include "hopfield.h"
#include <stdio.h>

/**
 * @brief Configuração para o algoritmo de Metropolis.
 */
typedef struct {
    double temp_inicial;
    double temp_final;
    double taxa_resfriamento;
    int iteracoes_por_temp;
    int reaquecimento; // Flag 0 ou 1
    FILE *log_file;    // Arquivo para log CSV (opcional)
} ConfigMetropolis;

/**
 * @brief Estrutura para armazenar resultados da execução do Metropolis.
 */
typedef struct {
    double energia_final;
    int iteracoes_total;
    double temperatura_final;
} ResultadoMetropolis;

/**
 * @brief Executa a otimização da rede usando o algoritmo de Metropolis avançado.
 * 
 * @param rede Ponteiro para a rede de Hopfield.
 * @param distancias Matriz de distâncias das cidades.
 * @param config Estrutura de configuração.
 * @return ResultadoMetropolis Estrutura com estatísticas da execução.
 */
ResultadoMetropolis executar_metropolis(RedeHopfield *rede, double **distancias, ConfigMetropolis config);

#endif // METROPOLIS_H
