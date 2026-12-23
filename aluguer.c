#include "aluguer.h"

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"
#include "bicicletas.h"
#include "manutencao.h"
#include "tarifarios.h"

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

long diasAteData(Datahora data)
{
    int ano = data.ano - 1;

    long dias = 365L * ano + ano / 4 - ano / 100 + ano / 400;

    int diasMes[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Ano bissexto
    if (data.ano % 400 == 0 || (data.ano % 4 == 0 && data.ano % 100 != 0))
        diasMes[1] = 29;

    for (int i = 0; i < data.mes - 1; i++)
        dias += diasMes[i];

    dias += data.dia - 1;

    return dias;
}

long converterMinutos(Datahora data)
{
    return diasAteData(data) * 1440L
         + data.hora * 60L
         + data.minuto;
}

int calcularHoras(Datahora inicio, Datahora fim)
{
    long diferenca = converterMinutos(fim)
                   - converterMinutos(inicio);

    if (diferenca <= 0)
        return 0;

    // Arredondamento por excesso
    return (int)((diferenca + 59) / 60);
}

int procurarTarifario(char tipo[], Tarifarios *tarifarios, int contador, Tarifarios *resultado)
{
    for (int i = 0; i < contador; i++)
    {
        if (strcmp(tarifarios[i].tipo, tipo) == 0)
        {
            *resultado = tarifarios[i];
            return 1;
        }
    }

    return 0;
}

float calcularValor(int H, Tarifarios tarifa)
{
    float valor;

    if (H < LIMIAR_DIARIO)
    {
        valor = tarifa.precoHora * H;

        if (H >= 4)
            valor -= valor * DESCONTO_LONGA_DURACAO / 100.0f;
    }
    else
    {
        int D = (H + 23) / 24;

        valor = tarifa.precoDia * D;
    }

    return valor;
}

int gerarRecibo(const Aluguer *aluguer, const char tipoBicicleta[], int tipoRecibo)
{
    char nomeFicheiro[50];

    if (tipoRecibo == 1)
        snprintf(nomeFicheiro, sizeof(nomeFicheiro),
                 "recibo_%d_inicio.txt", aluguer->id);
    else if (tipoRecibo == 2)
        snprintf(nomeFicheiro, sizeof(nomeFicheiro),
                 "recibo_%d_fim.txt", aluguer->id);
    else
        return 0;

    FILE *recibo = fopen(nomeFicheiro, "w");

    if (recibo == NULL)
    {
        printf("ERRO AO CRIAR O RECIBO!\n");
        return 0;
    }

    fprintf(recibo, "========================================\n");
    fprintf(recibo, "                  RECIBO\n");
    fprintf(recibo, "========================================\n\n");

    fprintf(recibo, "ID do aluguer: %d\n", aluguer->id);
    fprintf(recibo, "ID da bicicleta: %d\n", aluguer->idBicicleta);
    fprintf(recibo, "Tipo de bicicleta: %s\n", tipoBicicleta);

    fprintf(recibo, "\nDATA DE INICIO\n");
    fprintf(recibo, "%02d/%02d/%04d - %02d:%02d\n",
            aluguer->inicio.dia,
            aluguer->inicio.mes,
            aluguer->inicio.ano,
            aluguer->inicio.hora,
            aluguer->inicio.minuto);

    if (tipoRecibo == 1)
    {
        fprintf(recibo, "\nESTADO: ALUGUER ATIVO\n");
        fprintf(recibo, "VALOR: Por calcular\n");
    }
    else
    {
        fprintf(recibo, "\nDATA DE DEVOLUCAO\n");
        fprintf(recibo, "%02d/%02d/%04d - %02d:%02d\n",
                aluguer->fim.dia,
                aluguer->fim.mes,
                aluguer->fim.ano,
                aluguer->fim.hora,
                aluguer->fim.minuto);

        fprintf(recibo, "\nDURACAO: %d horas\n",
                calcularHoras(aluguer->inicio, aluguer->fim));

        fprintf(recibo, "ESTADO: CONCLUIDO\n");
        fprintf(recibo, "VALOR TOTAL: %.2f EUR\n",
                aluguer->valorPago);
    }

    fprintf(recibo, "\n========================================\n");

    fclose(recibo);

    printf("RECIBO GERADO: %s\n", nomeFicheiro);

    return 1;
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
        free(bicicletas);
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

        // Repor bicicleta como disponível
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

void registarDevolucao(void)
{
    int id;
    int encontrado = 0;
    int contadorBicicletas = 0;
    int contadorTarifarios = 0;

    Aluguer aluguer;
    Bicicleta *bicicletas;
    Tarifarios *tarifarios;
    Tarifarios tarifa;

    char tipoBicicleta[20];

    FILE *file = fopen(file_aluguer, "rb+");

    if (file == NULL)
    {
        printf("ERRO AO ABRIR FICHEIRO DE ALUGUERES!\n");
        return;
    }

    printf("ID DO ALUGUER A DEVOLVER: ");
    if (scanf("%d", &id) != 1)
    {
        printf("ID INVALIDO!\n");
        fclose(file);
        return;
    }

    // Procurar aluguer ativo
    while (fread(&aluguer, sizeof(Aluguer), 1, file) == 1)
    {
        if (aluguer.id == id && aluguer.estado == 'A')
        {
            encontrado = 1;
            fseek(file, -(long)sizeof(Aluguer), SEEK_CUR);
            break;
        }
    }

    if (!encontrado)
    {
        printf("ALUGUER NAO ENCONTRADO OU JA CONCLUIDO!\n");
        fclose(file);
        return;
    }

    // Ler bicicletas
    bicicletas = bicicletasReader(&contadorBicicletas);

    if (bicicletas == NULL)
    {
        printf("ERRO AO LER BICICLETAS!\n");
        fclose(file);
        return;
    }

    encontrado = 0;

    for (int i = 0; i < contadorBicicletas; i++)
    {
        if (bicicletas[i].id == aluguer.idBicicleta)
        {
            strcpy(tipoBicicleta, bicicletas[i].tipo);
            encontrado = 1;
            break;
        }
    }

    free(bicicletas);

    if (!encontrado)
    {
        printf("BICICLETA NAO ENCONTRADA!\n");
        fclose(file);
        return;
    }

    // Ler tarifarios
    tarifarios = tarifariosReader(&contadorTarifarios);

    if (tarifarios == NULL)
    {
        printf("ERRO AO LER TARIFARIOS!\n");
        fclose(file);
        return;
    }

    if (!procurarTarifario(tipoBicicleta, tarifarios,
                          contadorTarifarios, &tarifa))
    {
        printf("TARIFARIO NAO ENCONTRADO!\n");
        free(tarifarios);
        fclose(file);
        return;
    }

    free(tarifarios);

    // Registar data e hora da devolucao
    printf("\nDATA E HORA DA DEVOLUCAO\n");
    aluguer.fim = lerDatahora();

    // Calcular duracao
    int H = calcularHoras(aluguer.inicio, aluguer.fim);

    if (H <= 0)
    {
        printf("DATA DE DEVOLUCAO INVALIDA!\n");
        fclose(file);
        return;
    }

    // Calcular valor
    aluguer.valorPago = calcularValor(H, tarifa);
    aluguer.estado = 'C';

    // Repor bicicleta como disponivel
    if (!bicicletasEdit(aluguer.idBicicleta, 'D'))
    {
        printf("ERRO AO REPOR BICICLETA COMO DISPONIVEL!\n");
        fclose(file);
        return;
    }

    // Atualizar aluguer no ficheiro binario
    if (fwrite(&aluguer, sizeof(Aluguer), 1, file) != 1)
    {
        printf("ERRO AO ATUALIZAR ALUGUER!\n");

        // Tentar repor o estado anterior da bicicleta
        bicicletasEdit(aluguer.idBicicleta, 'A');

        fclose(file);
        return;
    }

    fclose(file);

    // Gerar recibo final
    gerarRecibo(&aluguer, tipoBicicleta, 2);

    if (!gerarRecibo(&aluguer, tipoBicicleta, 2))
        printf("NAO FOI POSSIVEL GERAR O RECIBO FINAL!\n");

    // Mostrar talão na consola
    printf("\n========================================\n");
    printf("             TALAO FINAL\n");
    printf("========================================\n");
    printf("ID do aluguer: %d\n", aluguer.id);
    printf("ID da bicicleta: %d\n", aluguer.idBicicleta);
    printf("Tipo: %s\n", tipoBicicleta);
    printf("Duracao: %d horas\n", H);
    printf("Valor a pagar: %.2f EUR\n", aluguer.valorPago);
    printf("Estado: CONCLUIDO\n");
    printf("========================================\n");
}

