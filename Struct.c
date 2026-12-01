#include <stdio.h>   
#include <string.h>

struct Aluno{
    int idade;
    float peso;
    char nome[21];
};

typedef struct Aluno aluno;

int main(){
    
    aluno al = {22, 140, "Yan"};

    printf("Idade: %d\n", al.idade);
    printf("Peso: %.2f\n", al.peso);
    printf("Nome: %s\n", al.nome);

    al.idade = 23;
    al.peso = 120;
    strcpy(al.nome, "Khallil");

    printf("\nIdade: %d\n", al.idade);
    printf("Peso: %.2f\n", al.peso);
    printf("Nome: %s\n", al.nome);

    printf("\nDigite a idade: ");
    scanf("%d", &al.idade);
    printf("Digite a peso: ");
    scanf("%f", &al.peso);
    printf("Digite a nome: ");
    scanf("%s", &al.nome);

    printf("\nIdade: %d\n", al.idade);
    printf("Peso: %.2f\n", al.peso);
    printf("Nome: %s\n", al.nome);
    
    return 0;
}
