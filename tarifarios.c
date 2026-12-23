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

float calcularValor(long minutos, Tarifarios tarifa)
{
    float horas = minutos / 60.0f;
    float valor;

    if (horas <= LIMIAR_DIARIO)
        valor = horas * tarifa.precoHora;
    else
        valor = (horas / 24.0f) * tarifa.precoDia;

    return valor;
}

long converterMinutos(Datahora data)
{
    long dias = data.ano * 365L
              + data.mes * 30L
              + data.dia;

    return dias * 1440L + data.hora * 60L + data.minuto;
}

Tarifarios* tarifariosReader(int *contador)
{
    *contador = 0;

    FILE* file = fopen(file_tarifarios, "rb");

    if (file == NULL)
        return NULL;

    fseek(file, 0, SEEK_END);
    long tamanho = ftell(file);
    rewind(file);

    if (tamanho <= 0 || tamanho % sizeof(Tarifarios) != 0)
    {
        fclose(file);
        return NULL;
    }

    *contador = (int)(tamanho / sizeof(Tarifarios));

    Tarifarios* tarifarios = malloc(*contador * sizeof(Tarifarios));

    if (tarifarios == NULL)
    {
        *contador = 0;
        fclose(file);
        return NULL;
    }

    if (fread(tarifarios, sizeof(Tarifarios), *contador, file)
        != (size_t)*contador)
    {
        free(tarifarios);
        *contador = 0;
        fclose(file);
        return NULL;
    }

    fclose(file);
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

//mostrar o tarifarios
/*
Tarifarios* tarifariosReader(int *contador)
{
    FILE* reader = fopen(file_tarifarios, "rb");
    if (reader == NULL)
    {
        printf("ERRO A ABRIR FICHEIRO BINARIO!\n");
        *contador = 0;
        return NULL;
    }

    fseek(reader, 0, SEEK_END);
    int reader_size = ftell(reader);
    rewind(reader);

    *contador = reader_size / sizeof(Tarifarios);

    Tarifarios* tarifarios = alocaTarifarios();
    if (tarifarios == NULL)
    {
        fclose(reader);
        *contador = 0;
        return NULL;
    }

    size_t lidos = fread(tarifarios, sizeof(Tarifarios), *contador, reader);
    fclose(reader);

    if (lidos != (size_t)*contador)
    {
        printf("ERRO AO LER TARIFARIOS!\n");
        free(tarifarios);
        *contador = 0;
        return NULL;
    }

    return tarifarios;
}*/
