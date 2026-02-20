#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUTOS 100
#define TAM_NOME 50
#define MAX_QUANTIDADE 999999
#define MAX_VENDAS 100
#define TOTAL_FORMAS 4

char formasPagamento[TOTAL_FORMAS][30] = {
    "Dinheiro",
    "Cartao Debito",
    "Cartao Credito",
    "PIX"
};

struct Produto {
    int codigo;
    char nome[TAM_NOME];
    float preco;
    int estoque;
};

struct Vendas {
    int codigo;
    char descpro[TAM_NOME];
    float preco_unitario;
    float quantidade;
    float valor_total;
};

struct TotaisVendasProdutos {
    int cupom;
    int codigo;
    char descpro[TAM_NOME];
    float preco_unitario;
    float quantidade;
};

struct TotaisVendasGerais {
    int cupom;
    float valor_total;
    char forma_pagamento[30];
};

void relatoriosVenda(
    struct TotaisVendasProdutos vendasProdutos[],
    int totVendasProdutos,
    struct TotaisVendasGerais vendasGeral[],
    int totVendasGeral
) {
    if (totVendasGeral == 0) {
        printf("\nNenhuma venda finalizada ainda.\n");
        return;
    }

    float totalGeralVendido = 0;

    printf("=======================================================\n");
    printf("               RELATORIO DE VENDAS\n");
    printf("=======================================================\n");

    for (int i = 0; i < totVendasGeral; i++) {
        printf("\n---------------- CUPOM %d ----------------\n", vendasGeral[i].cupom);
        printf("Pagamento: %-15s | Valor: R$ %.2f\n",
               vendasGeral[i].forma_pagamento,
               vendasGeral[i].valor_total);

        totalGeralVendido += vendasGeral[i].valor_total;

        printf("\nItens do cupom:\n");
        printf("Codigo | Descricao          | Preco   |  Qtd  \n");

        for (int j = 0; j < totVendasProdutos; j++) {
            if (vendasProdutos[j].cupom == vendasGeral[i].cupom) {
                printf("%6d | %-18s | %7.2f | %5.0f\n",
                       vendasProdutos[j].codigo,
                       vendasProdutos[j].descpro,
                       vendasProdutos[j].preco_unitario,
                       vendasProdutos[j].quantidade);
            }
        }
    }

    printf("\n=======================================================\n");
    printf("TOTAL VENDIDO (GERAL): R$ %.2f\n", totalGeralVendido);
    printf("=======================================================\n");
}

void totalizarVendas(
    struct Vendas listaVendas[],
    int *totalVendas,
    struct TotaisVendasProdutos vendasProdutos[],
    int *totVendasProdutos,
    struct TotaisVendasGerais vendasGeral[],
    int *totVendasGeral
) {
    static int proximoCupom = 1;

    if (*totalVendas <= 0) {
        printf("\nNenhum item no cupom!\n");
        return;
    }

    if (*totVendasProdutos + *totalVendas >= MAX_VENDAS * MAX_VENDAS) {
        printf("\nLimite de armazenamento de itens vendidos atingido!\n");
        return;
    }

    if (*totVendasGeral + 2 >= MAX_VENDAS * 2) {
        printf("\nLimite de armazenamento de pagamentos atingido!\n");
        return;
    }

    int cupomAtual = proximoCupom++;
    float totalCupom = 0;

    printf("-------------------------------------------------------\n");
    printf(" --- Produtos do Cupom %d ---\n", cupomAtual);
    printf("Codigo | Descricao          | Preco   |   Qtd  | Total\n");

    for (int i = 0; i < *totalVendas; i++) {
        printf("%d     | %-18s | %7.2f | %6.0f | %7.2f\n",
               listaVendas[i].codigo,
               listaVendas[i].descpro,
               listaVendas[i].preco_unitario,
               listaVendas[i].quantidade,
               listaVendas[i].valor_total);

        totalCupom += listaVendas[i].valor_total;

        vendasProdutos[*totVendasProdutos].cupom = cupomAtual;
        vendasProdutos[*totVendasProdutos].codigo = listaVendas[i].codigo;
        strcpy(vendasProdutos[*totVendasProdutos].descpro, listaVendas[i].descpro);
        vendasProdutos[*totVendasProdutos].preco_unitario = listaVendas[i].preco_unitario;
        vendasProdutos[*totVendasProdutos].quantidade = listaVendas[i].quantidade;
        (*totVendasProdutos)++;
    }

    printf("-------------------------------------------------------\n");
    printf("TOTAL DO CUPOM: R$ %.2f\n", totalCupom);
    printf("-------------------------------------------------------\n");

    int qtdFormas = 0;
    do {
        printf("\nPagamento em:\n");
        printf("1 - Uma forma\n");
        printf("2 - Duas formas\n");
        printf("Opcao: ");
        scanf("%d", &qtdFormas);
        if (qtdFormas != 1 && qtdFormas != 2) printf("Opcao invalida!\n");
    } while (qtdFormas != 1 && qtdFormas != 2);

    float valor1 = 0;
    float valor2 = 0;

    int forma1 = 0;
    int forma2 = 0;

    do {
        printf("\n--- Forma de Pagamento 1 ---\n");
        for (int i = 0; i < TOTAL_FORMAS; i++) {
            printf("%d - %s\n", i + 1, formasPagamento[i]);
        }
        printf("Opcao: ");
        scanf("%d", &forma1);
        if (forma1 < 1 || forma1 > TOTAL_FORMAS) printf("Opcao invalida!\n");
    } while (forma1 < 1 || forma1 > TOTAL_FORMAS);

    if (qtdFormas == 1) {
        valor1 = totalCupom;
        vendasGeral[*totVendasGeral].cupom = cupomAtual;
        vendasGeral[*totVendasGeral].valor_total = valor1;
        strcpy(vendasGeral[*totVendasGeral].forma_pagamento, formasPagamento[forma1 - 1]);
        (*totVendasGeral)++;
    } else {
        do {
            printf("\nValor da 1a forma (R$): ");
            scanf("%f", &valor1);
            if (valor1 <= 0 || valor1 >= totalCupom) {
                printf("Valor invalido! Deve ser > 0 e < %.2f\n", totalCupom);
            }
        } while (valor1 <= 0 || valor1 >= totalCupom);

        valor2 = totalCupom - valor1;

        do {
            printf("\n--- Forma de Pagamento 2 ---\n");
            for (int i = 0; i < TOTAL_FORMAS; i++) {
                printf("%d - %s\n", i + 1, formasPagamento[i]);
            }
            printf("Opcao: ");
            scanf("%d", &forma2);
            if (forma2 < 1 || forma2 > TOTAL_FORMAS) printf("Opcao invalida!\n");
        } while (forma2 < 1 || forma2 > TOTAL_FORMAS);

        vendasGeral[*totVendasGeral].cupom = cupomAtual;
        vendasGeral[*totVendasGeral].valor_total = valor1;
        strcpy(vendasGeral[*totVendasGeral].forma_pagamento, formasPagamento[forma1 - 1]);
        (*totVendasGeral)++;

        vendasGeral[*totVendasGeral].cupom = cupomAtual;
        vendasGeral[*totVendasGeral].valor_total = valor2;
        strcpy(vendasGeral[*totVendasGeral].forma_pagamento, formasPagamento[forma2 - 1]);
        (*totVendasGeral)++;
    }

    *totalVendas = 0;

    printf("\nVenda finalizada! Cupom %d registrado.\n", cupomAtual);
}

void telaVendas(struct Produto *lista, int total, struct Vendas listaVendas[], int *totalVendas) {
    int codigoProduto = 0;
    int quantidadeProduto = 0;
    int produtoEncontrado = 0;

    if (*totalVendas >= MAX_VENDAS) {
        printf("\nLimite de itens no cupom atingido!\n");
        return;
    }

    system("cls");
    printf("\n--- Bem vindo a Tela de Vendas ---\n");

    if (*totalVendas > 0) {
        float totalGeral = 0;

        printf("-------------------------------------------------------\n");
        printf(" --- Produtos do Cupom ---\n");
        printf("Codigo | Descricao          | Preco   |   Qtd  | Total\n");

        for (int i = 0; i < *totalVendas; i++) {
            printf("%d     | %-18s | %7.2f | %6.0f | %7.2f\n",
                   listaVendas[i].codigo,
                   listaVendas[i].descpro,
                   listaVendas[i].preco_unitario,
                   listaVendas[i].quantidade,
                   listaVendas[i].valor_total);

            totalGeral += listaVendas[i].valor_total;
        }

        printf("-------------------------------------------------------\n");
        printf("TOTAL GERAL: R$ %.2f\n", totalGeral);
        printf("-------------------------------------------------------\n");
    }

    printf("Digite codigo do produto: ");
    scanf("%d", &codigoProduto);

    for (int i = 0; i < total; i++) {
        if (lista[i].codigo == codigoProduto) {
            produtoEncontrado = 1;

            printf("\n--- %s ---\n", lista[i].nome);
            printf("Digite a quantidade: ");
            scanf("%d", &quantidadeProduto);

            if (quantidadeProduto <= 0) {
                printf("\nQuantidade invalida!\n");
                return;
            }

            if (quantidadeProduto > lista[i].estoque) {
                printf("\nEstoque insuficiente! Estoque atual: %d\n", lista[i].estoque);
                return;
            }

            listaVendas[*totalVendas].codigo = lista[i].codigo;
            strcpy(listaVendas[*totalVendas].descpro, lista[i].nome);
            listaVendas[*totalVendas].preco_unitario = lista[i].preco;
            listaVendas[*totalVendas].quantidade = quantidadeProduto;
            listaVendas[*totalVendas].valor_total = lista[i].preco * quantidadeProduto;

            lista[i].estoque -= quantidadeProduto;

            (*totalVendas)++;

            printf("\nProduto adicionado: %s (R$ %.2f) Total = %.2f\n",
                   lista[i].nome, lista[i].preco, lista[i].preco * quantidadeProduto);
            return;
        }
    }

    if (!produtoEncontrado) {
        printf("\nProduto nao encontrado\n");
    }
}

void realizarVenda(
    struct Produto produtos[],
    int total,
    struct Vendas listaVendas[],
    int *totalVendas,
    struct TotaisVendasProdutos vendasProdutos[],
    int *totVendasProdutos,
    struct TotaisVendasGerais vendasGeral[],
    int *totVendasGeral
) {
    int opcao = 0;

    while (opcao != 3) {
        printf("\nEscolha uma opcao:\n");
        printf("1 - Adicionar produto\n");
        printf("2 - Totalizar Venda\n");
        printf("3 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                telaVendas(produtos, total, listaVendas, totalVendas);
                break;

            case 2:
                system("cls");
                totalizarVendas(listaVendas, totalVendas, vendasProdutos, totVendasProdutos, vendasGeral, totVendasGeral);
                break;

            case 3:
                system("cls");
                printf("\nSaindo da tela de vendas...\n");
                *totalVendas = 0;
                break;

            default:
                printf("\nOpcao invalida!\n");
        }
    }
}

void listarProdutos(struct Produto lista[], int total) {
    if (total == 0) {
        printf("\nNenhum produto cadastrado.\n");
        return;
    }

    printf("\n--- Lista de Produtos ---\n");

    for (int i = 0; i < total; i++) {
        printf("Codigo: %d\n", lista[i].codigo);
        printf("Nome: %s\n", lista[i].nome);
        printf("Preco: R$ %.2f\n", lista[i].preco);
        printf("Estoque: %d\n", lista[i].estoque);
        printf("------------------------\n");
    }
}

void cadastrarProduto(struct Produto lista[], int *total) {
    if (*total >= MAX_PRODUTOS) {
        printf("\nCapacidade maxima atingida!\n");
        return;
    }

    printf("\n--- Cadastro de Produto %d ---\n", *total + 1);
    printf("Codigo: ");
    scanf("%d", &lista[*total].codigo);

    printf("Nome: ");
    scanf(" %49[^\n]", lista[*total].nome);

    printf("Preco: ");
    scanf("%f", &lista[*total].preco);

    printf("Estoque: ");
    scanf("%d", &lista[*total].estoque);

    (*total)++;

    printf("\nProduto cadastrado com sucesso!\n");
    system("cls");
}

void menuInicial(
    struct Produto produtos[],
    int *totalProdutos,
    struct Vendas listaVendas[],
    int *totalVendas,
    struct TotaisVendasProdutos vendasProdutos[],
    int *totVendasProdutos,
    struct TotaisVendasGerais vendasGeral[],
    int *totVendasGeral
) {
    int opcao = 0;

    while (opcao != 5) {
        printf("\nEscolha uma opcao:\n");
        printf("1 - Adicionar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Realizar venda\n");
        printf("4 - Ver total vendido\n");
        printf("5 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                system("cls");
                cadastrarProduto(produtos, totalProdutos);
                break;

            case 2:
                system("cls");
                listarProdutos(produtos, *totalProdutos);
                break;

            case 3:
                system("cls");
                realizarVenda(produtos, *totalProdutos, listaVendas, totalVendas, vendasProdutos, totVendasProdutos, vendasGeral, totVendasGeral);
                break;

            case 4:
                system("cls");
                relatoriosVenda(vendasProdutos, *totVendasProdutos, vendasGeral, *totVendasGeral);
                break;

            case 5:
                printf("\nEncerrando programa...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }
    }
}

int main() {
    int totalProdutos = 0;
    int totalVendas = 0;

    int totVendasProdutos = 0;
    int totVendasGeral = 0;

    struct Produto produtos[MAX_PRODUTOS];
    struct Vendas listaVendas[MAX_VENDAS];

    struct TotaisVendasProdutos vendasProdutos[MAX_VENDAS * MAX_VENDAS];
    struct TotaisVendasGerais vendasGeral[MAX_VENDAS * 2];

    menuInicial(
        produtos,
        &totalProdutos,
        listaVendas,
        &totalVendas,
        vendasProdutos,
        &totVendasProdutos,
        vendasGeral,
        &totVendasGeral
    );

    return 0;
}
