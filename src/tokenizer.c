#include "../include/tokenizer.h"
#include <string.h>
#include <ctype.h>

void tokenizerNormalizeText(char *dest, const char *src, size_t sz)
{
    for (size_t i = 0; i < sz && src[i] != '\0'; i++)
    {
        char c = src[i];

        if (c == ';' || c == '\n' || c == ',' || c == '.' || c == '!' || c == '?' || c == ':' || c == '"' || c == '\'' || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}' || c == '-' || c == '_')
            dest[i] = ' ';
        else
            dest[i] = tolower((unsigned char)c);
    }
    dest[sz] = '\0';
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

        char *start = ptr;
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
