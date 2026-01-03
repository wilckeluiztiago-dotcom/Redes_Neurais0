/**
 * @file main.c
 * @author Luiz Tiago Wilcke
 * @brief Programa avançado TSP Hopfield-Metropolis (CLI, CSV, Gnuplot).
 */

#include "cidades.h"
#include "hopfield.h"
#include "metropolis.h"
#include "utilitarios.h"
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>

void exibir_ajuda(char *nome_prog) {
    printf("Uso: %s [opções]\n", nome_prog);
    printf("Opções:\n");
    printf("  --iter <N>       Número de iterações por temperatura (default: dependente de N)\n");
    printf("  --temp <T>       Temperatura inicial (default: 100.0)\n");
    printf("  --decay <D>      Taxa de resfriamento (default: 0.90)\n");
    printf("  --reheat         Ativar reaquecimento adaptativo\n");
    printf("  --log            Gerar log CSV (evolucao.csv)\n");
    printf("  --help           Exibir esta ajuda\n");
}

int main(int argc, char *argv[]) {
    // Configurações Padrão
    ConfigMetropolis config;
    config.temp_inicial = 100.0;
    config.temp_final = 0.01;
    config.taxa_resfriamento = 0.90;
    config.iteracoes_por_temp = 0; // Calculado depois
    config.reaquecimento = 0;
    config.log_file = NULL;

    int log_habilitado = 0;

    // Parsing de Argumentos (CLI)
    static struct option long_options[] = {
        {"iter", required_argument, 0, 'i'},
        {"temp", required_argument, 0, 't'},
        {"decay", required_argument, 0, 'd'},
        {"reheat", no_argument, 0, 'r'},
        {"log", no_argument, 0, 'l'},
        {"help", no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };

    int opt_idx = 0;
    int c;
    while ((c = getopt_long(argc, argv, "i:t:d:rlh", long_options, &opt_idx)) != -1) {
        switch (c) {
            case 'i': config.iteracoes_por_temp = atoi(optarg); break;
            case 't': config.temp_inicial = atof(optarg); break;
            case 'd': config.taxa_resfriamento = atof(optarg); break;
            case 'r': config.reaquecimento = 1; break;
            case 'l': log_habilitado = 1; break;
            case 'h': exibir_ajuda(argv[0]); return 0;
            default: exibir_ajuda(argv[0]); return 1;
        }
    }

    printf("============================================================\n");
    printf("   TSP Avançado (Hopfield-Metropolis)\n");
    printf("   Autor: Luiz Tiago Wilcke\n");
    printf("============================================================\n");

    inicializar_semente_aleatoria();

    Cidade *cidades = NULL;
    int num_cidades = 0;

    // 1. Inicializar Cidades
    inicializar_cidades(&cidades, &num_cidades);
    imprimir_cidades(cidades, num_cidades);

    // Ajuste de iterações padrão se não fornecido
    if (config.iteracoes_por_temp == 0) {
        config.iteracoes_por_temp = 50 * num_cidades * num_cidades;
    }

    printf("Configuração:\n");
    printf("- Temp Inicial: %.2f\n", config.temp_inicial);
    printf("- Taxa Decay: %.4f\n", config.taxa_resfriamento);
    printf("- Iterações/Temp: %d\n", config.iteracoes_por_temp);
    printf("- Reaquecimento: %s\n", config.reaquecimento ? "ATIVADO" : "DESATIVADO");

    if (log_habilitado) {
        config.log_file = fopen("evolucao.csv", "w");
        if (!config.log_file) perror("Falha ao criar log CSV");
        else printf("- Log: evolucao.csv\n");
    }

    // 2. Calcular Distancias
    double **distancias = criar_matriz_distancias(cidades, num_cidades);

    // 3. Execução
    int MAX_TENTATIVAS = 10;
    int *melhor_tour = (int *)malloc(num_cidades * sizeof(int));
    double menor_distancia = 1e9;
    int encontrou_solucao = 0;

    // Arquivo de Resultados da Sessão
    FILE *f_res = fopen("resultados.csv", "w");
    if (f_res) {
        fprintf(f_res, "Tentativa,Status,Distancia(km),Energia,Iteracoes,TempFinal\n");
    } else {
        perror("Erro ao criar resultados.csv");
    }

    printf("\n%-10s | %-15s | %-12s | %-12s | %-10s\n", 
           "Tentativa", "Status", "Dist(km)", "Energia", "Iteracoes");
    printf("--------------------------------------------------------------------------\n");

    for (int tentativa = 1; tentativa <= MAX_TENTATIVAS; tentativa++) {
        
        RedeHopfield *rede = criar_rede(num_cidades);
        inicializar_estados_aleatorios(rede);
        
        double tempo_inicio = obter_tempo_atual();
        ResultadoMetropolis res = executar_metropolis(rede, distancias, config);
        double tempo_fim = obter_tempo_atual();
        double duracao = tempo_fim - tempo_inicio;

        int *tour = (int *)malloc(num_cidades * sizeof(int));
        int validade = extrair_tour(rede, tour);
        
        double dist = 0.0;
        char status_str[20];

        if (validade) {
            strcpy(status_str, "VALIDO");
            for (int i = 0; i < num_cidades; i++) {
                int prox = (i + 1) % num_cidades;
                dist += distancias[tour[i]][tour[prox]];
            }
            
            if (dist < menor_distancia) {
                menor_distancia = dist;
                encontrou_solucao = 1;
                for(int k=0; k<num_cidades; k++) melhor_tour[k] = tour[k];
            }
        } else {
            strcpy(status_str, "INVALIDO");
            dist = -1.0;
        }

        // Output Tabela Console (Resuma da Tentativa)
        printf("%-10d | %-15s | %-12.4f | %-12.4f | %-10d\n", 
               tentativa, status_str, dist, res.energia_final, res.iteracoes_total);

        // Output CSV
        if (f_res) {
            fprintf(f_res, "%d,%s,%.4f,%.4f,%d,%.6f\n", 
                    tentativa, status_str, dist, res.energia_final, res.iteracoes_total, res.temperatura_final);
        }
        
        free(tour);
        liberar_rede(rede);
        
        // Pequena pausa visual se desejar, ou apenas deixar rolar
    }

    if (f_res) fclose(f_res);
    
    if (config.log_file) fclose(config.log_file);

    printf("\n============================================================\n");
    if (encontrou_solucao) {
        printf("MELHOR SOLUÇÃO GERAL:\n");
        printf("Distância Total: %.4f km\n", menor_distancia);
        exportar_rota_gnuplot(cidades, num_cidades, melhor_tour);
    } else {
        printf("Nenhuma solução válida encontrada.\n");
    }
    printf("============================================================\n");

    free(melhor_tour);
    liberar_matriz_distancias(distancias, num_cidades);
    liberar_cidades(cidades);

    return 0;
}
