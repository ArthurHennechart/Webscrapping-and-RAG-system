#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "config.h"
#include <stdlib.h>

typedef struct {
    char words[MAX_TOKENS][MAX_WORD_LEN];
    int count;
} TokenList;

void normalizeText(char *dest, const char *src, size_t sz);

void tokenize(char *text, TokenList *tokens);

#endif

