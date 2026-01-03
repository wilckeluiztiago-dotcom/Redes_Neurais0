/**
 * @file metropolis.c
 * @author Luiz Tiago Wilcke
 * @brief Implementação avançada do algoritmo de Metropolis com Reaquecimento.
 */

#include "metropolis.h"
#include "utilitarios.h"
#include <stdio.h>
#include <math.h>

ResultadoMetropolis executar_metropolis(RedeHopfield *rede, double **distancias, ConfigMetropolis config) {
    
    double temperatura = config.temp_inicial;
    double energia_atual = calcular_energia_total(rede, distancias);
    int N = rede->num_cidades;
    
    // Controle de Estagnação para Reaquecimento
    double energia_anterior = energia_atual;
    int contador_estagnacao = 0;
    int limite_estagnacao = 20; // Número de passos de temperatura sem melhora significativa
    
    printf("Iniciando Metropolis (Avançado)...\n");
    if(config.log_file) fprintf(config.log_file, "Iteracao,Temperatura,Energia\n");

    int iteracao = 0;
    while (temperatura > config.temp_final) {
        int trocas_aceitas = 0;
        
        for (int k = 0; k < config.iteracoes_por_temp; k++) {
            // Seleciona duas colunas (posições na rota) para trocar (Swap)
            int p1 = gerar_aleatorio_inteiro(0, N - 1);
            int p2 = gerar_aleatorio_inteiro(0, N - 1);
            while(p1 == p2) p2 = gerar_aleatorio_inteiro(0, N - 1);

            // Encontrar as cidades nessas posições (O(N) - aceitável para N=15)
            int c1 = -1, c2 = -1;
            for(int r=0; r<N; r++) {
                if(rede->neuronios[r][p1]) c1 = r;
                if(rede->neuronios[r][p2]) c2 = r;
            }

            if(c1 == -1 || c2 == -1) {
                // Estado inválido detectado (não deveria acontecer com init válido e swaps)
                // Fallback para comportamento antigo ou apenas ignorar
                continue;
            }

            // Realiza a troca (Swap)
            rede->neuronios[c1][p1] = 0;
            rede->neuronios[c1][p2] = 1;
            rede->neuronios[c2][p2] = 0;
            rede->neuronios[c2][p1] = 1;
            
            // Calcula nova energia
            double nova_energia = calcular_energia_total(rede, distancias);
            double delta_e = nova_energia - energia_atual;
            
            int aceitar = 0;
            if (delta_e < 0) {
                aceitar = 1;
            } else {
                double prob = exp(-delta_e / temperatura);
                if (gerar_aleatorio_uniforme() < prob) {
                    aceitar = 1;
                }
            }
            
            if (aceitar) {
                energia_atual = nova_energia;
                trocas_aceitas++;
            } else {
                // Desfaz a mudança (Swap back)
                rede->neuronios[c1][p1] = 1;
                rede->neuronios[c1][p2] = 0;
                rede->neuronios[c2][p2] = 1;
                rede->neuronios[c2][p1] = 0;
            }
        }
        
        // Logging
        if (config.log_file) {
            fprintf(config.log_file, "%d,%.6f,%.6f\n", iteracao, temperatura, energia_atual);
        }
        
        // Lógica de Reaquecimento (Reheating)
        if (config.reaquecimento) {
            if (fabs(energia_atual - energia_anterior) < 1e-4) {
                contador_estagnacao++;
            } else {
                contador_estagnacao = 0;
            }
            energia_anterior = energia_atual;

            if (contador_estagnacao > limite_estagnacao) {
                printf("[Reaquecimento] Estagnação detectada. Aumentando temperatura.\n");
                temperatura *= 1.5; // Aumenta a temperatura
                if (temperatura > config.temp_inicial) temperatura = config.temp_inicial;
                contador_estagnacao = 0;
            }
        }

        // Resfriamento
        temperatura *= config.taxa_resfriamento;
        iteracao++;
        
        if (iteracao % 50 == 0) {
            printf("Iter: %4d | Temp: %.4f | Energia: %.4f | Aceitas: %d\n", 
                   iteracao, temperatura, energia_atual, trocas_aceitas);
        }
    }
    
    printf("Metropolis Finalizado.\n");
    
    ResultadoMetropolis resultado;
    resultado.energia_final = energia_atual;
    resultado.iteracoes_total = iteracao;
    resultado.temperatura_final = temperatura;
    
    return resultado;
}
