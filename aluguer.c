#include "aluguer.h"

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

#include "common.h"
#include "bicicletas.h"
#include "manutencao.h"
#include "tarifarios.h"

const char file_aluguer[] = "aluguer.bin";
const char file_recibo[] = "recibo.txt";

Aluguer* alocaAluguer()
{
    Aluguer* aluguer = (Aluguer)malloc(sizeof(Aluguer));

    if(aluguer == NULL)
    {
        printf("MEMORIA INSUFICIENTE!\n");
        return NULL;
    }

    return aluguer;
}

void regAluguer()
{

}
