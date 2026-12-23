#ifndef ALUGUER_H_INCLUDED
#define ALUGUER_H_INCLUDED

#include common

//para o regitro dos alugeres
typedef struct
{
    int id;
    int idBicicleta;
    Datahora inicio;
    Datahora fim;
    float valorPago;
    char estado; // A=ativo, C=concluido, X=cancelado
}Aluguer;

#endif // ALUGUER_H_INCLUDED
