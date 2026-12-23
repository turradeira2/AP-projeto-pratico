#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"
#include "bicicletas.h"
#include "tarifarios.h"
#include "alugueres.h"



//Ficheiros de instalção

const char file_tarifario_inst[] = "Tarifario_instalacao.txt";
const char file_bicicletas_inst[] = "Bicicletas_instalacao.txt";
const char file_bicicletas[]= "bicicletas.bin";
const char file_tarifarios[]= "tarifarios.bin";

void menu()
{

    //menu para selecionar o q fazer
    int opc;
    int bic_disp=0,bic_alug = 0, bic_man = 0;

    //bicicletasContEstado(bic_disp,bic_alug,bic_man):

    do
    {
<<<<<<< Updated upstream
        int bic_disp=0,bic_alug = 0, bic_man = 0;//pra não duplicar os valores
=======
>>>>>>> Stashed changes
        bicicletasContEstado(&bic_disp,&bic_alug,&bic_man);
        printf("+-----------------------------------------------------------------------------------------------------+\n");
        printf("|-----------------------------------------------------------------------------------------------------|\n");
        printf("|                                             BIKERENT                                                |\n");
        printf("|                                   Gestao de Aluguer - Grupo AO                                      |\n");
        printf("|           Disponiveis: %-3d                 Alugadas: %-3d                Manutencao: %-3d             |\n",bic_disp,bic_alug,bic_man);
        printf("+-----------------------------------------------------------------------------------------------------+\n");
        printf("|-----------------------------------------------------------------------------------------------------|\n");
        printf("| 1)  Levantamento    2)  Devolucao     3)  Manutencao   4)  Listagens   5)  Estatistica   0)  Sair   |\n");
        printf("|-----------------------------------------------------------------------------------------------------|\n");
        printf("+-----------------------------------------------------------------------------------------------------+\n");


        printf("Opcao: ");
        scanf("%d",&opc);
        switch(opc)
        {
            case 1:
               levantamento();

                break;

            case 2:
                printf("\e[1;1H\e[2J"); //limpa o ecra (funciona em qualquer sistema)
                printf("Devolucao: por implementar\n");
                break;

            case 3:
                printf("\e[1;1H\e[2J"); //limpa o ecra (funciona em qualquer sistema)
                printf("Manutecao: por implementar\n");
                break;

            case 4:
                printf("\e[1;1H\e[2J"); //limpa o ecra (funciona em qualquer sistema)
                bicicletasList();
                break;

            case 5:
                printf("\e[1;1H\e[2J"); //limpa o ecra (funciona em qualquer sistema)
                printf("Estatistica: por implementar\n");
                break;

            case 0:
                printf("\e[1;1H\e[2J"); //limpa o ecra (funciona em qualquer sistema)
                printf("A sair...\n");
                break;

            default:
                printf("\e[1;1H\e[2J"); //limpa o ecra (funciona em qualquer sistema)
                printf("Opcao invalida\n");
                break;
        }
        // a pausa entre a opção e o menu seguinte, para a lista não fugir do ecrã
        if (opc != 0) {
            printf("\nPrima Enter para voltar ao menu...");
            getchar();
            getchar();//Sem o primeiro, a pausa lia o Enter anterior e passava direto, como se nem existisse.
        }
    }
    while(opc != 0);
}

int main()
{
    /*setlocale(LC_ALL,"portuguese");*///ta impendido os tarifarios de  chegar por causa dos pontos

    // verifica se é a primeira utilização e cria ficheiros se sim
    FILE* file1 = fopen(file_bicicletas,"rb");
    if(file1 == NULL)
    {
        bicicletasInstaller();
    }
    else
    {
        fclose(file1);
    }//se não abrir ,nao vai poder fechar

    file1 = fopen(file_tarifarios,"rb");
    if(file1 == NULL)
    {
        tarifariosInstaller();
    }
    else
    {
        fclose(file1);
    }//se não abrir ,nao vai poder fechar

    menu();

}

/*
if(criarFicheiro(file_bicicletas) == 1)
            printf("ERRO A ESCREVER FICHEIRO %s\n",file_bicicletas);
*/
