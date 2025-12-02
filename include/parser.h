#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>

#include "types.h"

struct parserText
{
    char* contenu;
    size_t size;
};

struct parserBalise
{
    char* nom;
    parserText contenu;
};

struct parserTextList
{
    parserText* texts;
    size_t capacity;
    size_t size;
    size_t totalTextSize;
};

struct parserBaliseList
{
    parserBalise* balises;
    size_t capacity;
    size_t size;
};

struct Parser
{
    parserBaliseList baliseList;
    parserTextList textList;
};

int parserCreate(Parser* p, const char* data);

int parserFree(Parser* p);


#endif
