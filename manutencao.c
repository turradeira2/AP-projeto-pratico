#include "manutencao.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bicicletas.h"

const char file_manutencao[] = "manutencao.bin";

Manutencao* alocaManutencao()
{
    Manutencao* manutencao = (Manutencao*)malloc(sizeof(Manutencao));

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

    int contador = 0;
    int bic_valid = 0;


    FILE* file = fopen(file_manutencao, "ab");

    if (file == NULL)
    {
        printf("ERRO AO ABRIR FICHEIRO DE MANUTENCAO!\n");
        return;
    }

    Manutencao* manutencao = alocaManutencao();

    if(manutencao == NULL)
    {
        fclose(file);
        return;
    }

    //resgistar nova manutençao
    Bicicleta *bicicletas = bicicletasReader(&contador);
    if (bicicletas == NULL)
    {
        printf("ERRO AO LER BICICLETAS!\n");
        return;
    }

    do
    {
        printf("Inserir ID de Bicicleta: ");
        scanf("%d", &id_bicicleta);

        bic_valid = 0;

        for (int i = 0; i < contador; i++)
        {
            if (bicicletas[i].id == id_bicicleta && bicicletas[i].estado == 'D')
            {
                bic_valid = 1;
                break;
            }

        }

        if (!bic_valid)
        {
            printf("ID DE BICICLETA INVALIDO OU JÁ EM MANUTENÇÃO!\n");
        }

    }
    while (!bic_valid);

    free(bicicletas);

    printf("Inserir motivo de manutencao: '.' para terminar");
    motivo[0] = '\0';

    while(1)
    {
        char linha[256];

        if (fgets(linha, sizeof(linha), stdin) == NULL)
            break;

        if (strcmp(linha, ".\n") == 0 || strcmp(linha, ".") == 0)
            break;

        if (strlen(motivo) + strlen(linha) < sizeof(motivo))
            strcat(motivo, linha);
        else
        {
            printf("LIMITE DE CARACTERES ATINGIDO!\n");
            break;
        }
    }

    strcpy(manutencao->motivo, motivo);

    printf("\n%s\n",motivo);

    manutencao->entrada = lerDatahora();
    manutencao->saida = (Datahora)
    {
        0
    };

    bicicletasEdit(id_bicicleta,'M');

    // Gravar manutenção no ficheiro binário
    if (fwrite(manutencao, sizeof(Manutencao), 1, file) != 1)
    {
        printf("ERRO AO GRAVAR MANUTENCAO!\n");
        free(manutencao);
        fclose(file);
        return;
    }
    else
    {
        printf("MANUTENCAO REGISTADA COM SUCESSO!\n");
    }

    free(manutencao);
}


