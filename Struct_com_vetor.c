#include <stdio.h>   
#include <string.h>

struct Aluno{
    char nome[20];
    int idade;
    float nota;
};

typedef struct Aluno aluno;

int main(){
    aluno lista[2];

    for(int i = 0; i<2; i++){
        printf("Digite o primeiro nome: ");
        scanf("%s", lista[i].nome);
        printf("Digite a idade: ");
        scanf("%d", &lista[i].idade);
        printf("Digite a nota: ");
        scanf("%f", &lista[i].nota);
    }

    for(int i = 0; i<2; i++){
        printf("Nome: %s\n", lista[i].nome);
        printf("Idade: %d\n", lista[i].idade);
        printf("Nota: %.2f\n", lista[i].nota);
    }
    
    return 0;
}
