#include <stdio.h>
#include <locale.h>
#include <windows.h> 
#define TAMANHO 10

// Inicializa o tabuleiro com 0 (água)
void inicializarTabuleiro(int tabuleiro[TAMANHO][TAMANHO]) {
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            tabuleiro[i][j] = 0;
        }
    }
}

// Exibe o tabuleiro com cabeçalho alinhado
void exibirTabuleiro(int tabuleiro[TAMANHO][TAMANHO]) {
    printf("\n --- TABULEIRO BATALHA NAVAL --- \n\n");
    printf("    "); // espaço para alinhar com números das linhas
    for (int j = 0; j < TAMANHO; j++) {
        printf("%2c ", 'A' + j);
    }
    printf("\n");

    for (int i = 0; i < TAMANHO; i++) {
        printf("%2d | ", i);
        for (int j = 0; j < TAMANHO; j++) {
            printf("%2d ", tabuleiro[i][j]);
        }
        printf("\n");
    }
    printf("\n---------------------------------------------\n");
}

// Posiciona 4 navios: 2 retos e 2 diagonais
void posicionarNavios(int tabuleiro[TAMANHO][TAMANHO]) {
    // --- Nível Novato: uso de vetores ---
    int navioHorizontal[3] = {3, 3, 3};
    int navioVertical[3] = {3, 3, 3};

    // Posiciona o navio horizontal (linha 1, colunas 1 a 3)
    for (int j = 0; j < 3; j++) {
        tabuleiro[1][1 + j] = navioHorizontal[j];
    }

    // Posiciona o navio vertical (coluna 6, linhas 4 a 6)
    for (int i = 0; i < 3; i++) {
        tabuleiro[4 + i][6] = navioVertical[i];
    }

    // --- Nível Aventureiro: navios diagonais ---
    tabuleiro[3][3] = 3;
    tabuleiro[4][4] = 3;
    tabuleiro[5][5] = 3;

    tabuleiro[2][7] = 3;
    tabuleiro[3][6] = 3;
    tabuleiro[4][5] = 3;
}

// Aplica habilidade em forma de CONE
void aplicarCone(int tabuleiro[TAMANHO][TAMANHO], int x, int y) {
    printf("... Aplicando CONE em (%d, %d) ...\n", x, y);

    int cone[5][5];
    // Gera dinamicamente a forma do cone (ponta para baixo)
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if ((i == 0 && j == 2) ||
                (i == 1 && j >= 1 && j <= 3) ||
                (i == 2) )
                cone[i][j] = 1;
            else
                cone[i][j] = 0;
        }
    }

    int x_topo = x;
    int y_centro = y;

    // Sobrepõe o cone no tabuleiro
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (cone[i][j] == 1) {
                int linha = x_topo + i;
                int coluna = y_centro + (j - 2);

                if (linha >= 0 && linha < TAMANHO && coluna >= 0 && coluna < TAMANHO) {
                    if (tabuleiro[linha][coluna] == 0)
                        tabuleiro[linha][coluna] = 5;
                }
            }
        }
    }
}

// Aplica habilidade em forma de CRUZ
void aplicarCruz(int tabuleiro[TAMANHO][TAMANHO], int x, int y) {
    printf("... Aplicando CRUZ em (%d, %d) ...\n", x, y);

    int cruz[5][5];
    // Gera dinamicamente a cruz
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (i == 2 || j == 2)
                cruz[i][j] = 1;
            else
                cruz[i][j] = 0;
        }
    }

    // Sobrepõe a cruz no tabuleiro
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (cruz[i][j] == 1) {
                int linha = x + (i - 2);
                int coluna = y + (j - 2);

                if (linha >= 0 && linha < TAMANHO && coluna >= 0 && coluna < TAMANHO) {
                    if (tabuleiro[linha][coluna] == 0)
                        tabuleiro[linha][coluna] = 5;
                }
            }
        }
    }
}

// Aplica habilidade em forma de OCTAEDRO (losango)
void aplicarOctaedro(int tabuleiro[TAMANHO][TAMANHO], int x, int y) {
    printf("... Aplicando OCTAEDRO em (%d, %d) ...\n", x, y);

    int octaedro[5][5];
    // Gera dinamicamente o losango
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if ((i == 0 && j == 2) ||
                (i == 1 && j >= 1 && j <= 3) ||
                (i == 2) ||
                (i == 3 && j >= 1 && j <= 3) ||
                (i == 4 && j == 2))
                octaedro[i][j] = 1;
            else
                octaedro[i][j] = 0;
        }
    }

    // Sobrepõe o octaedro no tabuleiro
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (octaedro[i][j] == 1) {
                int linha = x + (i - 2);
                int coluna = y + (j - 2);

                if (linha >= 0 && linha < TAMANHO && coluna >= 0 && coluna < TAMANHO) {
                    if (tabuleiro[linha][coluna] == 0)
                        tabuleiro[linha][coluna] = 5;
                }
            }
        }
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "Portuguese_Brazilian_utf8");
    int tabuleiro[TAMANHO][TAMANHO];

    inicializarTabuleiro(tabuleiro);
    posicionarNavios(tabuleiro);

    exibirTabuleiro(tabuleiro);

    // Aplicando habilidades (Desafio Mestre)
    aplicarCone(tabuleiro, 0, 8); 
    aplicarCruz(tabuleiro, 8, 2);
    aplicarOctaedro(tabuleiro, 7, 8);

    printf("Legenda: 0=Água, 3=Navio, 5=Efeito de Habilidade\n");
    exibirTabuleiro(tabuleiro);

    return 0;
}
