/**
 * @file hopfield.c
 * @author Luiz Tiago Wilcke
 * @brief Implementação da Rede Neural de Hopfield.
 */

#include "hopfield.h"
#include "utilitarios.h"
#include <stdio.h>
#include <stdlib.h>

RedeHopfield* criar_rede(int num_cidades) {
    RedeHopfield *rede = (RedeHopfield *)malloc(sizeof(RedeHopfield));
    if (!rede) exit(1);

    rede->num_cidades = num_cidades;
    rede->neuronios = (int **)malloc(num_cidades * sizeof(int *));
    if (!rede->neuronios) exit(1);

    for (int i = 0; i < num_cidades; i++) {
        rede->neuronios[i] = (int *)calloc(num_cidades, sizeof(int)); // Inicia com 0
    }

    // Parâmetros Ajustados para Forçar Convergência
    rede->param_A = 20000.0;
    rede->param_B = 20000.0;
    rede->param_C = 200.0; 
    rede->param_D = 100.0; // Distância tem peso menor para garantir validade primeiro

    return rede;
}

void liberar_rede(RedeHopfield *rede) {
    if (rede) {
        for (int i = 0; i < rede->num_cidades; i++) {
            free(rede->neuronios[i]);
        }
        free(rede->neuronios);
        free(rede);
    }
}

void inicializar_estados_aleatorios(RedeHopfield *rede) {
    int N = rede->num_cidades;
    
    // Iniciar com tudo zero
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            rede->neuronios[i][j] = 0;
        }
    }

    // Criar um vetor de permutação aleatória
    int *perm = (int *)malloc(N * sizeof(int));
    for(int i=0; i<N; i++) perm[i] = i;

    // Shuffle Fisher-Yates
    for (int i = N - 1; i > 0; i--) {
        int j = gerar_aleatorio_inteiro(0, i);
        int temp = perm[i];
        perm[i] = perm[j];
        perm[j] = temp;
    }

    // Preencher a matriz: Coluna j tem a cidade perm[j]
    for (int j = 0; j < N; j++) {
        int cidade = perm[j];
        rede->neuronios[cidade][j] = 1;
    }
    
    free(perm);
}

void copiar_rede(RedeHopfield *dest, RedeHopfield *src) {
    if (dest->num_cidades != src->num_cidades) return;
    for (int i = 0; i < src->num_cidades; i++) {
        for (int j = 0; j < src->num_cidades; j++) {
            dest->neuronios[i][j] = src->neuronios[i][j];
        }
    }
}

double calcular_energia_total(RedeHopfield *rede, double **distancias) {
    double energia = 0.0;
    int N = rede->num_cidades;

    // Termo A: Apenas uma cidade por linha
    double soma_A = 0.0;
    for (int x = 0; x < N; x++) {
        double soma_linha = 0.0;
        for (int i = 0; i < N; i++) {
            soma_linha += rede->neuronios[x][i];
        }
        soma_A += (soma_linha - 1) * (soma_linha - 1);
    }
    
    // Termo B: Apenas uma cidade por coluna (posição)
    double soma_B = 0.0;
    for (int i = 0; i < N; i++) {
        double soma_coluna = 0.0;
        for (int x = 0; x < N; x++) {
            soma_coluna += rede->neuronios[x][i];
        }
        soma_B += (soma_coluna - 1) * (soma_coluna - 1);
    }

    // Termo D (Data/Distance): Minimizar distância do trajeto
    // Somatório de d_xy * V_xi * (V_y,i+1 + V_y,i-1)
    double soma_D = 0.0;
    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            if (x == y) continue;
            for (int i = 0; i < N; i++) {
                int prox = (i + 1) % N;
                int ant = (i - 1 + N) % N;
                
                // Se a cidade x está na posição i, e a cidade y está na posição i+1 ou i-1
                if (rede->neuronios[x][i]) {
                    if (rede->neuronios[y][prox]) {
                        soma_D += distancias[x][y];
                    }
                    // Nota: incluir o termo anterior duplica a contagem se percorrermos tudo,
                    // mas a fórmula geralmente inclui ambos. Vamos contar apenas i+1 para simplificar e não duplicar,
                    // ou dividir por 2. A fórmula simétrica conta arestas.
                    // Vamos somar apenas i+1, cobrindo todo o ciclo.
                }
            }
        }
    }

    energia = (rede->param_A / 2.0) * soma_A + 
              (rede->param_B / 2.0) * soma_B + 
              (rede->param_D / 2.0) * soma_D;
              
    return energia;
}

int extrair_tour(RedeHopfield *rede, int *tour) {
    int N = rede->num_cidades;
    // Verifica se é uma matriz de permutação válida
    // Cada coluna deve ter exatamente um 1
    // Cada linha deve ter exatamente um 1
    
    // Simplificação: Pegar o max de cada coluna
    for (int i = 0; i < N; i++) {
        int cidade_encontrada = -1;
        int contagem = 0;
        for (int x = 0; x < N; x++) {
            if (rede->neuronios[x][i] == 1) {
                cidade_encontrada = x;
                contagem++;
            }
        }
        if (contagem != 1) return 0; // Coluna inválida
        tour[i] = cidade_encontrada;
    }
    
    // Verifica linhas
    int *cidades_visitadas = (int *)calloc(N, sizeof(int));
    for (int i = 0; i < N; i++) {
        cidades_visitadas[tour[i]]++;
    }
    
    for (int i = 0; i < N; i++) {
        if (cidades_visitadas[i] != 1) {
            free(cidades_visitadas);
            return 0; // Cidade visitada mais de uma vez ou não visitada
        }
    }
    free(cidades_visitadas);
    return 1;
}
