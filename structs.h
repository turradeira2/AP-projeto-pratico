#include "tipos.h"
#ifndef STRUCTS_H_INCLUDED
#define STRUCTS_H_INCLUDED

//para o registro de bicicletas
typedef struct {
    int id;
    tipoBclt tipo;
    EstadoBclt estado;
}Bicicleta;

//para o regitro de tempo
typedef struct{
    int dia;
    int mes;
    int ano;
    int hora;
    int minuto;
} Datahora;


//para o regitro dos alugeres
typedef struct{
int id;
int idBicicleta;
Datahora inicio;
Datahora fim;
float valorPago;
EstadoAlu esdado;
}Aluguer;

/*isto é para ser calculado e dps definido como constante (common.h) */
//parametros do grupo
typedef struct {
    int NN;
    int capamax;//capcidademax
    int limDi;//limiar diario
    int descontLD;//desconto de longa
}paramtrs_grup;

//struct de tarifarios
typedef struct{
tipoBclt tipo;
float precoHora;
float precoDia;
}Tarifario;

//structcentral do programa;
typedef struct{
    Bicicleta *bicicltas;//Aponta para o conjunto de bicicletas
    int totalBicicletas;//Quantidade de bicicletas existentes
    int capacidadeFrota;//Espaço reservado para bicicletas

    Aluguer *alugeres;//Aponta para o conjunto de alugueres
    int totalAlugeres;//Quantidade de alugueres registados
    int capacidadeAlugeres;//Espaço reservado para alugueres

    Tarifario tarifarios[4];	//Guarda os quatro tarifários
    int totlTarifarios;//	Quantidade de tarifários carregados
}DadosApp;
#endif
