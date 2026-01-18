#include "../include/stopwords.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>


size_t stopwordsLoadStopWords(const char *data, char stopWords[][MAX_WORD_LEN], size_t maxStopWords)
{
    size_t count = 0;
    size_t data_len = strlen(data);

    size_t i = 0;

    while (i < data_len && count < maxStopWords)
    {
        size_t j = 0;

        while (i < data_len && data[i] != '\n' && data[i] != '\r' && j < MAX_WORD_LEN - 1)
        {
            stopWords[count][j++] = (char)tolower((unsigned char)data[i++]);
        }

        stopWords[count][j] = '\0'; // terminer la chaîne

        // ignorer les retours de ligne multiples
        while (i < data_len && (data[i] == '\n' || data[i] == '\r'))
            i++;

        // ne compter que si le mot n'est pas vide
        if (j > 0)
            count++;
    }

    return count;
}



bool stopwordsIsStopWord(const char *word,
                         char stopWords[][MAX_WORD_LEN],
                         size_t stopWordCount)
{
    if (!word)
        return false;

    for (size_t i = 0; i < stopWordCount; i++)
    {
        if (strcmp(word, stopWords[i]) == 0)
            return true;
    }
    return false;
}
