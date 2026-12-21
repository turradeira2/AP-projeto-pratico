#include "bicicletas.h"

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"
#include "structs.h"
#include "tipos.h"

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
    if (strcmp(nTipo, "BTT") == 0)
        bicicleta->tipo = BTT;
    else if (strcmp(nTipo, "ESTRADA") == 0)
        bicicleta->tipo = ESTRADA;
    else if (strcmp(nTipo, "ELETRICA") == 0)
        bicicleta->tipo = ELETRICA;
    else if (strcmp(nTipo, "INFANTIL") == 0)
        bicicleta->tipo = INFANTIL;
    else
    {
        free(bicicleta);
        return NULL;
    }

    bicicleta->estado = (EstadoBclt)nEstado[0];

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
        if(strcmp(buffer, "<") == NULL || strcmp(buffer,""))//isto é para ignorar o cabeçalho no txt de instalaçao
        {
            fscanf(reader,"%d %20s %c",&Bicicleta.id, &Bicicleta.tipo, &Bicicleta.estado );//TODO FINISH

        }
        linha++;
    }
    fclose(reader);
    //fscanf(reader,"%d %20s %c",&Bicicleta.id, Bicicleta.tipo, &Bicicleta.estado );//TODO FINISH

}

void bicicletasReader();
void bicicletasWriter();
