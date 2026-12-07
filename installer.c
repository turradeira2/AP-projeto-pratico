#include "installer.h"

#include <stdio.h>

#include "ficheiros.h"

void installer()
{
    int installed = 0;
    printf("A Inicializar...\n");

    char file_bicicletas_inst[MAX] = "Bicicletas_instalacao.txt";
    char file_tarifario_inst[MAX] = "Tarifario_instalacao.txt";

    //check bicicletas
    FILE* file1 = fopen(file_bicicletas,"r");
    FILE* file1 = fopen(BICICLETAS_FICHEIRO,"r");
    if(file1 == NULL)
    {
        criarFicheiro(BICICLETAS_FICHEIRO);
    }
    else
    {
        installed++;
        //add no istall needed so it doesnt show up all the Time
    }
    fclose(file1);

}
