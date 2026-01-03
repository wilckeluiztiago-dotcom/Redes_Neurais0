/**
 * @file cidades.h
 * @author Luiz Tiago Wilcke
 * @brief Definições e estruturas para o gerenciamento de cidades e distâncias.
 */

#ifndef CIDADES_H
#define CIDADES_H

#define MAX_NOME_CIDADE 50

/**
 * @brief Estrutura que representa uma cidade com suas coordenadas geográficas.
 */
typedef struct {
    int id;
    char nome[MAX_NOME_CIDADE];
    double latitude;
    double longitude;
} Cidade;

/**
 * @brief Inicializa a lista de cidades do Paraná com dados reais.
 * 
 * @param cidades Ponteiro para o array de cidades a ser preenchido.
  * @param num_cidades Ponteiro para armazenar o número total de cidades.
 */
void inicializar_cidades(Cidade **cidades, int *num_cidades);

/**
 * @brief Libera a memória alocada para o array de cidades.
 * 
 * @param cidades Array de cidades.
 */
void liberar_cidades(Cidade *cidades);

/**
 * @brief Calcula a distância entre duas cidades usando a fórmula de Haversine.
 * 
 * @param a Primeira cidade.
 * @param b Segunda cidade.
 * @return double Distância em quilômetros.
 */
double calcular_distancia(Cidade a, Cidade b);

/**
 * @brief Cria e preenche a matriz de distâncias entre todas as cidades.
 * 
 * @param cidades Array de cidades.
 * @param num_cidades Número total de cidades.
 * @return double** Ponteiro para a matriz de distâncias alocada.
 */
double** criar_matriz_distancias(Cidade *cidades, int num_cidades);

/**
 * @brief Libera a memória da matriz de distâncias.
 * 
 * @param matriz Matriz de distâncias.
 * @param num_cidades Número de cidades.
 */
void liberar_matriz_distancias(double **matriz, int num_cidades);

/**
 * @brief Imprime a lista de cidades.
 * 
 * @param cidades Array de cidades.
 * @param num_cidades Número de cidades.
 */
void imprimir_cidades(Cidade *cidades, int num_cidades);

/**
 * @brief Exporta a rota encontrada para arquivos compatíveis com Gnuplot.
 * 
 * Gera 'rota.dat' (coordenadas) e 'plot.gp' (script).
 * 
 * @param cidades Array de cidades.
 * @param num_cidades Número total de cidades.
 * @param tour Array com os índices das cidades na ordem visitada.
 */
void exportar_rota_gnuplot(Cidade *cidades, int num_cidades, int *tour);

#endif // CIDADES_H
