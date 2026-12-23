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
        contador = 0;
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

Bicicleta* bicicletasReader(int *contador)
{
    int reader_size;

    FILE* reader = fopen(file_bicicletas,"rb");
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

    Bicicleta *bicicletas = malloc(*contador * sizeof(Bicicleta));

    if(bicicletas == NULL)
    {
        printf("MEMORIA INSUFICIENTE!\n");
        fclose(reader);
        *contador = 0;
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

void bicicletasContEstado(int *disponiveis, int *alugadas, int *manutencao)
{
    *disponiveis = 0;
    *alugadas = 0;
    *manutencao = 0;
    int contador = 0;
    Bicicleta *bicicletas = bicicletasReader(&contador);
    if (bicicletas == NULL || contador == 0)
    {
        printf("NAO EXISTEM BICICLETAS REGISTADAS!\n");
        free(bicicletas);
        return;
    }

    for (int i = 0; i < contador; i++)
    {
        if(bicicletas[i].estado == 'D')
            (*disponiveis)++;
        else if(bicicletas[i].estado == 'A')
            (*alugadas)++;
        else if(bicicletas[i].estado == 'M')
            (*manutencao)++;
    }

    free(bicicletas);
}

int bicicletasEdit(int id, char n_est)
{
    FILE* edit = fopen(file_bicicletas, "rb+");

    if (edit == NULL)
    {
        printf("ERRO AO ABRIR FICHEIRO!\n");
        return 0;
    }

    Bicicleta bicicleta;

    while (fread(&bicicleta, sizeof(Bicicleta), 1, edit) == 1)
    {
        if (bicicleta.id == id)
        {
            bicicleta.estado = n_est;

            fseek(edit, -(long)sizeof(Bicicleta), SEEK_CUR);

            if (fwrite(&bicicleta, sizeof(Bicicleta), 1, edit) != 1)
            {
                printf("ERRO AO ATUALIZAR BICICLETA!\n");
                fclose(edit);
                return 0;
            }

            fclose(edit);
            return 1;
        }
    }

    printf("BICICLETA NAO ENCONTRADA!\n");
    fclose(edit);

    return 0;
}



