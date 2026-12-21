#ifndef TIPOS_H_INCLUDED
#define TIPOS_H_INCLUDED
typedef enum {
BTT,
ESTRADA,
ELETRICA,
INFANTIL,
}tipoBclt;

typedef enum{
DISPONIVEL= 'D',
ALUGADA='A',
MANUTENCAO='M'
} EstadoBclt;

typedef enum{
NENHUM,
AVARIA,
REVISAO,
OUTRO
}MotivoManu;

typedef enum{
EM_CURSO,
CONCLUIDO,
CANCELADO
}EstadoAlu;



#endif // TIPOS_H_INCLUDED
