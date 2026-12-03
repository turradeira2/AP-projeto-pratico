#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"

#define MAX 100

int main()
{
    setlocale(LC_ALL,"portuguese");

    //Ficheiros de instalção
    char file_bicicletas_inst[MAX] = "Bicicletas_instalacao.txt";
    char file_tarifario_inst[MAX] = "Tarifario_instalacao.txt";
    //ficheiros de dados persistentes
    char file_bicicletas[MAX] = "bicicletas.dat";
    char file_tarifario[MAX] = "tarifarios.dat";

    // verifica se é a primeira utilização
    FILE* file1 = fopen(file_bicicletas,"r");
    //FILE* file2 = fopen(file_tarifario,"r");

    if(file1 == NULL)
    {
    }
    fclose(file1);

    printf("Hello world!\n");
    return 0;
}
