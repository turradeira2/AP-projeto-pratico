#include "tarifarios.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"

extern const char file_tarifario_inst[];
extern const char file_tarifarios[];

Tarifarios* alocaTarifarios()
{
    Tarifarios* tarifarios =(Tarifarios*)malloc(4*sizeof(Tarifarios));
    if(tarifarios == NULL)
    {
        printf("MEMORIA INSUFICIENTE!\n");
        return NULL;
    }

    return tarifarios;
}

void tarifariosInstaller()
{
    char tipo[20];
    float precoHora;
    float precoDia;

    int contador = 0;

    char buffer[256];
    FILE* reader = fopen(file_tarifario_inst,"r");

    if(reader == NULL)
    {
        printf("ERRO A ABRIR FICHEIRO!\n");
        exit(1);
    }

    fgets(buffer,sizeof(buffer),reader);

    Tarifarios* tarifarios = alocaTarifarios();
    if(tarifarios == NULL)
    {
        fclose(reader);
        return;
    }

    while(fscanf(reader,"%19s %f %f", tipo, &precoHora, &precoDia) == 3)
    {
        strcpy(tarifarios[contador].tipo, tipo);
        tarifarios[contador].precoHora = precoHora;
        tarifarios[contador].precoDia = precoDia;

        contador++;
    }

    fclose(reader);

    FILE* file = fopen(file_tarifarios,"wb");
    if (file == NULL)
    {
        printf("ERRO A ABRIR FICHEIRO BINARIO!\n");
        free(tarifarios);
        return;
    }

    //fwrite(tarifarios,sizeof(Tarifarios),contador,file);
    size_t gravados = fwrite(tarifarios,sizeof(Tarifarios),contador,file);
    fclose(file);

    if (gravados != (size_t)contador)
        printf("ERRO AO GRAVAR TARIFARIOS!\n");
    else
        printf("Foram carregados %d tarifarios.\n", contador);

    //tirei o free buffer , visto q nao é um malloc pode darproblemas

    free(tarifarios);
}
