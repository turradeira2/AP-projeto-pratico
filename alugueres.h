#ifndef ALUGUERES_H_INCLUDED
#define ALUGUERES_H_INCLUDED

void regAluguer(void);
void levantamento(void);
int gerarIdAluguer(void);
void gerarRecibo(const Aluguer *aluguer, const char tipoBicicleta[], int tipoRecibo);

#endif // ALUGUERES_H_INCLUDED
