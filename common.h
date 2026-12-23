#pragma once

#ifndef COMMON_H_INCLUDED
#define COMMON_H_INCLUDED


#define CAPACIDADE_MAX 60


//para o regitro de tempo
typedef struct
{
    int dia;
    int mes;
    int ano;
    int hora;
    int minuto;
} Datahora;

Datahora lerDatahora();

#endif // COMMON_H_INCLUDED
