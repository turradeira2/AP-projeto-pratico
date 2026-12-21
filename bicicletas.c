#include "bicicletas.h"

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"
#include "structs.h"
#include "tipos.h"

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
    //bicicleta->tipo = (Bicicleta*) nTipo(nId * nTipo * size(Bicicleta.tipo)); /*TODO: FIX*/
    //bicicleta->estado = nEstado;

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

    while(fgets(buffer,sizeof(buffer),reader) != NULL) // aqui sai o linha, entra sizeof(buffer) comotamanho maximo
    {
        if(strcmp(buffer, "<") == NULL || strcmp(buffer,""))
        {
            fscanf(reader,"%d %20s %c",&Bicicleta.id, &Bicicleta.tipo, &Bicicleta.estado );//TODO FINISH

        }
        linha++;
    }

    //fscanf(reader,"%d %20s %c",&Bicicleta.id, Bicicleta.tipo, &Bicicleta.estado );//TODO FINISH

}

void bicicletasReader();
void bicicletasWriter();
