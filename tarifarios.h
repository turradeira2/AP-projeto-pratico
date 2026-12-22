#ifndef TARIFARIOS_H_INCLUDED
#define TARIFARIOS_H_INCLUDED

typedef struct
{
    char tipo[20]; // BTT, ESTRADA, ELETRICA, INFANTIL
    float precoHora;
    float precoDia;
}Tarifarios;

void tarifariosInstaller();

#endif // TARIFARIOS_H_INCLUDED
