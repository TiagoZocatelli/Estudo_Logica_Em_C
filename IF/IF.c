#include <stdio.h>

int main()
{
    float temperatura, umidade;
    unsigned int estoque, estoqueMinimo = 1000;

    printf("Entre com a temperatura: \n");
    scanf("%f",temperatura);
    printf("Entre com a umidade: \n");
    scanf("%f",umidade);
    printf("Entre com o estoqu: \n");
    scanf("%u",estoque);

    if (temperatura > 30) {
        printf("Temperatura esta alta\n");
    } else {
        printf("Temperatura esta dentro dos parametro\n");
    }

    if (umidade > 50) {
        printf("Umidade elevada\n");
    } else {
        printf("Umidade esta dentro dos parametro\n");
    }

    if ( estoque < estoqueMinimo) {
        printf("Estoque Abaixo do minimo\n");
    } else {
        printf("Estoque normal\n");
    }

    return 0;
    
}