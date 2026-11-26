#include <stdio.h>
#include <windows.h>
#include <string.h> 

#define MAX_ITENS 100

struct Produto {
    int id;
    char nome[50];
    int quantidade;
    float preco;
};

void salvarEmArquivo(struct Produto lista[], int total){
    FILE *f = fopen("estoque.txt", "w");
    if (f == NULL){
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    for (int i = 0; i < total; i++){
        fprintf(f, "%d,%s,%d,%.2f\n", lista[i].id, lista[i].nome, lista[i].quantidade, lista[i].preco);
    }
    fclose(f);
    printf("Dados salvos com sucesso no arquivo estoque.txt\n");
}

int carregarDearquivo (struct Produto lista []){
    FILE *f = fopen("estoque.txt", "r");
    if (f == NULL){
        return 0;
    }

    int total = 0;
    while (fscanf(f, "%d,%49[^,],%d,%f\n", &lista[total].id, lista[total].nome, &lista[total].quantidade, &lista[total].preco) == 4){
        total++;
        if (total >= MAX_ITENS){
            break;
        }
    }
    fclose(f);
    return total;

}

void cadastrarProduto(struct Produto lista[], int *total){
    if (*total >= MAX_ITENS){
        printf("Estoque cheio.\n");
        return;
    }

    struct Produto novo;
    novo.id = *total + 1;

    printf("Digite o nome do produto (sem espaços ou utilize _ ): ");
    scanf("%49s", novo.nome);
    printf("Digite a quantidade do produto: ");
    scanf("%d", &novo.quantidade);
    printf("Digite o preço do produto: ");
    scanf("%f", &novo.preco);

    lista[*total] = novo;
    (*total)++;
    printf("Produto cadastrado com ID %d com sucesso!\n", novo.id);
}

void listarProdutos(struct Produto lista[], int total){
    float valorTotalEstoque = 0;
    printf("RELATORIO DE ESTOQUE\n");
    if (total == 0){
        printf("Nenhum produto cadastrado.\n");
        return;
    }
    for (int i = 0; i < total; i++){
        float subtotal = lista[i].quantidade * lista[i].preco;
        valorTotalEstoque += subtotal;
        printf("ID: %d | %-15s | Qtd:%3d | Unit: R$ %6.2f | Total: R$ %7.2f\n", lista[i].id, lista[i].nome, lista[i].quantidade, 
            lista[i].preco, subtotal);
}

    printf("----------------------------------------------------------\n");
    printf("VALOR TOTAL EM ESTOQUE: R$ %.2f\n", valorTotalEstoque);

}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    struct Produto estoque[MAX_ITENS];
    int totalProdutos = carregarDearquivo(estoque);
    int opcao;

    printf("Sistema iniciado! %d produto(s) carregado(s).\n", totalProdutos);

    do {
        printf("\n1. Cadastrar Produto\n2. Listar Estoque\n3. Salvar Dados\n0. Salvar e Sair\nEscolha: ");
        scanf("%d", &opcao);
        

        switch (opcao) {
            case 1:
                cadastrarProduto(estoque, &totalProdutos);
                break;
            case 2:
                listarProdutos(estoque, totalProdutos);
                break;
            case 3:
                salvarEmArquivo(estoque, totalProdutos);
                break;
            case 0:
                printf("Saindo do programa.\n");
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}