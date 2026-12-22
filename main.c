#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"
#include "bicicletas.h"
#include "ficheiros.h"

#define MAX 100

//Ficheiros de instalção

const char file_tarifario_inst[] = "Tarifario_instalacao.txt";
const char file_bicicletas_inst[] = "Bicicletas_instalacao.txt";
const char file_bicicletas[]= "bicicletas.bin";
const char file_tarifarios[]= "tarifarios.bin";

int main()
{
    setlocale(LC_ALL,"portuguese");

    // verifica se é a primeira utilização e cria ficheiros se sim
    FILE* file1 = fopen(file_bicicletas,"rb");
    if(file1 == NULL)
    {
        bicicletasInstaller();

        //criarFicheiro(file_bicicletas);
    }
    else{
    fclose(file1);
    }//se não abrir ,nao vai poder fechar


    file1 = fopen(file_tarifarios,"r");
    if(file1 == NULL)
    {
        if(criarFicheiro(file_tarifarios))
            printf("ERRO A ESCREVER FICHEIRO %s\n",file_tarifarios);

    }
    else{
      fclose(file1);
    }//se não abrir ,nao vai poder fechar


    printf("Hello world!\n");
    return 0;
}
/*
if(criarFicheiro(file_bicicletas) == 1)
            printf("ERRO A ESCREVER FICHEIRO %s\n",file_bicicletas);
*/
