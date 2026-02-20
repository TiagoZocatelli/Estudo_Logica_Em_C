#include <stdio.h>

int main() {
    int idade = 10;
    char* resultado;

    idade > 18 ? (resultado = 'Valido') : (resultado = "Invalido");

    printf("%s", resultado);

}