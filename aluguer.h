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
void registarDevolucao(void);
int gerarRecibo(const Aluguer *aluguer, const char tipoBicicleta[], int tipoRecibo);
void regAluguer(void);
int calcularHoras(Datahora inicio, Datahora fim);
float calcularValor(int H, Tarifarios tarifa);

#endif // ALUGUER_H_INCLUDED
