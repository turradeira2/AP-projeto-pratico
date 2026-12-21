#include "bicicletas.h"

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"


#define MAX_BICICLETAS 100

const char file_bicicletas_inst[] = "Bicicletas_instalacao.txt";

Bicicleta* alocaBicicletas(int nId, char nTipo[], char nEstado[])
{
    bicicleta = (Bicicleta*)malloc(sizeof(Bicicleta));

    if (bicicleta == NULL)
    {
        printf("MEMORIA INSUFICIENTE!\n");
        return NULL;
    }

    bicicleta->id = nId;

    strcpy(bicicleta->tipo, nTipo);

    bicicleta->estado = nEstado;

    return bicicleta;

}

void bicicletasInstaller()
{

    int linha = 0;
    char buffer[256];
    FILE* reader = fopen(file_bicicletas_inst,"r");

    if(reader == NULL)
    {
        printf("ERRO A ABRIR FICHEIRO!\n");
        exit(1);
    }

    fgets(buffer,sizeof(buffer),reader); //isto é para ignorar o cabeçalho no txt de instalaçao

    while(fscanf(reader, "%d %19s %c", &id, tipo, &estado) == 3)
    {
        if(strcmp(buffer, "<") == NULL || strcmp(buffer,""))
        {
            fscanf(reader,"%d %20s %c",&Bicicleta.id, &Bicicleta.tipo, &Bicicleta.estado );//TODO FINISH

        }
        //linha++;
    }
    fclose(reader);

}

void bicicletasReader();
void bicicletasWriter();
