#include <stdio.h>

float calculaDensidadePopulacional(int populacao, float areaCidade) {
    float resultado = (float) populacao / areaCidade;
    return resultado;
}

float calculaPibPerCapita(float pib, int populacao ) {
    float resultado = (float) pib / populacao;
    return resultado;
}

float comparaCartas(float valorCarta1, float valorCarta2) {
    int resultado = valorCarta1 > valorCarta2;
    return resultado;
}



int main() {
    
/*     char *estado1           = "SaoPaulo";
    char *cidade1           = "Sorocaba";
    int   populacao1        = 100000;
    float area1             = 24000;
    float pib1              = 1000000;
    int   pontosTuristicos1 = 10;
    float densidade1        = calculaDensidadePopulacional(populacao1,area1);
    float pibPerCapia1      = calculaPibPerCapita(pib1,populacao1);
    float superPoder1       = (float) populacao1 + area1 + pib1 + pontosTuristicos1 + densidade1 + pibPerCapia1;

    char *estado2           = "Parana";
    char *cidade2           = "Maringa";
    int   populacao2        = 120000;
    float area2             = 12000;
    float pib2              = 900000;
    int   pontosTuristicos2 = 7;
    float densidade2        = calculaDensidadePopulacional(populacao2,area2);
    float pibPerCapia2      = calculaPibPerCapita(pib2,populacao2);
    float superPoder2       = (float) populacao2 + area2 + pib2 + pontosTuristicos2 + densidade2 + pibPerCapia2; */

    int populacao1, populacao2;
    float area1, area2;
    float pib1, pib2;
    int pontosTuristicos1, pontosTuristicos2;

    printf("Populacao Carta 1: ");
    scanf("%d", &populacao1);

    printf("Area Carta 1: ");
    scanf("%f", &area1);

    printf("PIB Carta 1: ");
    scanf("%f", &pib1);

    printf("Pontos Turisticos Carta 1: ");
    scanf("%d", &pontosTuristicos1);

    printf("Populacao Carta 2: ");
    scanf("%d", &populacao2);

    printf("Area Carta 2: ");
    scanf("%f", &area2);

    printf("PIB Carta 2: ");
    scanf("%f", &pib2);

    printf("Pontos Turisticos Carta 2: ");
    scanf("%d", &pontosTuristicos2);

    float densidade1   = calculaDensidadePopulacional(populacao1, area1);
    float pibPerCapia1 = calculaPibPerCapita(pib1, populacao1);
    float superPoder1  = populacao1 + area1 + pib1 + pontosTuristicos1 + densidade1 + pibPerCapia1;

    float densidade2   = calculaDensidadePopulacional(populacao2, area2);
    float pibPerCapia2 = calculaPibPerCapita(pib2, populacao2);
    float superPoder2  = populacao2 + area2 + pib2 + pontosTuristicos2 + densidade2 + pibPerCapia2;

    printf("Comparação de Cartas:\n");
    printf("Populacao: Carta 1 venceu %d\n", comparaCartas(populacao1, populacao2));
    printf("Area: Carta 1 venceu %d\n", comparaCartas(area1, area2));
    printf("PIB: Carta 1 venceu %d\n", comparaCartas(pib1, pib2));
    printf("Pontos Turisticos: Carta 1 venceu %d\n", comparaCartas(pontosTuristicos1, pontosTuristicos2));
    printf("Densidade: Carta 1 venceu %d\n", comparaCartas(densidade1, densidade2));
    printf("PIB per Capita: Carta 1 venceu %d\n", comparaCartas(pibPerCapia1, pibPerCapia2));
    printf("Super Poder: Carta 1 venceu %d\n", comparaCartas(superPoder1, superPoder2));

    if (superPoder1 > superPoder2) {
        printf("Carta 1 venceu no resultado final\n");
    } else {
        printf("Carta 2 venceu no resultado final\n");
    }

    return 0;
}