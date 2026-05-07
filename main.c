#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nome[50];
    int idade;
} Usuario;

void cadastrarUsuario() {

    Usuario usuario;

    printf("\n=== CADASTRAR USUARIO ===\n");

    printf("\nNome: ");
    scanf(" %[^\n]", usuario.nome);

    printf("Idade: ");
    scanf("%d", &usuario.idade);

    FILE *arquivo;

    arquivo = fopen("usuarios.txt", "a");

    if(arquivo == NULL) {
        printf("Erro ao abrir o aquivo.\n");
        return;
    }

    fprintf(arquivo, "%s,%s\n", usuario.nome, usuario.idade);

    fclose(arquivo);

    printf("\nUsuario salvo com sucesso!\n");
}

void listarUsuarios() {
    FILE *arquivo;

    arquivo = fopen("usuarios.txt", "r");

    if(arquivo == NULL) {

        printf("\nNenhum usuario cadastrado.\n");
        return;
    }

    Usuario usuario;

    printf("\n=== USUARIO CADASTRADOS ===\n");

    while(fscanf(arquivo, "%s,%d", usuario.nome, &usuario.idade) == 2) {

        printf("\nNome: %s\n", usuario.nome);
        printf("Idade: %d\n", usuario.idade);
        printf("----------------------\n");
    }

    fclose(arquivo);
}

void editarUsuario() {

    FILE *arquivo;
    FILE *temp;

    Usuario usuario;

    char nomeBusca[50];
    int encontrado = 0;

    arquivo = fopen("usuarios.txt", "r");

    if(arquivo == NULL) {

        printf("\nErro ao abrir o arquivo!\n");
        return;
    }

    temp = fopen("temp.txt", "w");

    printf("\nDigite o nome do usuario que deseja editar: ");
    scanf(" %[^\n]", nomeBusca);

    while(fscanf(arquivo, " %49[^,],%d\n",
        usuario.nome,
        &usuario.idade) == 2) {

        if(strcmp(usuario.nome, nomeBusca) == 0) {

            encontrado = 1;

            printf("\nNovo nome: ");
            scanf(" %[^\n]", usuario.nome);

            printf("Nova idade: ");
            scanf("%d", &usuario.idade);

            printf("\nUsuario atualizado!\n");
        }

        fprintf(temp, "%s,%d\n",
            usuario.nome,
            usuario.idade);
    }

    fclose(arquivo);
    fclose(temp);

    remove("usuarios.txt");
    rename("temp.txt", "usuarios.txt");

    if(!encontrado) {

        printf("\nUsuario nao encontrado.\n");
    }
}

void excluirUsuario() {

    FILE *arquivo;
    FILE *temp;

    Usuario usuario;

    char nomeBusca[50];
    int encontrado = 0;

    arquivo = fopen("usuarios.txt", "r");

    if(arquivo == NULL) {

        printf("\nErro ao abrir arquivo!\n");
        return;
    }

    temp = fopen("temp.txt", "w");

    printf("\nDigite o nome do usuario que deseja excluir: ");
    scanf(" %[^\n]", nomeBusca);

    while(fscanf(arquivo, " %49[^,],%d\n",
        usuario.nome,
        &usuario.idade) == 2) {

        if(strcmp(usuario.nome, nomeBusca) == 0) {

            encontrado = 1;

            printf("\nUsuario removido com sucesso!\n");

        } else {

            fprintf(temp, "%s,%d\n",
                usuario.nome,
                usuario.idade);
        }
    }

    fclose(arquivo);
    fclose(temp);

    remove("usuarios.txt");
    rename("temp.txt", "usuarios.txt");

    if(!encontrado) {

        printf("\nUsuario nao encontrado.\n");
    }
}

int main() {

    int opcao;

    do{

        printf("\n=== SISTEMA DE CADASTRO ===\n");
        printf("1 - Cadastrar usuario\n");
        printf("2 - Listar usuarios\n");
        printf("3 - Editar Usuario\n");
        printf("4 - Excluir Usuario\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");

        scanf("%d", &opcao);

        switch(opcao) {
            case 1:
                cadastrarUsuario();
                break;

            case 2:
                listarUsuarios();
                break;

            case 3:
                printf("Editar Usuario");
                break;

            case 4:
                printf("Excluir Usuario");
                break;

            case 0:
                printf("Saindo do sistema...\n");
                break;

            default:
                printf("Opção invalida. Tente novamente.\n");
        }

} while(opcao != 0);

    return 0;
}