#include "manutencao.h"

#include <stdio.h>

#include "bicicletas.h"

const char file_manutencao[] = "manutencao.bin"

Manutencao* alocaManutencao()
{
    Manutencao* manutencao = (Manutencao*)malloc(sizeof(Manutencao))

    if(manutencao == NULL)
    {
        printf("MEMORIA INSUFICIENTE!\n");
        return NULL;
    }

    return manutencao;
}

void regManutencao()
{
    int id_bicicleta;
    char motivo[256];

    int bic_valid=0;

    FILE* file;

    do
    {
        file = fopen(file_manutencao,"rb");

        if(file == NULL)
        {
            file = fopen(file_manutencao,"wb");
            fclose(file);
        }
    }
    while(file != NULL);

    Manutencao* manutencao = alocaManutencao();

    if(manutencao == NULL)
    {
        fclose(file);
        return;
    }

    //resgistar nova manutençao
    do
    {
        do //validaçao id bicicleta
        {
            printf("Inserir ID de Bicicleta: ");
            scanf("%d",&id_bicicleta);
            if(id_bicicleta == bicicletasReader(i).id)
            {
                bic_valid = 1;
            }
        }
        while(bic_valid == 0);
        //escrever motivo
        printf("inserir motivo de Manutenção: (MAXIMO 256 CARACTERES)\n");
        scanf("%s",motivo);
    }

}

/*
Bicicleta* bicicletasReader(int *contador)
{
    int reader_size;

    FILE* reader = fopen(file_bicicletas,"rb");
    if (reader == NULL)
    {
        printf("ERRO A ABRIR FICHEIRO BINARIO!\n");
        return NULL;
    }

    if (reader == NULL)
    {
        printf("ERRO A ABRIR FICHEIRO BINARIO!\n");
        return NULL;
    }

    fseek(reader, 0, SEEK_END);
    reader_size = ftell(reader);
    rewind(reader);

    if (reader_size < 0 || reader_size % sizeof(Bicicleta) != 0)
    {
        printf("FICHEIRO BINARIO INVALIDO!\n");
        fclose(reader);
        *contador = 0;
        return NULL;
    }

    *contador = reader_size / sizeof(Bicicleta);

    Bicicleta *bicicletas = alocaBicicletas();

    if(bicicletas == NULL)
    {
        fclose(reader);
        return NULL;
    }

    size_t lidos = fread(bicicletas,sizeof(Bicicleta),*contador,reader);

    fclose(reader);

    if (lidos != (size_t)*contador)
    {
        printf("ERRO AO LER BICICLETAS!\n");
        free(bicicletas);
        *contador = 0;
        return NULL;
    }

    return(bicicletas);

}

void bicicletasList()
{
    int contador = 0;
    Bicicleta *bicicletas = bicicletasReader(&contador);
    if (bicicletas == NULL || contador == 0)
    {
        printf("NAO EXISTEM BICICLETAS REGISTADAS!\n");
        free(bicicletas);
        return;
    }
    printf("%-10s %-20s %-10s\n\n", "ID", "TIPO", "ESTADO");

    for (int i = 0; i < contador; i++)
    {
        printf("%-10d %-20s %-10c\n",bicicletas[i].id,bicicletas[i].tipo,bicicletas[i].estado);
    }

    free(bicicletas);
}
*/
