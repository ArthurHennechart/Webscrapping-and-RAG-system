#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>

#include "types.h"

#define PARSER_END_REACHED 2
#define PARSER_END_NOT_REACHED 3

#define PARSER_ERROR_INVALID_POINTER -1
#define PARSER_ERROR_INVALID_ARGUMENT -2

#define PARSER_ERROR_INVALID_FORMAT -3

#define PARSER_SUCCESS 1
#define PARSER_CONTINUE 0
#define PARSER_FUNCTION_SUCCESS 0

typedef struct ParserBalisePile ParserBalisePile;

struct ParserText
{
    char* contenu;
    size_t size;
};

struct ParserBaliseInfo
{ 
    ParserBaliseCloseType closeType;
    ParserBaliseInlineType inlineType;
};

struct ParserBalise
{
    char* nom;
   
    bool isVoid;
    bool isInline;

    ParserText contenu;
    ParserBaliseList* sousBalises;
};

LIST(ParserTextList, ParserText, size_t totalTextLen);
LIST(ParserBaliseList, ParserBalise, );
LIST(ParserBalisePile, ParserBalise, );

typedef struct ParserData
{
    const char* contenu;
    size_t len;
    size_t i;

    ParserBalisePile balisePile;
    
    ParserBalise currentBalise;
    bool balise_void;
    bool dans_script;

    bool contenu_lu;

    char textbuf[3000];
    size_t textbuf_idx;

    char balisebuf[3000];
    size_t balisebuf_idx;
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
