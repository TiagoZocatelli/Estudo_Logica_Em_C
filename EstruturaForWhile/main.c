#include <stdio.h>

// Imprime as tabuadas de 1 até "limite" (cada uma de 1 a 10)
void imprimirTabuadasAte(int limite) {
    for (int numero = 1; numero <= limite; numero++) {
        for (int mult = 1; mult <= 10; mult++) {
            printf("%d X %d = %d\n", mult, numero, mult * numero);
        }
        printf("\n");
    }
}

// Imprime somente a tabuada do número informado (de 1 a 10)
void imprimirTabuadaDoNumero(int numero) {
    for (int mult = 1; mult <= 10; mult++) {
        printf("%d X %d = %d\n", numero, mult, numero * mult);
    }
}

// Imprime um padrão de letras em forma de “escadinha”:
// A
// A B
// A B C
// A B C D
// A B C D E
void imprimirEscadinhaDeLetras(void) {
    for (int linha = 1; linha <= 5; linha++) {
        char letra = 'A';

        for (int col = 1; col <= linha; col++) {
            printf("%c ", letra);
            letra++;
        }

        printf("\n");
    }
}

// Demonstra um for com duas variáveis ao mesmo tempo:
// i aumenta e j diminui a cada repetição
void demonstrarForComDuasVariaveis(void) {
    for (int i = 1, j = 10; i < j; i++, j--) {
        printf("i = %d, j = %d\n", i, j);
    }
}

int main(void) {
    imprimirEscadinhaDeLetras();
    return 0;
}
