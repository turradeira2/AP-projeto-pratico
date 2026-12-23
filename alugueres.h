#ifndef ALUGUERES_H_INCLUDED
#define ALUGUERES_H_INCLUDED

void levantamento();
int gerarRecibo(const Aluguer *aluguer, const char tipoBicicleta[], int tipoRecibo);

void regAluguer(void);
void registarDevolucao(void);

#endif // ALUGUERES_H_INCLUDED
