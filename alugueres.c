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

    if (bicicletas ==NULL)
    {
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


    for (i=0; i< contador; i++)
    {

        if(bicicletas[i].estado=='D'&& strcmp(bicicletas[i].tipo, tipo) == 0)
        {
            printf("id %d -- Tipo%s\n",bicicletas[i].id, bicicletas[i].tipo);
        }
    }

    printf("\nSelecione a Bicicleta(ID):");
    scanf("%d", &idEscolhido);

    //PROCURA A BICICLETA ESCOLHIDA NO CONJUNTO
    for (i = 0; i < contador; i++)
    {
        if (bicicletas[i].id == idEscolhido)
        {
            pos = i; //guarda a posicao onde ela esta
            break;   //encontrou, nao precisa continuar a procurar
        }
    }
//o ciclo fecha aqui: procurar e uma coisa, decidir e outra

//VERIFICA SE EXISTE E SE ESTA DISPONIVEL
    if (pos == -1 || bicicletas[pos].estado != 'D')
    {
        //pos -1 quer dizer que o ciclo acabou sem encontrar
        printf("Bicicleta nao disponivel!\n");
        free(bicicletas); //liberta a memoria antes de sair
        return;
    }

//MUDA O ESTADO: DE DISPONIVEL (D) PARA ALUGADA (A)
    bicicletas[pos].estado = 'A';

//REGRAVA O FICHEIRO INTEIRO COM O ESTADO NOVO
//sem isto, ao fechar o programa o levantamento desaparecia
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
    free(bicicletas); //ja nao precisamos do conjunto em memoria
}
