#include "bicicletas.h"

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"

extern const char file_bicicletas_inst[];
extern const char file_bicicletas[];

Bicicleta* alocaBicicletas()
{
    Bicicleta* bicicletas = (Bicicleta*)malloc(CAPACIDADE_MAX * sizeof(Bicicleta));

    if (bicicletas == NULL)
    {
        printf("MEMORIA INSUFICIENTE!\n");
        return NULL;
    }

    return bicicletas;
}

void bicicletasInstaller()
{
    int id;
    char tipo[20];
    char estado;
    int contador = 0;

    char buffer[256];
    FILE* reader = fopen(file_bicicletas_inst,"r");

    if(reader == NULL)
    {
        printf("ERRO A ABRIR FICHEIRO!\n");
        exit(1);
    }

    fgets(buffer,sizeof(buffer),reader); //isto é para ignorar o cabeçalho no txt de instalaçao

    Bicicleta* bicicletas = alocaBicicletas();

    if(bicicletas == NULL)
    {
        fclose(reader);
        return;
    }

    while(fscanf(reader, "%d %19s %c", &id, tipo, &estado) == 3)
    {
        if (contador >= CAPACIDADE_MAX)
        {
            //printf("CAPACIDADE MAXIMA EXCEDIDA!\n");
            break;
        }

        bicicletas[contador].id = id;
        strcpy(bicicletas[contador].tipo, tipo);
        bicicletas[contador].estado = estado;

        contador++;
    }

    fclose(reader);

    FILE *file = fopen(file_bicicletas,"wb");
    if (file == NULL)
    {
        printf("ERRO A ABRIR FICHEIRO BINARIO!\n");
        free(bicicletas);
        return;
    }

    size_t gravadas = fwrite(bicicletas, sizeof(Bicicleta),contador,file);

    //fwrite(bicicletas, sizeof(Bicicleta), contador, file);
    fclose(file);
    if (gravadas != (size_t)contador)
        printf("ERRO AO GRAVAR BICICLETAS!\n");
    else
    {
        printf("Foram carregadas %d bicicletas.\n", contador);
    }

    free(bicicletas);

    /*free(buffer);*/ //vou apagar, não precisa porque nao é malloc e pode dar problemas no futuro!

    printf("Foram carregadas %d bicicletas.\n", contador);
}

void bicicletasWriter()
{


}

void bicicletasReader();

