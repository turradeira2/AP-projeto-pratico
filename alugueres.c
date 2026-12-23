#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "alugueres.h"
#include "bicicletas.h"
#include "structs.h"
#include "tarifarios.h"
#include "common.h"

const char file_aluguer[] = "aluguer.bin";

Aluguer* alocaAluguer()
{
    Aluguer* aluguer = malloc(sizeof(Aluguer));

    if(aluguer == NULL)
    {
        printf("MEMORIA INSUFICIENTE!\n");
        return NULL;
    }

    return aluguer;
}

void gerarRecibo(const Aluguer *aluguer)
{
    char nomeFicheiro[50];

    if (tipo == 1)
    {
        snprintf(nomeFicheiro, sizeof(nomeFicheiro),"recibo_%d_inicio.txt", aluguer->id);
    }
    else
    {
        snprintf(nomeFicheiro, sizeof(nomeFicheiro),"recibo_%d_fim.txt", aluguer->id);
    }

    FILE *recibo = fopen(nomeFicheiro, "a");

    if(recibo == NULL)
    {
        printf("ERRO AO CRIAR O RECIBO!\n");
        return;
    }

    fprintf(recibo, "========================================\n");
    fprintf(recibo, "                 RECIBO \n");
    fprintf(recibo, "========================================\n\n");

    fprintf(recibo, "ID do aluguer: %d\n", aluguer->id);
    fprintf(recibo, "ID da bicicleta: %d\n", aluguer->idBicicleta);
    fprintf(recibo, "Tipo de bicicleta: %s\n", tipoBicicleta);

    fprintf(recibo, "\nData de inicio:\n");
    fprintf(recibo, "%02d/%02d/%04d\n", aluguer->inicio.dia, aluguer->inicio.mes, aluguer->inicio.ano);
    fprintf(recibo, "Hora de inicio: %02d:%02d\n", aluguer->inicio.hora, aluguer->inicio.minuto);
    fprintf(recibo, "\nEstado: Ativo\n");
    fprintf(recibo, "Valor: Por calcular\n");
    fprintf(recibo, "========================================\n\n");

    if (tipo == 2)
    {
        fprintf(recibo, "\nDATA DE CONCLUSAO\n");
        fprintf(recibo, "%02d/%02d/%04d - %02d:%02d\n", aluguer->fim.dia, aluguer->fim.mes, aluguer->fim.ano, aluguer->fim.hora, aluguer->fim.minuto);
        fprintf(recibo, "\nVALOR TOTAL: %.2f EUR\n", aluguer->valorPago);
    }
    else
    {
        fprintf(recibo,"\nESTADO: ALUGUER ATIVO\n");
    }

    fclose(recibo);
    printf("RECIBO GERADO COM SUCESSO!\n");
}

int gerarIdAluguer()
{
    FILE* reader = fopen(file_aluguer, "rb");

    if (reader == NULL)
        return 1;

    Aluguer aluguer;
    int maiorId = 0;

    while (fread(&aluguer, sizeof(Aluguer), 1, reader) == 1)
    {
        if (aluguer.id > maiorId)
            maiorId = aluguer.id;
    }

    fclose(reader);

    return maiorId + 1;
}

void regAluguer()
{
    int id;
    int idBicicleta;
    char tipoBicicleta[20];
    float valorPago;
    char estado; // A=ativo, C=concluido, X=cancelado

    int contador = 0;
    int bic_valid = 0;

    FILE* file = fopen(file_aluguer,"ab");

    if(file == NULL)
    {
        printf("ERRO AO ABRIR FICHEIRO DE ALUGUERES!\n");
        return;
    }

    Aluguer* aluguer = alocaAluguer();

    if(aluguer == NULL)
    {
        fclose(file);
        return;
    }

    //registar novo aluguer
    Bicicleta *bicicletas = bicicletasReader(&contador);
    if (bicicletas == NULL)
    {
        printf("ERRO AO LER BICICLETAS!\n");
        free(aluguer);
        fclose(file);
        return;
    }

    do
    {
        printf("Inserir Tipo de Bicicleta:\n(BTT, ESTRADA, ELETRICA, INFANTIL)\n> ");
        scanf("%19s", tipoBicicleta);

        if (strcmp(tipoBicicleta, "BTT") == 0 || strcmp(tipoBicicleta, "btt") == 0 || strcmp(tipoBicicleta, "B") == 0 || strcmp(tipoBicicleta, "b") == 0)
        {
            strcpy(tipoBicicleta, "BTT");
            bic_valid = 1;
        }
        else if (strcmp(tipoBicicleta, "ESTRADA") == 0 || strcmp(tipoBicicleta, "estrada") == 0)
        {
            strcpy(tipoBicicleta, "ESTRADA");
            bic_valid = 1;
        }
        else if (strcmp(tipoBicicleta, "ELETRICA") == 0 || strcmp(tipoBicicleta, "eletrica") == 0)
        {
            strcpy(tipoBicicleta, "ELETRICA");
            bic_valid = 1;
        }
        else if (strcmp(tipoBicicleta, "INFANTIL") == 0 || strcmp(tipoBicicleta, "infantil") == 0 || strcmp(tipoBicicleta, "I") == 0 || strcmp(tipoBicicleta, "i") == 0)
        {
            strcpy(tipoBicicleta, "INFANTIL");
            bic_valid = 1;
        }
        else if (strcmp(tipoBicicleta, "E") == 0 || strcmp(tipoBicicleta, "e") == 0)
        {
            printf("Especifique o tipo:\n");
            printf("1) ESTRADA\n");
            printf("2) ELETRICA\n> ");

            char opcao;
            scanf(" %c", &opcao);
            if(opcao == '1')
            {
                strcpy(tipoBicicleta, "ESTRADA");
                bic_valid = 1;
            }
            else if (opcao == '2')
            {
                strcpy(tipoBicicleta, "ELETRICA");
                bic_valid = 1;
            }
        }

        if (!bic_valid)
        {
            printf("OPCAO INVALIDA!\n");
        }
        //
    }while (!bic_valid);

    bic_valid = 0;
    for(int i=0; i < contador; i++)
    {
        if(strcmp(bicicletas[i].tipo, tipoBicicleta)== 0 && bicicletas[i].estado == 'D')
        {
            idBicicleta = bicicletas[i].id;
            bic_valid = 1;
            break;
        }
    }

    if(!bic_valid)
    {
        printf("NAO EXISTEM BICICLETAS DISPONIVEIS DESSE TIPO!\n");
    }

    aluguer->id = gerarIdAluguer();
    aluguer->idBicicleta = idBicicleta;
    aluguer->inicio = lerDatahora();
    aluguer->fim = (Datahora){0};
    aluguer->valorPago = 0;
    aluguer->estado = 'A';

    if (fwrite(aluguer, sizeof(Aluguer), 1, file) == 1)
    {
        printf("ALUGUER REGISTADO! ID: %d\n", aluguer->id);

        bicicletasEdit(idBicicleta, 'A');

        gerarRecibo(aluguer, 1);
    }
    else
    {
        printf("ERRO AO REGISTAR ALUGUER!\n");
    }


    free(bicicletas);
    free(aluguer);
    fclose(file);
}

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

    }
}
