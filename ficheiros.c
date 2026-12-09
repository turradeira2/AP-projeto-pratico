#include "ficheiros.h"

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#include "common.h"

int criarFicheiro(char *filename)
{
    FILE *file = fopen(filename,"wb");
    if (file == NULL)
    {
        return 1;
    }

    fclose(file);
    return 0;
}

/*
void lerFicheiro(int bin, char *filename)
{
    if(bin == 0)
    {
        FILE *file = fopen(filename,"r");

    }

}
*/
