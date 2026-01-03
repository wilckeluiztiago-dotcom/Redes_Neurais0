# Problema do Caixeiro Viajante (TSP) com Rede Neural de Hopfield e Metropolis

**Autor:** Luiz Tiago Wilcke
**Linguagem:** C
**Estado:** Paraná, Brasil

## Visão Geral
Este projeto implementa uma solução avançada e complexa para o Problema do Caixeiro Viajante (Travelng Salesman Problem - TSP), focado em 15 cidades do estado do Paraná. A abordagem utilizada combina a arquitetura da **Rede Neural de Hopfield** para a representação do problema de otimização combinatória com a dinâmica estocástica do **Algoritmo de Metropolis** (Simulated Annealing) com reaquecimento adaptativo para escapar de mínimos locais.

## Funcionalidades Avançadas
Além do solver básico, esta versão "Scientific Computing" inclui:
1.  **Simulated Annealing com Reaquecimento (Reheating)**: O sistema detecta estagnação na energia e aumenta automaticamente a temperatura para explorar novos estados.
2.  **Exportação de Dados para Análise (CSV)**: Gera logs de `Temperatura vs Energia` para plotar curvas de convergência.
3.  **Visualização Automática (Gnuplot)**: Gera scripts (`plot.gp` e `rota.dat`) para visualizar o trajeto no mapa do Paraná.
4.  **Interface de Linha de Comando (CLI)**: Controle total dos parâmetros de simulação via flags.

## Estrutura do Projeto (Módulos em C)
- **`src/main.c`**: Orquestrador com parser de argumentos CLI.
- **`src/hopfield.c/h`**: Rede Neural e função de energia complexa.
- **`src/metropolis.c/h`**: Algoritmo estocástico com lógica de reaquecimento.
- **`src/cidades.c/h`**: Dados geográficos e gerador de scripts Gnuplot.
- **`src/utilitarios.c/h`**: RNG de alta qualidade e métricas.

## Compilação
Execute o comando `make` na raiz do projeto:
```bash
make
```

## Como Executar (Modo Avançado)
O programa suporta várias flags para experimentação científica:

### Exemplo Completo
Rodar com reaquecimento, log ativado e 2000 iterações por temperatura:
```bash
./tsp_hopfield --reheat --log --iter 2000 --temp 500
```

### Opções Disponíveis
| Flag | Descrição | Default |
|------|-----------|---------|
| `--iter <N>` | Número de iterações por nível de temperatura | 50*N² |
| `--temp <T>` | Temperatura inicial | 100.0 |
| `--decay <D>` | Taxa de resfriamento (0.0 a 1.0) | 0.90 |
| `--reheat` | Ativa o reaquecimento adaptativo | Desativado |
| `--log` | Gera arquivo `evolucao.csv` | Desativado |

## Visualização dos Resultados
Após encontrar uma solução válida, o programa gera `rota.dat` e `plot.gp`.
Para visualizar o gráfico (requer Gnuplot instalado):
```bash
gnuplot plot.gp
```

## Licença
Este código é de autoria de **Luiz Tiago Wilcke**.
