#include <stdio.h>

// Definição das constantes para o tamanho do tabuleiro e das habilidades
#define TAM_TABULEIRO 10
#define LINHAS_HABILIDADE 3
#define COLUNAS_HABILIDADE 5

int main() {
    // Declaração do tabuleiro 10x10
    int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO] = {0}; // Inicializa tudo com 0 (água)

    // Declaração das matrizes de habilidades (3x5 cada)
    int cone[LINHAS_HABILIDADE][COLUNAS_HABILIDADE];
    int cruz[LINHAS_HABILIDADE][COLUNAS_HABILIDADE];
    int octaedro[LINHAS_HABILIDADE][COLUNAS_HABILIDADE];

    // Construção da matriz de habilidade Cone usando loops aninhados e condicionais
    // O cone aponta para baixo, com o topo na linha 0, coluna 2 (centro), expandindo para baixo
    for (int i = 0; i < LINHAS_HABILIDADE; i++) {
        for (int j = 0; j < COLUNAS_HABILIDADE; j++) {
            if ((i == 0 && j == 2) ||  // Topo do cone
                (i == 1 && j >= 1 && j <= 3) ||  // Meio expandido
                (i == 2)) {  // Base completa
                cone[i][j] = 1;  // Área afetada
            } else {
                cone[i][j] = 0;  // Não afetada
            }
        }
    }

    // Construção da matriz de habilidade Cruz usando loops aninhados e condicionais
    // Cruz com centro na linha 1, coluna 2, afetando toda a linha do meio e toda a coluna do meio
    for (int i = 0; i < LINHAS_HABILIDADE; i++) {
        for (int j = 0; j < COLUNAS_HABILIDADE; j++) {
            if (i == 1 || j == 2) {  // Linha do meio ou coluna do meio
                cruz[i][j] = 1;  // Área afetada
            } else {
                cruz[i][j] = 0;  // Não afetada
            }
        }
    }

    // Construção da matriz de habilidade Octaedro usando loops aninhados e condicionais
    // Vista frontal de um octaedro, formando um losango com centro na linha 1, coluna 2
    for (int i = 0; i < LINHAS_HABILIDADE; i++) {
        for (int j = 0; j < COLUNAS_HABILIDADE; j++) {
            if ((i == 0 && j == 2) ||  // Topo
                (i == 1 && j >= 1 && j <= 3) ||  // Meio expandido
                (i == 2 && j == 2)) {  // Base
                octaedro[i][j] = 1;  // Área afetada
            } else {
                octaedro[i][j] = 0;  // Não afetada
            }
        }
    }

    // Simulação de colocação de navios no tabuleiro (exemplo simples, baseado no nível anterior)
    // Navios representados por 3
    // Exemplo: um navio horizontal na linha 1,colunas 0-2
    for (int j = 0; j < 3; j++) {   
        tabuleiro[1][j] = 3;
    }
    // Outro navio vertical na coluna 5, linhas 3-5
    for (int i = 3; i < 6; i++) {
        tabuleiro[i][5] = 3;
    }
    // Mais um navio para exemplo
    tabuleiro[7][7] = 3;
    tabuleiro[7][8] = 3;

    // Definição dos pontos de origem para as habilidades (definidos diretamente no código)
    // Ponto de origem é o centro da matriz de habilidade (linha 1, coluna 2 da matriz)
    int orig_cone_l = 2, orig_cone_c = 2;  // Centro em (2,2) no tabuleiro
    int orig_cruz_l = 5, orig_cruz_c = 5;  // Centro em (5,5)
    int orig_octaedro_l = 8, orig_octaedro_c = 8;  // Centro em (8,8)

    // Função auxiliar para sobrepor uma habilidade no tabuleiro
    // Recebe a matriz de habilidade, o ponto de origem e o tabuleiro
    void sobreporHabilidade(int habilidade[LINHAS_HABILIDADE][COLUNAS_HABILIDADE], int orig_l, int orig_c, int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO]) {
        for (int i = 0; i < LINHAS_HABILIDADE; i++) {
            for (int j = 0; j < COLUNAS_HABILIDADE; j++) {
                if (habilidade[i][j] == 1) {  // Se a posição na habilidade é afetada
                    // Calcula a posição no tabuleiro: orig_l -1 + i (ajuste para centrar), orig_c -2 + j
                    int tab_l = orig_l - 1 + i;
                    int tab_c = orig_c - 2 + j;
                    // Verifica se está dentro dos limites do tabuleiro
                    if (tab_l >= 0 && tab_l < TAM_TABULEIRO && tab_c >= 0 && tab_c < TAM_TABULEIRO) {
                        // Marca a área afetada com 5 (sobrepondo qualquer valor existente, incluindo navios)
                        tabuleiro[tab_l][tab_c] = 5;
                    }
                }
            }
        }
    }

    // Sobreposição das habilidades no tabuleiro
    sobreporHabilidade(cone, orig_cone_l, orig_cone_c, tabuleiro);
    sobreporHabilidade(cruz, orig_cruz_l, orig_cruz_c, tabuleiro);
    sobreporHabilidade(octaedro, orig_octaedro_l, orig_octaedro_c, tabuleiro);

    // Exibição do tabuleiro no console
    // Usa '~' para água (0), 'N' para navio (3), 'X' para área afetada (5)
    printf("Tabuleiro com habilidades especiais:\n");
    for (int i = 0; i < TAM_TABULEIRO; i++) {
        for (int j = 0; j < TAM_TABULEIRO; j++) {
            if (tabuleiro[i][j] == 0) {
                printf("~ ");
            } else if (tabuleiro[i][j] == 3) {
                printf("N ");
            } else if (tabuleiro[i][j] == 5) {
                printf("X ");
            }
        }
        printf("\n");
    }

    return 0;
}
