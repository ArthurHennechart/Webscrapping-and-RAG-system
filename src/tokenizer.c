#include "../include/tokenizer.h"
#include <string.h>
#include <ctype.h>

void tokenizerNormalizeText(char *dest, const char *src, size_t len)
{
    int di = 0;

    for (size_t i = 0; i < len; i++)
    {
        unsigned char c = src[i];

        if (c >= 'A' && c <= 'Z')
        {
            dest[di++] = c + 32;
        }
        else if ((c >= 'a' && c <= 'z') || c == ' ')
        {
            dest[di++] = c;
        }
        // gestion des accents majuscules
        else if ((unsigned char)src[i] == 0xC3)
        {
            unsigned char next = src[i + 1];

            // À Á Â Ä → à á â ä
            if (next >= 0x80 && next <= 0x9E)
            {
                dest[di++] = src[i];
                dest[di++] = next + 0x20;
                i++;
            }
            // gestion des accents minuscules
            else if (next >= 0xA0 && next <= 0xBF)
            {
                dest[di++] = src[i];
                dest[di++] = next;
                i++;
            }
        }
        // gestion de la ponctuation
        else
        {
            dest[di++] = ' ';
        }
    }

    dest[di] = '\0';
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
