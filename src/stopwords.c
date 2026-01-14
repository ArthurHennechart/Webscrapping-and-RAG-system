#include "../include/stopwords.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

size_t loadStopWords(const char *filename, char stopWords[][MAX_WORD_LEN], size_t maxStopWords)
{
    FILE *file = fopen(filename, "r");
    size_t count = 0;

    if (!file)
        return 0;

    while (fgets(stopWords[count], MAX_WORD_LEN, file) && count < maxStopWords)
    {
        stopWords[count][strcspn(stopWords[count], "\r\n")] = '\0';

        char *start = stopWords[count];
        while (*start == ' ') start++;
        char *end = start + strlen(start) - 1;
        while (end > start && *end == ' ') { *end = '\0'; end--; }

        memmove(stopWords[count], start, strlen(start) + 1);

        for (int j = 0; stopWords[count][j]; j++)
            stopWords[count][j] = tolower(stopWords[count][j]);

        count++;
    }

    fclose(file);
    return count;
}


int isStopWord(const char *word,
               char stopWords[][MAX_WORD_LEN],
               size_t stopWordCount)
{
    for (size_t i = 0; i < stopWordCount; i++)
    {
        if (strcmp(word, stopWords[i]) == 0)
            return 1;
    }
    return 0;
}
