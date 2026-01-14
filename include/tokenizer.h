#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "types.h"
#include "config.h"
#include <stdlib.h>



struct TokenList{
    char words[MAX_TOKENS][MAX_WORD_LEN];
    int count;
} ;

void tokenizerNormalizeText(char *dest, const char *src, size_t sz);

void tokenizerTokenize(char *text, TokenList *tokens);

#endif

