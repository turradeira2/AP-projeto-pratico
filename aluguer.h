#ifndef ALUGUER_H_INCLUDED
#define ALUGUER_H_INCLUDED

#include "common.h"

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

int gerarIdAluguer();
int gerarRecibo(const Aluguer *aluguer, int tipo);
void regAluguer();

#endif // ALUGUER_H_INCLUDED
