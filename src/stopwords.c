#include "../include/stopwords.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

size_t stopwordsLoadStopWords(const char *data, char stopWords[][MAX_WORD_LEN], size_t maxStopWords)
{
    size_t count = 0;
    size_t data_len = strlen(data);

    size_t j = 0;

    size_t i = 0;

    while (i < data_len && count < maxStopWords)
    {
        j = 0;
        while (data[i] != '\n' && data[i] != '\r')
        {
            //putchar(data[i]);
            stopWords[count][j++] = data[i++];
        }
        while (data[i] == '\n' || data[i] == '\r')
            i += 1;

        //printf("elem %lu = %s\n", count, stopWords[count]);
        count++;

        //printf("peut etre c la\n");
        // char *start = stopWords[count];
        // while (*start == ' ') start++;  // on ignore les espaces
        // char *end = start + strlen(start) - 1;
        // while (end > start && *end == ' ') { *end = '\0'; end--; }

        // memmove(stopWords[count], start, strlen(start) + 1);

        // for (int j = 0; stopWords[count][j]; j++)
        //     stopWords[count][j] = tolower(stopWords[count][j]);

        // count++;
    }
    //printf("c la\n");

    return count;
}


bool stopwordsIsStopWord(const char *word,
               char stopWords[][MAX_WORD_LEN],
               size_t stopWordCount)
{
    if (!word)
        return false;

    size_t l = strlen(word);
    for (size_t i = 0; i < stopWordCount; i++)
    {
        if (strncmp(word, stopWords[i], l) == 0)
            return true;
    }
    return false;
}
