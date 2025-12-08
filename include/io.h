#ifndef IO_H
#define IO_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "types.h"

typedef enum ioModeFichier
{   
    ioModeWrite,
    ioModeRead,
    ioModeReadWrite,
    ioModeAppend
} ioModeFichier;

char* ioOuvrirFicher(const char *src, ioModeFichier mode);

int ioEcrireFicher(const char *src, const char* contenu);

int ioEcrireParser(const char *src, Parser p);

int ioEcrireCSV(const char *src, Parser p);


#endif