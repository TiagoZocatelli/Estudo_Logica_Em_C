#include <stdio.h>

float calculaDensidadePopulacional(int populacao, float areaCidade) {
    return (float)populacao / areaCidade;
}

float calculaPibPerCapita(float pib, int populacao) {
    return pib / populacao;
}

int comparaAtributo(int atributo, float v1, float v2) {
    if (atributo == 4) {
        if (v1 < v2) return 1;
        if (v2 < v1) return 2;
        return 0;
    }

    if (v1 > v2) return 1;
    if (v2 > v1) return 2;
    return 0;
}

float pegaValor(int atributo,
               int pop, float area, float pib, int pontos,
               float densidade, float pibPerCapita, float superPoder) {
    switch (atributo) {
        case 1: return (float)pop;
        case 2: return area;
        case 3: return pib;
        case 4: return densidade;
        case 5: return pibPerCapita;
        case 6: return (float)pontos;
        case 7: return superPoder;
        default: return 0;
    }
}

int main() {
    int populacao1, populacao2;
    float area1, area2;
    float pib1, pib2;
    int pontos1, pontos2;

    printf("Populacao Carta 1: ");
    scanf("%d", &populacao1);
    printf("Area Carta 1: ");
    scanf("%f", &area1);
    printf("PIB Carta 1: ");
    scanf("%f", &pib1);
    printf("Pontos Turisticos Carta 1: ");
    scanf("%d", &pontos1);

    printf("Populacao Carta 2: ");
    scanf("%d", &populacao2);
    printf("Area Carta 2: ");
    scanf("%f", &area2);
    printf("PIB Carta 2: ");
    scanf("%f", &pib2);
    printf("Pontos Turisticos Carta 2: ");
    scanf("%d", &pontos2);

    float dens1 = calculaDensidadePopulacional(populacao1, area1);
    float ppc1  = calculaPibPerCapita(pib1, populacao1);
    float sp1   = populacao1 + area1 + pib1 + pontos1 + dens1 + ppc1;

    float dens2 = calculaDensidadePopulacional(populacao2, area2);
    float ppc2  = calculaPibPerCapita(pib2, populacao2);
    float sp2   = populacao2 + area2 + pib2 + pontos2 + dens2 + ppc2;

    int a1, a2;

    printf("\nEscolha 2 atributos para comparar:\n");
    printf("1. Populacao\n");
    printf("2. Area\n");
    printf("3. PIB\n");
    printf("4. Densidade Populacional (MENOR vence)\n");
    printf("5. PIB per capita\n");
    printf("6. Pontos Turisticos\n");
    printf("7. Super Poder\n");

    printf("Atributo 1: ");
    scanf("%d", &a1);

    printf("Atributo 2: ");
    scanf("%d", &a2);

    float v1c1 = pegaValor(a1, populacao1, area1, pib1, pontos1, dens1, ppc1, sp1);
    float v1c2 = pegaValor(a1, populacao2, area2, pib2, pontos2, dens2, ppc2, sp2);

    float v2c1 = pegaValor(a2, populacao1, area1, pib1, pontos1, dens1, ppc1, sp1);
    float v2c2 = pegaValor(a2, populacao2, area2, pib2, pontos2, dens2, ppc2, sp2);

    int r1 = comparaAtributo(a1, v1c1, v1c2);
    int r2 = comparaAtributo(a2, v2c1, v2c2);

    int pontosCarta1 = 0;
    int pontosCarta2 = 0;

    if (r1 == 1) pontosCarta1++;
    else if (r1 == 2) pontosCarta2++;

    if (r2 == 1) pontosCarta1++;
    else if (r2 == 2) pontosCarta2++;

    printf("\n--- Resultado Atributo 1 ---\n");
    printf("Carta 1: %.2f | Carta 2: %.2f\n", v1c1, v1c2);
    if (r1 == 0) printf("Empate no atributo 1\n");
    else printf("Vencedor atributo 1: Carta %d\n", r1);

    printf("\n--- Resultado Atributo 2 ---\n");
    printf("Carta 1: %.2f | Carta 2: %.2f\n", v2c1, v2c2);
    if (r2 == 0) printf("Empate no atributo 2\n");
    else printf("Vencedor atributo 2: Carta %d\n", r2);

    printf("\n--- Resultado Final ---\n");
    if (pontosCarta1 == 2) {
        printf("Carta 1 venceu (ganhou nos 2 atributos)\n");
    } else if (pontosCarta2 == 2) {
        printf("Carta 2 venceu (ganhou nos 2 atributos)\n");
    } else {
        printf("Empate (1 ganhou e 1 perdeu, ou houve empate em algum atributo)\n");
    }

    return 0;
}