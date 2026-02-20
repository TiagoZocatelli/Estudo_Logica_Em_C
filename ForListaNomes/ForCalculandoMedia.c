#include <stdio.h>
#include <string.h>

float calculaMedia(float nota1, float nota2, float nota3) {
    float resultado = (nota1 + nota2 + nota3) / 3;
    printf("A media do aluno e: %.2f\n", resultado);
    return resultado;
}

int main() {
    char nomes[3][20] = {"Tiago","Gustavo","Ellen"};
    int tamanhoLista = sizeof(&nomes);

    printf("Nomes da Lista: \n");

    for (int i = 0; i< tamanhoLista; i++) {
        printf("%s \n", nomes[i]);
    }
    
    calculaMedia(10,9,7);

    return 0;
}