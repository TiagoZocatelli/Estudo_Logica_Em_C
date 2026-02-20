#include <stdio.h>
#include <string.h>

void movimentoTorre(int casas, const char *direcao) {
    for (int i = 1; i <= casas; i++) {
        printf("Torre: %s, casa %d\n", direcao, i);
    }
}

void movimentoBispo(int casas, const char *diag) {
    int i = 1;
    while (i <= casas) {
        printf("Bispo: %s, casa %d\n", diag, i);
        i++;
    }
}

void movimentoRainha(int casas, const char *direcao) {
    int i = 1;
    do {
        printf("Rainha: %s, casa %d\n", direcao, i);
        i++;
    } while (i <= casas);
}

void movimentoCavalo(const char *mov) {
    if (strcmp(mov, "CD") == 0) {          // Cima Cima Direita
        printf("Cavalo: Cima\n");
        printf("Cavalo: Cima\n");
        printf("Cavalo: Direita\n");
    } else if (strcmp(mov, "CE") == 0) {   // Cima Cima Esquerda
        printf("Cavalo: Cima\n");
        printf("Cavalo: Cima\n");
        printf("Cavalo: Esquerda\n");
    } else if (strcmp(mov, "BD") == 0) {   // Baixo Baixo Direita
        printf("Cavalo: Baixo\n");
        printf("Cavalo: Baixo\n");
        printf("Cavalo: Direita\n");
    } else if (strcmp(mov, "BE") == 0) {   // Baixo Baixo Esquerda
        printf("Cavalo: Baixo\n");
        printf("Cavalo: Baixo\n");
        printf("Cavalo: Esquerda\n");
    } else if (strcmp(mov, "DC") == 0) {   // Direita Direita Cima
        printf("Cavalo: Direita\n");
        printf("Cavalo: Direita\n");
        printf("Cavalo: Cima\n");
    } else if (strcmp(mov, "DB") == 0) {   // Direita Direita Baixo
        printf("Cavalo: Direita\n");
        printf("Cavalo: Direita\n");
        printf("Cavalo: Baixo\n");
    } else if (strcmp(mov, "EC") == 0) {   // Esquerda Esquerda Cima
        printf("Cavalo: Esquerda\n");
        printf("Cavalo: Esquerda\n");
        printf("Cavalo: Cima\n");
    } else if (strcmp(mov, "EB") == 0) {   // Esquerda Esquerda Baixo
        printf("Cavalo: Esquerda\n");
        printf("Cavalo: Esquerda\n");
        printf("Cavalo: Baixo\n");
    } else {
        printf("Movimento do cavalo invalido!\n");
    }
}

int main() {
    int peca = 0;
    int casas = 0;
    char direcao[20];

    printf("Escolha a peca:\n");
    printf("1 - Torre\n");
    printf("2 - Bispo\n");
    printf("3 - Rainha\n");
    printf("4 - Cavalo\n");
    printf("Opcao: ");
    scanf("%d", &peca);

    switch (peca) {
        case 1: // Torre
            printf("Direcao (cima, baixo, esquerda, direita): ");
            scanf("%19s", direcao);

            printf("Quantas casas? ");
            scanf("%d", &casas);

            movimentoTorre(casas, direcao);
            break;

        case 2: // Bispo
            printf("Diagonal (cima_direita, cima_esquerda, baixo_direita, baixo_esquerda): ");
            scanf("%19s", direcao);

            printf("Quantas casas? ");
            scanf("%d", &casas);

            movimentoBispo(casas, direcao);
            break;

        case 3: // Rainha
            printf("Direcao (cima, baixo, esquerda, direita, cima_direita, cima_esquerda, baixo_direita, baixo_esquerda): ");
            scanf("%19s", direcao);

            printf("Quantas casas? ");
            scanf("%d", &casas);

            movimentoRainha(casas, direcao);
            break;

        case 4: // Cavalo
            printf("Movimento (CD, CE, BD, BE, DC, DB, EC, EB): ");
            scanf("%19s", direcao);

            movimentoCavalo(direcao);
            break;

        default:
            printf("Opcao invalida!\n");
            break;
    }

    return 0;
}
