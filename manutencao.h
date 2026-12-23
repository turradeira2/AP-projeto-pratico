#ifndef MANUTENCAO_H_INCLUDED
#define MANUTENCAO_H_INCLUDED

#include "common.h"

typedef struct
{
    int id_bicicleta;
    char motivo[256];
    Datahora entrada;
    Datahora saida;
} Manutencao;

void regManutencao();

#endif // MANUTENCAO_H_INCLUDED
