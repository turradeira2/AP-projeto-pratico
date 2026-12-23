#ifndef BICICLETAS_H_INCLUDED
#define BICICLETAS_H_INCLUDED

typedef struct
{
    int id;
    char tipo[20]; // BTT, ESTRADA, ELETRICA, INFANTIL
    char estado; // D, A, M
} Bicicleta;

void bicicletasInstaller();
Bicicleta* bicicletasReader(int *contador);
void bicicletasList();
void bicicletasContEstado(int *diponiveis, int *alugadas, int *manutencao);

void bicicletasEdit(int id, char n_est);

#endif // BICICLETAS_H_INCLUDED
