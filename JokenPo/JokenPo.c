#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int verificaGanhador(int valorJogador) {
    int valorComputador;
    valorComputador = rand() % 3 + 1;

    switch (valorComputador) {
        case 1: printf("Computador jogou Pedra\n"); break;
        case 2: printf("Computador jogou Papel\n"); break;
        case 3: printf("Computador jogou Tesoura\n"); break;
    }

    switch (valorJogador) {
        case 1: printf("Voce jogou Pedra\n"); break;
        case 2: printf("Voce jogou Papel\n"); break;
        case 3: printf("Voce jogou Tesoura\n"); break;
    }

    if (valorComputador == valorJogador) {
        printf("Empate\n");
    } else if (
        (valorJogador == 1 && valorComputador == 3) ||
        (valorJogador == 2 && valorComputador == 1) ||
        (valorJogador == 3 && valorComputador == 2)
    ) {
        printf("Voce Ganhou\n");
    } else {
        printf("Voce Perdeu\n");
    }
}

int main() {
    int valorEntradaJogador;

    srand(time(0));

    printf("*** Bem vindo ao Jogo ***\n");
    printf("1. Pedra\n");
    printf("2. Papel\n");
    printf("3. Tesoura\n");

    printf("Valor: ");
    scanf("%d", &valorEntradaJogador);

    verificaGanhador(valorEntradaJogador);
}