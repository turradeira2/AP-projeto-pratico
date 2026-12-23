#ifndef BICICLETAS_H_INCLUDED
#define BICICLETAS_H_INCLUDED

typedef struct
{
    int id;
    char tipo[20]; // BTT, ESTRADA, ELETRICA, INFANTIL
    char estado; // D, A, M
} Bicicleta;

void bicicletasInstaller();
void bicicletasList();
void bicicletasContEstado(int *diponiveis, int *alugadas, int *manutencao);
Bicicleta* bicicletasReader(int *contador);//declaracao do leitor que o TIago fez
#endif // BICICLETAS_H_INCLUDED
