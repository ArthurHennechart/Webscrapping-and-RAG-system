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

char* ioOuvrirFichier(const char *src, ioModeFichier mode);

int ioEcrireFichier(const char *src, const char* contenu);

int ioEcrireParser(const char *src, Parser p);

int ioEcrireCSV(const char *src, Parser p);

int ioEcrirePageSimplifiee(const char* src, Parser p);

#endif
