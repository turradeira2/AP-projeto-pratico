#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "alugueres.h"
#include "bicicletas.h"
#include "structs.h"
#include "tarifarios.h"
#include "common.h"

void levantamento()
{
    //procurar bicicletas de um certo tipo
    int contador = 0;
    char tipo[20];
    int i;
    Bicicleta *bicicletas= bicicletasReader(&contador);

    //Selecionar o ID escolhido
    int idEscolhido;
    int pos = -1;

    // mostar tarifario antes de escolher o tipo
    int totalTar = 0;
    Tarifarios *tarifarios = tarifariosReader(&totalTar);

    if (bicicletas ==NULL){
        printf("Erro no levantamento");
        return;
    }



        printf("+------------------------------------------+\n");
        printf("|              TARIFARIO                   |\n");
        printf("+------------------------------------------+\n");
        for (i = 0; i < totalTar; i++)
        {
            printf("| %-10s  %5.2f/hora   %6.2f/dia      |\n",
                   tarifarios[i].tipo, tarifarios[i].precoHora, tarifarios[i].precoDia);
        }
        printf("+------------------------------------------+\n");
        printf("A partir de %dh paga diaria. Aluguer longo: %d%% desconto.\n",
               LIMIAR_DIARIO, DESCONTO_LONGA_DURACAO);
        free(tarifarios);

    printf("\n Tipo de bicicleta(MAIUSCULAS):");
    scanf("%19s",tipo);


    for (i=0;i< contador;i++)
    {

        if(bicicletas[i].estado=='D'&& strcmp(bicicletas[i].tipo, tipo) == 0){
            printf("id %d -- Tipo%s\n",bicicletas[i].id, bicicletas[i].tipo);
        }
    }

    printf("\nSelecione a Bicicleta(ID):");
    scanf("%d", &idEscolhido);

   for (i = 0; i < contador; i++)
    {
        if (bicicletas[i].id == idEscolhido)
        {
        pos = i;
        break;
        }
        if (pos == -1 || bicicletas[pos].estado != 'D')
        {
        printf("Bicicleta nao disponivel!\n");
        free(bicicletas);
        return;
        }

        //REGISTRANDO BICICLETA SELECIONADA
        bicicletas[pos].estado = 'A';
        FILE *file = fopen("bicicletas.bin", "wb");
        if (file == NULL)
        {
        printf("ERRO AO GRAVAR!\n");
        free(bicicletas);
        return;
        }
        fwrite(bicicletas, sizeof(Bicicleta), contador, file);
        fclose(file);
        printf("Bicicleta %d levantada com sucesso!\n", idEscolhido);
        free(bicicletas);
        }
        //VERIFICA SE GRAVOU
        FILE *file = fopen("bicicletas.bin", "wb");
        if (file == NULL)
        {
            printf("ERRO AO GRAVAR!\n");
            free(bicicletas);
            return;
        }
        fwrite(bicicletas, sizeof(Bicicleta), contador, file);
        fclose(file);
        printf("Bicicleta %d levantada com sucesso!\n", idEscolhido);
        }

