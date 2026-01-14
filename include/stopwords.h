#ifndef STOPWORDS_H
#define STOPWORDS_H

#include "config.h"
#include <stddef.h>

size_t loadStopWords(const char *filename,
                     char stopWords[][MAX_WORD_LEN],
                     size_t maxStopWords);

int isStopWord(const char *word,
               char stopWords[][MAX_WORD_LEN],
               size_t stopWordCount);

#endif
