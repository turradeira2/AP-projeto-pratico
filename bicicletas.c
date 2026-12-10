#include "bicicletas.h"

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#include "common.h"

const char file_bicicletas_inst[] = "Bicicletas_instalacao.txt";

Bicicleta* alocaBicicletas(int nId, char nTipo[], char nEstado[])
{
    Bicicleta* bicicleta;
    bicicleta = (Bicicleta*)malloc(sizeof(Bicicleta));
    if (bicicleta == NULL)
    {
        printf("MEMORIA INSUFICIENTE!\n");
        return NULL;
    }

    bicicleta->id = nId;
    //bicicleta->tipo = nTipo; /*TODO: FIX*/
    //bicicleta->estado = nEstado;

}

void bicicletasInstaller()
{

    FILE* reader = fopen(file_bicicletas_inst,"r");
    if(reader == NULL)
    {
        printf("ERRO A ABRIR FICHEIRO!\n");
        exit(1);
    }
    //fscanf(reader,"%d", )//TODO FINISH

}

void bicicletasReader();
void bicicletasWriter();
