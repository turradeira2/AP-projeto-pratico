#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"
#include "ficheiros.h"

#define MAX 100

//Ficheiros de instalção

const char file_tarifario_inst[] = "Tarifario_instalacao.txt";

const char file_bicicletas[]= "bicicletas.dat";
const char file_tarifarios[]= "tarifarios.dat";

int main()
{
    setlocale(LC_ALL,"portuguese");

    // verifica se é a primeira utilização e cria ficheiros se sim
    FILE* file1 = fopen(file_bicicletas,"r");
    if(file1 == NULL)
    {
        if(criarFicheiro(file_bicicletas) == 1)
            printf("ERRO A ESCREVER FICHEIRO %s\n",file_bicicletas);
        //criarFicheiro(file_bicicletas);
    }

    file1 = fopen(file_tarifarios,"r");
    if(file1 == NULL)
    {
        if(criarFicheiro(file_tarifarios))
            printf("ERRO A ESCREVER FICHEIRO %s\n",file_tarifarios);

    }


    printf("Hello world!\n");
    return 0;
}

