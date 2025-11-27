#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>

#include "io.h"

typedef struct parserText
{
    char* contenu;
    unsigned int len;
} parserText;

typedef struct parserBalise
{
    char* nom
    parserText contenu;
} parserBalise;

typedef struct Parser
{
    parserBalise* balises;
    unsigned int balises_count;

    parserText* texts;
    unsigned int textcount;

} Parser;

Parser parserCreate(const char* path);

#endif
