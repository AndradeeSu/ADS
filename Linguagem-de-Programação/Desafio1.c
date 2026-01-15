#include <stdio.h>
#include <stdlib.h>

char Livro[3][20], Autor[3][20];

int EntrarDados(){
    int i;
    FILE *file = fopen("biblioteca.txt", "wb");

    if(!file){
        printf("\n\t\t*** ERRO AO ABRIR ARQUIVO! ***\n");
        return 1;
    }

    for(i=0; i < 3; i++){
        printf("\nDigite o nome completo do %d* livro: ",i+1);
        scanf("%19[^\n]", Livro[i]); getchar();

        printf("Digite o nome completo do autor: ");
        scanf("%19[^\n]", Autor[i]); getchar();

        fwrite(&Livro[i], 20*sizeof(char), 1, file);
        fwrite(&Autor[i], 20*sizeof(char), 1, file);

        if(i<2)
            printf("\n\t~ %d* livro salvo com sucesso! ~\n",i+1);
    }
    fclose(file);

    printf("\n\t~~ OS LIVROS FORAM SALVOS COM SUCESSO! ~~\n");
}

int ListarDados(){
    int i,j;
    FILE *file = fopen("biblioteca.txt", "rb");

    if(!file){
        printf("\n\t\t*** ERRO AO ABRIR ARQUIVO! ***\n");
        return 1;
    }

    for(i=0; i < 3; i++){
        fread(&Livro[i], 20*sizeof(char), 1, file);
        fread(&Autor[i], 20*sizeof(char), 1, file);

        j=0;
        if(Livro[i][j] != '\0'){
            printf("\n\t---------------- LIVRO %d ---------------\n",i+1);
            printf("\tTitulo: %s\n", Livro[i]);
            printf("\tAutor: %s", Autor[i]);
            printf("\n\t----------------------------------------\n");
        }
    }
    fclose(file);
}

int PesquisarLivro(){
    int i, j=0, igual, achou=0;
    char pesquisado[20];
    FILE *file = fopen("biblioteca.txt", "rb");

    if(!file){
        printf("\n\t\t*** ERRO AO ABRIR ARQUIVO! ***\n");
        return 1;
    }

    printf("\nDigite o nome completo do livro que deseja pesquisar: ");
    scanf("%19[^\n]", pesquisado); getchar();

    for(i=0; i < 3; i++){
        fread(&Livro[i], 20*sizeof(char), 1, file);
        fread(&Autor[i], 20*sizeof(char), 1, file);
        j = 0;
        igual = 1;
        while(Livro[i][j] != '\0' && pesquisado[j] != '\0'){
            if(Livro[i][j] != pesquisado[j]){
                igual = 0;
                break;
            }
            j++;
        }
        if(igual){
            achou++;
            printf("\n\t-------------- LIVRO ENCONTRADO -------------\n");
            printf("\tTitulo: %s\n", Livro[i]);
            printf("\tAutor: %s", Autor[i]);
            printf("\n\t---------------------------------------------\n");

        }
    }
    fclose(file);

    if(!achou)
        printf("\n\t\t*** LIVRO NAO ENCONTRADO! ***\n");
}


int PesquisarAutor(){
    int i, achou=0;
    char letra;
    FILE *file = fopen("biblioteca.txt", "rb");

    if(!file){
        printf("\n\t\t*** ERRO AO ABRIR ARQUIVO! ***\n");
        return 1;
    }

    printf("\nDigite a primeira letra do nome do autor que deseja pesquisar: ");
    scanf("%c", &letra); getchar();

    for(i=0; i < 3; i++){
        fread(&Livro[i], 20*sizeof(char), 1, file);
        fread(&Autor[i], 20*sizeof(char), 1, file);

        if(Autor[i][0] == letra){
            achou++;
            printf("\n\t-------------- AUTOR ENCONTRADO -------------\n");
            printf("\tTitulo: %s\n", Livro[i]);
            printf("\tAutor: %s", Autor[i]);
            printf("\n\t---------------------------------------------\n");
        }
    }
    fclose(file);

    if(!achou)
        printf("\n\t\t*** AUTOR NAO ENCONTRADO! ***\n");
}


int AlterarDados(){
    FILE *file = fopen("biblioteca.txt", "rb+");
    char livro_velho[20];
    int j, i, igual=0;

    if(!file){
        printf("\n\t\t*** ERRO AO ABRIR ARQUIVO! ***\n");
        return 1;
    }

    printf("\nDigite o nome completo do livro que deseja alterar: ");
    scanf("%19[^\n]", livro_velho); getchar();

    for(i=0; i < 3; i++){
        fread(&Livro[i], 20*sizeof(char), 1, file);
        fread(&Autor[i], 20*sizeof(char), 1, file);

        j=0;
        igual=1;
        while(Livro[i][j] != '\0' && livro_velho[j] != '\0'){
            if(Livro[i][j] != livro_velho[j]){
                igual=0;
                break;
            }
            j++;
        }
        if(igual){
            printf("\n\t-------------- LIVRO ENCONTRADO -------------\n");
            printf("\tTitulo: %s\n", Livro[i]);
            printf("\tAutor: %s", Autor[i]);
            printf("\n\t---------------------------------------------\n");

            printf("\nDigite o novo nome do livro: ");
            scanf("%19[^\n]", Livro[i]); getchar();
            printf("Digite o novo nome do autor: ");
            scanf("%19[^\n]", Autor[i]); getchar();

            fseek(file, -40, SEEK_CUR);

            fwrite(&Livro[i], 20*sizeof(char), 1, file);
            fwrite(&Autor[i], 20*sizeof(char), 1, file);

            printf("\n\t~~ O LIVRO FOI ALTERADO COM SUCESSO! ~~\n");

            break;
        }

    }

    fclose(file);

    if(!igual)
        printf("\n\t\t*** LIVRO NAO ENCONTRADO! ***\n");
}


int ExcluirDados(){
    FILE *file = fopen("biblioteca.txt", "rb+");
    char livro_excluir[20];
    int j, i, igual=0, posicao;

    if(!file){
        printf("\n\t\t*** ERRO AO ABRIR ARQUIVO! ***\n");
        return 1;
    }

    printf("\nDigite o nome completo do livro que deseja excluir: ");
    scanf("%19[^\n]", livro_excluir); getchar();

    for(i=0; i < 3; i++){
        fread(&Livro[i], 20*sizeof(char), 1, file);
        fread(&Autor[i], 20*sizeof(char), 1, file);

        j=0;
        igual=1;
        while(Livro[i][j] != '\0' && livro_excluir[j] != '\0'){
            if(Livro[i][j] != livro_excluir[j]){
                igual=0;
                break;
            }
            j++;
        }
        if(igual){
            printf("\n\t-------------- LIVRO ENCONTRADO -------------\n");
            printf("\tTitulo: %s\n", Livro[i]);
            printf("\tAutor: %s", Autor[i]);
            printf("\n\t---------------------------------------------\n");

            for(posicao = i; posicao < 3; posicao++){
                j=0;
                while(j < 20){
                    if(Livro[posicao+1][j] != '\0')
                        Livro[posicao][j] = Livro[posicao+1][j];
                    else
                        Livro[posicao][j] = '\0';
                    j++;
                }

                j=0;
                while(j < 20){
                    if(Autor[posicao+1][j] != '\0')
                        Autor[posicao][j] = Autor[posicao+1][j];
                    else
                        Autor[posicao][j] = '\0';
                    j++;
                }
            }
            printf("\n\t~~ O LIVRO FOI EXCLUIDO COM SUCESSO! ~~\n");
            break;
        }
    }

    fseek(file, 0 , SEEK_SET);
    for(i=0; i < 3; i++){

        fwrite(&Livro[i], 20*sizeof(char), 1, file);
        fwrite(&Autor[i], 20*sizeof(char), 1, file);
    }

    fclose(file);

    if(!igual)
        printf("\n\t\t*** LIVRO NAO ENCONTRADO! ***\n");

}

int main()
{
    printf("\n\t###  BEM-VINDO AO BANCO DE DADOS DA BIBLIOTECA  ###\n");
    while(1){

        int menu;

        printf("\n\t-------------------- MENU -------------------\n");
        printf("\t[1] - Entrada de todos os dados.\n");
        printf("\t[2] - Listar todos os dados na tela.\n");
        printf("\t[3] - Pesquisar um livro.\n");
        printf("\t[4] - Pesquisar o autor pela Primeira letra.\n");
        printf("\t[5] - Alterar todos os dados.\n");
        printf("\t[6] - Excluir dados.\n");
        printf("\t[7] - Sair.\n");
        printf("\t---------------------------------------------\n\t\t-> ");
        scanf("%d",&menu);
        getchar();

        switch(menu){
        case 1:
            EntrarDados();
            break;
        case 2:
            ListarDados();
            break;
        case 3:
            PesquisarLivro();
            break;
        case 4:
            PesquisarAutor();
            break;
        case 5:
            AlterarDados();
            break;
        case 6:
            ExcluirDados();
            break;
        case 7:
            printf("\n\t\tSaindo do banco de livros...\n");
            exit(0);
        }

    }
}
