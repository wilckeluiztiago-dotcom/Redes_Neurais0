/**
 * @file cidades.c
 * @author Luiz Tiago Wilcke
 * @brief Implementação das funções de cidades, cálculo de distâncias e exportação.
 */

#include "cidades.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define RAIO_TERRA 6371.0 // Raio médio da Terra em km

void inicializar_cidades(Cidade **cidades, int *num_cidades) {
    *num_cidades = 15;
    *cidades = (Cidade *)malloc(*num_cidades * sizeof(Cidade));

    if (*cidades == NULL) {
        fprintf(stderr, "Erro de alocação de memória para cidades.\n");
        exit(1);
    }

    // Dados de cidades do Paraná (Latitude, Longitude)
    struct temp_cidade {
        char nome[MAX_NOME_CIDADE];
        double lat;
        double lon;
    };

    struct temp_cidade dados[] = {
        {"Curitiba", -25.4284, -49.2733},
        {"Londrina", -23.3045, -51.1696},
        {"Maringá", -23.4210, -51.9331},
        {"Foz do Iguaçu", -25.5163, -54.5854},
        {"Cascavel", -24.9573, -53.4590},
        {"Ponta Grossa", -25.0994, -50.1583},
        {"Guarapuava", -25.3854, -51.4646},
        {"Paranaguá", -25.5205, -48.5095},
        {"Apucarana", -23.5505, -51.4623},
        {"Toledo", -24.7259, -53.7431},
        {"Campo Mourão", -24.0450, -52.3780},
        {"Umuarama", -23.7660, -53.3240},
        {"Francisco Beltrão", -26.0770, -53.0560},
        {"Pato Branco", -26.2270, -52.6710},
        {"Cianorte", -23.6550, -52.6070}
    };

    for (int i = 0; i < *num_cidades; i++) {
        (*cidades)[i].id = i;
        strcpy((*cidades)[i].nome, dados[i].nome);
        (*cidades)[i].latitude = dados[i].lat;
        (*cidades)[i].longitude = dados[i].lon;
    }
}

void liberar_cidades(Cidade *cidades) {
    free(cidades);
}

static double para_radianos(double grau) {
    return grau * M_PI / 180.0;
}

double calcular_distancia(Cidade a, Cidade b) {
    double dLat = para_radianos(b.latitude - a.latitude);
    double dLon = para_radianos(b.longitude - a.longitude);
    double lat1 = para_radianos(a.latitude);
    double lat2 = para_radianos(b.latitude);

    double val_a = sin(dLat / 2) * sin(dLat / 2) +
                   sin(dLon / 2) * sin(dLon / 2) * cos(lat1) * cos(lat2);
    double c = 2 * atan2(sqrt(val_a), sqrt(1 - val_a));
    
    return RAIO_TERRA * c;
}

double** criar_matriz_distancias(Cidade *cidades, int num_cidades) {
    double **matriz = (double **)malloc(num_cidades * sizeof(double *));
    if (matriz == NULL) exit(1);

    for (int i = 0; i < num_cidades; i++) {
        matriz[i] = (double *)malloc(num_cidades * sizeof(double));
        if (matriz[i] == NULL) exit(1);
        for (int j = 0; j < num_cidades; j++) {
            if (i == j) {
                matriz[i][j] = 0.0;
            } else {
                matriz[i][j] = calcular_distancia(cidades[i], cidades[j]);
            }
        }
    }
    return matriz;
}

void liberar_matriz_distancias(double **matriz, int num_cidades) {
    for (int i = 0; i < num_cidades; i++) {
        free(matriz[i]);
    }
    free(matriz);
}

void imprimir_cidades(Cidade *cidades, int num_cidades) {
    printf("--- Cidades do Paraná Carregadas ---\n");
    for (int i = 0; i < num_cidades; i++) {
        printf("%2d. %-20s (%.4f, %.4f)\n", 
               cidades[i].id + 1, cidades[i].nome, cidades[i].latitude, cidades[i].longitude);
    }
    printf("------------------------------------\n");
}

void exportar_rota_gnuplot(Cidade *cidades, int num_cidades, int *tour) {
    printf("Exportando rota para Gnuplot...\n");
    
    // 1. Arquivo de Dados (lat, lon, nome)
    FILE *f_dat = fopen("rota.dat", "w");
    if (!f_dat) {
        perror("Erro ao abrir rota.dat");
        return;
    }
    
    // Escrever cidades na ordem do tour
    for (int i = 0; i < num_cidades; i++) {
        int id = tour[i];
        fprintf(f_dat, "%.6f %.6f \"%s\"\n", cidades[id].longitude, cidades[id].latitude, cidades[id].nome);
    }
    // Fechar ciclo (voltar ao início)
    int inicio = tour[0];
    fprintf(f_dat, "%.6f %.6f \"%s\"\n", cidades[inicio].longitude, cidades[inicio].latitude, cidades[inicio].nome);
    
    fclose(f_dat);
    
    // 2. Script Gnuplot
    FILE *f_gp = fopen("plot.gp", "w");
    if (!f_gp) {
        perror("Erro ao abrir plot.gp");
        return;
    }
    
    fprintf(f_gp, "set title 'Rota Otimizada TSP - Paraná' font ',14'\n");
    fprintf(f_gp, "set xlabel 'Longitude'\n");
    fprintf(f_gp, "set ylabel 'Latitude'\n");
    fprintf(f_gp, "set grid\n");
    // Ajustar range se necessário, ou deixar autoscale
    fprintf(f_gp, "plot 'rota.dat' using 1:2 with lines lw 2 lc rgb 'blue' title 'Rota', \\\n");
    fprintf(f_gp, "     'rota.dat' using 1:2:3 with labels offset 0,1 font ',8' notitle, \\\n");
    fprintf(f_gp, "     'rota.dat' using 1:2 with points pt 7 ps 1.5 lc rgb 'red' notitle\n");
    fprintf(f_gp, "pause -1\n"); // Manter janela aberta
    
    fclose(f_gp);
    printf("Arquivos 'rota.dat' e 'plot.gp' gerados com sucesso.\n");
    printf("Para visualizar (se tiver gnuplot instalado): gnuplot plot.gp\n");
}
