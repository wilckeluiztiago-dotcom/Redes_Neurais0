/**
 * @file hopfield.h
 * @author Luiz Tiago Wilcke
 * @brief Definição da Rede Neural de Hopfield para o TSP.
 */

#ifndef HOPFIELD_H
#define HOPFIELD_H

#include "cidades.h"

/**
 * @brief Estrutura da Rede de Hopfield.
 * 
 * A rede é representada por uma matriz N x N, onde N é o número de cidades.
 * As linhas representam as cidades e as colunas as posições no trajeto.
 */
typedef struct {
    int **neuronios;     // Matriz de estados (0 ou 1)
    int num_cidades;     // Dimensão N
    double param_A;      // Penalidade para soma linha != 1
    double param_B;      // Penalidade para soma coluna != 1
    double param_C;      // Parametro global (opcional ou de inibiçao)
    double param_D;      // Peso da distância
} RedeHopfield;

/**
 * @brief Cria e inicializa a Rede de Hopfield.
 * 
 * @param num_cidades Número de cidades.
 * @return RedeHopfield* Ponteiro para a rede criada.
 */
RedeHopfield* criar_rede(int num_cidades);

/**
 * @brief Libera a memória da rede.
 * 
 * @param rede Ponteiro para a rede.
 */
void liberar_rede(RedeHopfield *rede);

/**
 * @brief Reinicia a rede com estados aleatórios (0 ou 1).
 * 
 * @param rede Ponteiro para a rede.
 */
void inicializar_estados_aleatorios(RedeHopfield *rede);

/**
 * @brief Calcula a energia total da rede na configuração atual.
 * 
 * Esta função utiliza a função de energia de Hopfield-Tank para o TSP.
 * E = A/2 * term1 + B/2 * term2 + D/2 * term3
 * onde term1 e term2 forçam a validade da permutação e term3 minimiza a distância.
 * 
 * @param rede Ponteiro para a rede.
 * @param distancias Matriz de distâncias entre as cidades.
 * @return double Valor da energia.
 */
double calcular_energia_total(RedeHopfield *rede, double **distancias);

/**
 * @brief Copia os parâmetros da rede de uma origem para um destino.
 * Útil para backups de estado.
 */
void copiar_rede(RedeHopfield *dest, RedeHopfield *src);

/**
 * @brief Tenta extrair um tour válido da rede.
 * 
 * Verifica se a matriz converge para uma matriz de permutação válida.
 * 
 * @param rede Ponteiro para a rede.
 * @param tour Array para armazenar os IDs das cidades na ordem (deve ter tam num_cidades).
 * @return int 1 se for válido, 0 caso contrário.
 */
int extrair_tour(RedeHopfield *rede, int *tour);

#endif // HOPFIELD_H
