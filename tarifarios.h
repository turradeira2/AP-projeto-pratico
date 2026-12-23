#ifndef TARIFARIOS_H_INCLUDED
#define TARIFARIOS_H_INCLUDED

#define LIMIAR_DIARIO 7 //HORAS
#define DESCONTO_LONGA_DURACAO 15 //%

typedef struct
{
    char tipo[20]; // BTT, ESTRADA, ELETRICA, INFANTIL
    float precoHora;
    float precoDia;
} Tarifarios;

Tarifarios* tarifariosReader(int *contador);
void tarifariosInstaller();
Tarifarios* tarifariosReader(int *contador);

#endif // TARIFARIOS_H_INCLUDED
