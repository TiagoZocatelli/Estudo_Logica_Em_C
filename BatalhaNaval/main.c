#include <stdio.h>

#define TAM 10
#define AGUA 0
#define PARTE_NAVIO 3

void inicializarTabuleiro(int tabuleiro[TAM][TAM]) {
    for (int y = 0; y < TAM; y++) {
        for (int x = 0; x < TAM; x++) {
            tabuleiro[y][x] = AGUA;
        }
    }
}

int colocarNavioHorizontal(int tabuleiro[TAM][TAM], int x, int y, int tamanho) {
    if (x < 0 || y < 0 || y >= TAM || x + tamanho > TAM) return 0;

    for (int i = 0; i < tamanho; i++) {
        if (tabuleiro[y][x + i] != AGUA) return 0;
    }

    for (int i = 0; i < tamanho; i++) {
        tabuleiro[y][x + i] = PARTE_NAVIO;
    }

    return 1;
}

int colocarNavioVertical(int tabuleiro[TAM][TAM], int x, int y, int tamanho) {
    if (x < 0 || y < 0 || x >= TAM || y + tamanho > TAM) return 0;

    for (int i = 0; i < tamanho; i++) {
        if (tabuleiro[y + i][x] != AGUA) return 0;
    }

    for (int i = 0; i < tamanho; i++) {
        tabuleiro[y + i][x] = PARTE_NAVIO;
    }

    return 1;
}

int colocarDiagonalPrincipalInteira(int tabuleiro[TAM][TAM]) {
    for (int i = 0; i < TAM; i++) {
        if (tabuleiro[i][i] != AGUA) return 0;
    }
    for (int i = 0; i < TAM; i++) {
        tabuleiro[i][i] = PARTE_NAVIO;
    }
    return 1;
}

int colocarDiagonalSecundariaInteira(int tabuleiro[TAM][TAM]) {
    for (int i = 0; i < TAM; i++) {
        int x = i;
        int y = TAM - 1 - i;
        if (tabuleiro[y][x] != AGUA) return 0;
    }
    for (int i = 0; i < TAM; i++) {
        int x = i;
        int y = TAM - 1 - i;
        tabuleiro[y][x] = PARTE_NAVIO;
    }
    return 1;
}

int colocarDiagonalPrincipalLimitada(int tabuleiro[TAM][TAM], int x, int y, int tamanho) {
    if (x < 0 || y < 0 || x + tamanho > TAM || y + tamanho > TAM) return 0;

    for (int i = 0; i < tamanho; i++) {
        if (tabuleiro[y + i][x + i] != AGUA) return 0;
    }

    for (int i = 0; i < tamanho; i++) {
        tabuleiro[y + i][x + i] = PARTE_NAVIO;
    }

    return 1;
}


int colocarNavioCruz(int tabuleiro[TAM][TAM], int x, int y, int tamanho) {
    if (tamanho <= 0) return 0;

    int r = tamanho - 1;

    if (x - r < 0 || x + r >= TAM) return 0;
    if (y - r < 0 || y + r >= TAM) return 0;

    for (int d = -r; d <= r; d++) {
        if (tabuleiro[y][x + d] != AGUA) return 0;
        if (tabuleiro[y + d][x] != AGUA) return 0;
    }

    for (int d = -r; d <= r; d++) {
        tabuleiro[y][x + d] = PARTE_NAVIO;
        tabuleiro[y + d][x] = PARTE_NAVIO;
    }

    return 1;
}

int colocarNavioOc(int tabuleiro[TAM][TAM], int x, int y, int tamanho) {
    if (tamanho <= 0) return 0;

    int r = tamanho - 1;

    if (x - r < 0 || x + r >= TAM) return 0;
    if (y - r < 0 || y + r >= TAM) return 0;

    for (int dy = -r; dy <= r; dy++) {
        int largura = r - (dy < 0 ? -dy : dy);
        for (int dx = -largura; dx <= largura; dx++) {
            if (tabuleiro[y + dy][x + dx] != AGUA) return 0;
        }
    }

    for (int dy = -r; dy <= r; dy++) {
        int largura = r - (dy < 0 ? -dy : dy);
        for (int dx = -largura; dx <= largura; dx++) {
            tabuleiro[y + dy][x + dx] = PARTE_NAVIO;
        }
    }

    return 1;
}

int colocarNavioTriangulo(int tabuleiro[TAM][TAM], int x, int y, int tamanho) {
    if (x < 0 || y < 0) return 0;
    if (y + (tamanho - 1) >= TAM) return 0;
    if (x - (tamanho - 1) < 0) return 0;
    if (x + (tamanho - 1) >= TAM) return 0;

    for (int i = 0; i < tamanho; i++) {
        int linha = y + i;
        int col_esq = x - i;
        int col_dir = x + i;

        for (int c = col_esq; c <= col_dir; c++) {
            if (tabuleiro[linha][c] != AGUA) return 0;
        }
    }

    for (int i = 0; i < tamanho; i++) {
        int linha = y + i;
        int col_esq = x - i;
        int col_dir = x + i;

        for (int c = col_esq; c <= col_dir; c++) {
            tabuleiro[linha][c] = PARTE_NAVIO;
        }
    }

    return 1;
}

int colocarDiagonalSecundariaLimitada(int tabuleiro[TAM][TAM], int x, int y, int tamanho) {
    if (x < 0 || y < 0 || x - (tamanho - 1) < 0 || y + tamanho > TAM) return 0;

    for (int i = 0; i < tamanho; i++) {
        if (tabuleiro[y + i][x - i] != AGUA) return 0;
    }

    for (int i = 0; i < tamanho; i++) {
        tabuleiro[y + i][x - i] = PARTE_NAVIO;
    }

    return 1;
}

void imprimirTabuleiro(int tabuleiro[TAM][TAM]) {
    printf("  ");
    for (int x = 0; x < TAM; x++) {
        printf("%c ", 'A' + x);
    }
    printf("\n");

    for (int y = 0; y < TAM; y++) {
        printf("%d ", y);
        for (int x = 0; x < TAM; x++) {
            printf("%d ", tabuleiro[y][x]);
        }
        printf("\n");
    }
}

int main() {
    int tabuleiro[TAM][TAM];

    inicializarTabuleiro(tabuleiro);

    /* colocarNavioHorizontal(tabuleiro, 1, 1, 3);
    colocarNavioVertical(tabuleiro, 7, 2, 3);

    colocarDiagonalPrincipalLimitada(tabuleiro, 0, 3, 3); */

   /*  colocarDiagonalSecundariaLimitada(tabuleiro, 6, 2, 4); */
    colocarNavioOc(tabuleiro, 4, 5, 3);

    imprimirTabuleiro(tabuleiro);

    return 0;
}
