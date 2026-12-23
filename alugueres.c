
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "alugueres.h"
#include "bicicletas.h"
#include "structs.h"
#include "tarifarios.h"
#include "common.h"

extern const char file_bicicletas[];

const char file_aluguer[] = "aluguer.bin";

Aluguer* alocaAluguer()
{
    Aluguer* aluguer = malloc(sizeof(Aluguer));

    if (aluguer == NULL)
    {
        printf("MEMORIA INSUFICIENTE!\n");
        return NULL;
    }

    return aluguer;
}

void gerarRecibo(const Aluguer *aluguer,
                 const char tipoBicicleta[],
                 int tipoRecibo)
{
    char nomeFicheiro[50];

    if (tipoRecibo == 1)
    {
        snprintf(nomeFicheiro, sizeof(nomeFicheiro),
                 "recibo_%d_inicio.txt", aluguer->id);
    }
    else if (tipoRecibo == 2)
    {
        snprintf(nomeFicheiro, sizeof(nomeFicheiro),
                 "recibo_%d_fim.txt", aluguer->id);
    }
    else
    {
        return;
    }

    FILE *recibo = fopen(nomeFicheiro, "w");

    if (recibo == NULL)
    {
        printf("ERRO AO CRIAR O RECIBO!\n");
        return;
    }

    fprintf(recibo, "========================================\n");
    fprintf(recibo, "                 RECIBO\n");
    fprintf(recibo, "========================================\n\n");

    fprintf(recibo, "ID do aluguer: %d\n", aluguer->id);
    fprintf(recibo, "ID da bicicleta: %d\n", aluguer->idBicicleta);
    fprintf(recibo, "Tipo de bicicleta: %s\n", tipoBicicleta);

    fprintf(recibo, "\nDATA DE INICIO\n");
    fprintf(recibo, "%02d/%02d/%04d\n",
            aluguer->inicio.dia,
            aluguer->inicio.mes,
            aluguer->inicio.ano);

    fprintf(recibo, "Hora de inicio: %02d:%02d\n",
            aluguer->inicio.hora,
            aluguer->inicio.minuto);

    if (tipoRecibo == 1)
    {
        fprintf(recibo, "\nEstado: Aluguer ativo\n");
        fprintf(recibo, "Valor: Por calcular\n");
    }
    else
    {
        fprintf(recibo, "\nDATA DE CONCLUSAO\n");
        fprintf(recibo, "%02d/%02d/%04d - %02d:%02d\n",
                aluguer->fim.dia,
                aluguer->fim.mes,
                aluguer->fim.ano,
                aluguer->fim.hora,
                aluguer->fim.minuto);

        fprintf(recibo, "\nEstado: Aluguer concluido\n");
        fprintf(recibo, "VALOR TOTAL: %.2f EUR\n",
                aluguer->valorPago);
    }

    fprintf(recibo, "\n========================================\n");

    fclose(recibo);

    printf("RECIBO GERADO COM SUCESSO: %s\n", nomeFicheiro);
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
    int idBicicleta = -1;
    char tipoBicicleta[20];

    int contador = 0;
    int bic_valid = 0;

    FILE* file = fopen(file_aluguer, "ab");

    if (file == NULL)
    {
        printf("ERRO AO ABRIR FICHEIRO DE ALUGUERES!\n");
        return;
    }

    Aluguer* aluguer = alocaAluguer();

    if (aluguer == NULL)
    {
        fclose(file);
        return;
    }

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
        printf("Inserir Tipo de Bicicleta:\n");
        printf("(BTT, ESTRADA, ELETRICA, INFANTIL)\n> ");

        if (scanf("%19s", tipoBicicleta) != 1)
        {
            free(bicicletas);
            free(aluguer);
            fclose(file);
            return;
        }

        if (strcmp(tipoBicicleta, "BTT") == 0 ||
            strcmp(tipoBicicleta, "btt") == 0 ||
            strcmp(tipoBicicleta, "B") == 0 ||
            strcmp(tipoBicicleta, "b") == 0)
        {
            strcpy(tipoBicicleta, "BTT");
            bic_valid = 1;
        }
        else if (strcmp(tipoBicicleta, "ESTRADA") == 0 ||
                 strcmp(tipoBicicleta, "estrada") == 0)
        {
            strcpy(tipoBicicleta, "ESTRADA");
            bic_valid = 1;
        }
        else if (strcmp(tipoBicicleta, "ELETRICA") == 0 ||
                 strcmp(tipoBicicleta, "eletrica") == 0)
        {
            strcpy(tipoBicicleta, "ELETRICA");
            bic_valid = 1;
        }
        else if (strcmp(tipoBicicleta, "INFANTIL") == 0 ||
                 strcmp(tipoBicicleta, "infantil") == 0 ||
                 strcmp(tipoBicicleta, "I") == 0 ||
                 strcmp(tipoBicicleta, "i") == 0)
        {
            strcpy(tipoBicicleta, "INFANTIL");
            bic_valid = 1;
        }
        else if (strcmp(tipoBicicleta, "E") == 0 ||
                 strcmp(tipoBicicleta, "e") == 0)
        {
            printf("Especifique o tipo:\n");
            printf("1) ESTRADA\n");
            printf("2) ELETRICA\n> ");

            char opcao;
            scanf(" %c", &opcao);

            if (opcao == '1')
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
            printf("OPCAO INVALIDA!\n");

    } while (!bic_valid);

    bic_valid = 0;

    for (int i = 0; i < contador; i++)
    {
        if (strcmp(bicicletas[i].tipo, tipoBicicleta) == 0 &&
            bicicletas[i].estado == 'D')
        {
            idBicicleta = bicicletas[i].id;
            bic_valid = 1;
            break;
        }
    }

    if (!bic_valid)
    {
        printf("NAO EXISTEM BICICLETAS DISPONIVEIS DESSE TIPO!\n");

        free(bicicletas);
        free(aluguer);
        fclose(file);
        return;
    }

    aluguer->id = gerarIdAluguer();
    aluguer->idBicicleta = idBicicleta;
    aluguer->inicio = lerDatahora();
    aluguer->fim = (Datahora){0};
    aluguer->valorPago = 0;
    aluguer->estado = 'A';

    if (!bicicletasEdit(idBicicleta, 'A'))
    {
        printf("ERRO AO ATUALIZAR ESTADO DA BICICLETA!\n");
    }
    else if (fwrite(aluguer, sizeof(Aluguer), 1, file) != 1)
    {
        printf("ERRO AO REGISTAR ALUGUER!\n");
        bicicletasEdit(idBicicleta, 'D');
    }
    else
    {
        printf("ALUGUER REGISTADO! ID: %d\n", aluguer->id);

        gerarRecibo(aluguer, tipoBicicleta, 1);
    }

    free(bicicletas);
    free(aluguer);
    fclose(file);
}

void levantamento()
{
    int contador = 0;
    int totalTar = 0;
    int idEscolhido;
    int pos = -1;

    char tipo[20];

    Bicicleta *bicicletas = bicicletasReader(&contador);

    if (bicicletas == NULL)
    {
        printf("ERRO NO LEVANTAMENTO!\n");
        return;
    }

    Tarifarios *tarifarios = tarifariosReader(&totalTar);

    if (tarifarios == NULL)
    {
        printf("ERRO AO LER TARIFARIOS!\n");
        free(bicicletas);
        return;
    }

    printf("+------------------------------------------+\n");
    printf("|              TARIFARIO                   |\n");
    printf("+------------------------------------------+\n");

    for (int i = 0; i < totalTar; i++)
    {
        printf("| %-10s  %5.2f/hora   %6.2f/dia      |\n",
               tarifarios[i].tipo,
               tarifarios[i].precoHora,
               tarifarios[i].precoDia);
    }

    printf("+------------------------------------------+\n");

    printf("A partir de %dh paga diaria. Aluguer longo: %d%% desconto.\n",
           LIMIAR_DIARIO,
           DESCONTO_LONGA_DURACAO);

    free(tarifarios);

    printf("\nTipo de bicicleta (MAIUSCULAS): ");
    scanf("%19s", tipo);

    printf("\nBicicletas disponiveis:\n");

    for (int i = 0; i < contador; i++)
    {
        if (bicicletas[i].estado == 'D' &&
            strcmp(bicicletas[i].tipo, tipo) == 0)
        {
            printf("ID %d -- Tipo: %s\n",
                   bicicletas[i].id,
                   bicicletas[i].tipo);
        }
    }

    printf("\nSelecione a Bicicleta (ID): ");
    scanf("%d", &idEscolhido);

    for (int i = 0; i < contador; i++)
    {
        if (bicicletas[i].id == idEscolhido &&
            bicicletas[i].estado == 'D' &&
            strcmp(bicicletas[i].tipo, tipo) == 0)
        {
            pos = i;
            break;
        }
    }

    if (pos == -1)
    {
        printf("BICICLETA NAO DISPONIVEL!\n");
        free(bicicletas);
        return;
    }

    if (!bicicletasEdit(idEscolhido, 'A'))
    {
        printf("ERRO AO ATUALIZAR ESTADO DA BICICLETA!\n");
        free(bicicletas);
        return;
    }

    printf("Bicicleta %d levantada com sucesso!\n", idEscolhido);

    free(bicicletas);
}
