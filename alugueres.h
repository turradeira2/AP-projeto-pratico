#ifndef ALUGUERES_H_INCLUDED
#define ALUGUERES_H_INCLUDED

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

void regAluguer(void);
void levantamento(void);
int gerarIdAluguer(void);
void gerarRecibo(const Aluguer *aluguer, const char tipoBicicleta[], int tipoRecibo);

#endif // ALUGUERES_H_INCLUDED
