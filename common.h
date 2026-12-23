#pragma once

#ifndef COMMON_H_INCLUDED
#define COMMON_H_INCLUDED


#define CAPACIDADE_MAX 60
#define LIMIAR_DIARIO 7 //HORAS
#define DESCONTO_LONGA_DURACAO 15 //%

//para o regitro de tempo
typedef struct{
    int dia;
    int mes;
    int ano;
    int hora;
    int minuto;
} Datahora;

Datahora lerDatahora();

#endif // COMMON_H_INCLUDED
