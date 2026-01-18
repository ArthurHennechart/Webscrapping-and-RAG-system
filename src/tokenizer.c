#include "../include/tokenizer.h"
#include <string.h>
#include <ctype.h>


void tokenizerNormalizeText(char *dest, const char *src, size_t sz)
{
    size_t j = 0;

    for (size_t i = 0; i < sz; i++)
    {
        unsigned char c = src[i];

        // remplacer ponctuation par espace
        if (ispunct(c))
        {
            dest[j++] = ' ';
        }
        // convertir en minuscule
        else if (isalpha(c))
        {
            dest[j++] = tolower(c);
        }
        // garder espaces
        else if (isspace(c))
        {
            dest[j++] = ' ';
        }
    }

    dest[j] = '\0';
}


void tokenizerTokenize(char *text, TokenList *tokens)
{
    tokens->count = 0;
    char *ptr = text;

    while (*ptr != '\0' && tokens->count < MAX_TOKENS)
    {
        while (*ptr == ' ')
            ptr++;

        if (*ptr == '\0')
            break;

        size_t len = 0;

        while (*ptr != ' ' && *ptr != '\0')
        {
            if (len < MAX_WORD_LEN - 1)
                tokens->words[tokens->count][len++] = *ptr; 
            ptr++;
        }

        tokens->words[tokens->count][len] = '\0';
        tokens->count++;
    }
}
