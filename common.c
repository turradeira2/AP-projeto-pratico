#include "common.h"

#include <stdio.h>

Datahora lerDatahora()
{
    Datahora data;

    printf("Dia: ");
    scanf("%d", &data.dia);

    printf("Mes: ");
    scanf("%d", &data.mes);

    printf("Ano: ");
    scanf("%d", &data.ano);

    printf("Hora: ");
    scanf("%d", &data.hora);

    printf("Minuto: ");
    scanf("%d", &data.minuto);

    return data;
}
