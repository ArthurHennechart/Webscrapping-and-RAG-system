#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>

#include "types.h"

struct ParserText
{
    char* contenu;
    size_t size;
};

struct ParserBalise
{
    char* nom;
    ParserText contenu;
    ParserBaliseList* sousBalises;
};

//struct ParserTextList
//{
//    ParserText* texts;
//    size_t capacity;
//    size_t size;
//    size_t totalTextSize;
//};

//struct ParserBaliseList
//{
//    ParserBalise* balises;
//    size_t capacity;
//    size_t size;
//};

LIST(ParserTextList, ParserText, size_t totalTextLen);
LIST(ParserBaliseList, ParserBalise, );

typedef struct ParserData
{
    char* data;
    size_t len;
    size_t i;
} ParserData;

struct Parser
{
    ParserBaliseList baliseList;
    ParserTextList textList;
    size_t totalTextSize;

    ParserData data;
};

int parserCreate(Parser* p, const char* data);
int parserFree(Parser* p);


#endif
