#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"
#include "bicicletas.h"
//#include "ficheiros.h"
#include "tarifarios.h"

#define MAX 100

//Ficheiros de instalção

const char file_tarifario_inst[] = "Tarifario_instalacao.txt";
const char file_bicicletas_inst[] = "Bicicletas_instalacao.txt";
const char file_bicicletas[]= "bicicletas.bin";
const char file_tarifarios[]= "tarifarios.bin";

void menu()
{
    //menu para selecionar o q fazer
    printf("\e[1;1H\e[2J"); //limpa o ecra (funciona em qualquer sistema)
    printf("numero de bicicletas disponiveis\n\n"); //placeholder
    printf("+----------------------------+\n");
    printf("|----------------------------|\n");
    printf("| 1)  Verificar Bicicletas   |\n");
    printf("|----------------------------|\n");
    printf("+----------------------------+\n");


}

int main()
{
    setlocale(LC_ALL,"portuguese");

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

    fclose(file1);
    menu();


    printf("Hello world!\n");
    return 0;
}

/*
if(criarFicheiro(file_bicicletas) == 1)
            printf("ERRO A ESCREVER FICHEIRO %s\n",file_bicicletas);
*/
