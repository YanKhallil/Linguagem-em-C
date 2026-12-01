#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX 20
 
typedef enum { LANCHE, BEBIDA, DOCE } Categoria;
 
typedef struct {
    int codigo;
    char nome[30];
    Categoria cat;
    float preco;
    int estoque;
    int vendidos;
} Produto;
 
const char *nome_cat(Categoria c) {
    switch (c) {
        case LANCHE: return "Lanche";
        case BEBIDA: return "Bebida";
        case DOCE:   return "Doce";
    }
    return "?";
}
 
void ler_texto(char s[], int tam) {
    fgets(s, tam, stdin);
    s[strcspn(s, "\n")] = '\0';
}
 
int ler_int(void) {
    char linha[32];
    fgets(linha, sizeof(linha), stdin);
    return atoi(linha);
}
 
Produto cadastrar(int codigo) {
    Produto p;
    char linha[32];
    p.codigo = codigo;
    printf("Nome: ");
    ler_texto(p.nome, sizeof(p.nome));
    printf("Categoria (0-Lanche 1-Bebida 2-Doce): ");
    p.cat = (Categoria) ler_int();
    printf("Preco: ");
    ler_texto(linha, sizeof(linha));
    p.preco = atof(linha);
    printf("Estoque: ");
    p.estoque = ler_int();
    p.vendidos = 0;
    return p;
}
 
void listar(const Produto v[], int n) {
    printf("COD  PRODUTO              CATEG.   PRECO  EST\n");
    for (int i = 0; i < n; i++)
        printf("%3d  %-20s %-7s %6.2f  %3d\n", v[i].codigo, v[i].nome,
               nome_cat(v[i].cat), v[i].preco, v[i].estoque);
}
 
int buscar(const Produto v[], int n, int codigo) {
    for (int i = 0; i < n; i++)
        if (v[i].codigo == codigo)
            return i;
    return -1;
}
 
Produto vender(Produto p, int qtd) {   /* recebe COPIA e devolve alterada */
    if (qtd > p.estoque) {
        printf("Estoque insuficiente (%d)\n", p.estoque);
        return p;
    }
    p.estoque -= qtd;
    p.vendidos += qtd;
    printf("Vendido: %d x %s = R$ %.2f\n", qtd, p.nome, qtd * p.preco);
    return p;
}
 
void relatorio(const Produto v[], int n) {
    float total = 0;
    int top = 0;
    for (int i = 0; i < n; i++) {
        total += v[i].vendidos * v[i].preco;
        if (v[i].vendidos > v[top].vendidos)
            top = i;
    }
    printf("Faturamento: R$ %.2f\n", total);
    if (n > 0 && v[top].vendidos > 0)
        printf("Campeao de vendas: %s (%d un.)\n", v[top].nome, v[top].vendidos);
}
 
int main(void) {
    Produto cardapio[MAX] = {
        {101, "Coxinha",         LANCHE, 6.00, 30, 0},
        {102, "Tapioca",         LANCHE, 9.00, 15, 0},
        {201, "Suco de cupuacu", BEBIDA, 7.00, 20, 0},
        {301, "Brigadeiro",      DOCE,   2.50, 40, 0}
    };
    int n = 4, op;
    do {
        printf("\n== CANTINA IFAM ==\n1-Cadastrar 2-Listar 3-Vender 4-Relatorio 0-Sair\n> ");
        op = ler_int();
        if (op == 1) {
            if (n < MAX) { cardapio[n] = cadastrar(400 + n); n++; }
        } else if (op == 2) {
            listar(cardapio, n);
        } else if (op == 3) {
            printf("Codigo: ");
            int i = buscar(cardapio, n, ler_int());
            if (i == -1) printf("Produto nao encontrado\n");
            else {
                printf("Quantidade: ");
                cardapio[i] = vender(cardapio[i], ler_int());
            }
        } else if (op == 4) {
            relatorio(cardapio, n);
        }
    } while (op != 0);
    return 0;
}
