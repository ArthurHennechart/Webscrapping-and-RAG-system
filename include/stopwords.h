#ifndef STOPWORDS_H
#define STOPWORDS_H

#include <stddef.h>
#include <stdbool.h>
#include "config.h"


size_t stopwordsLoadStopWords(const char *filename,
                     char stopWords[][MAX_WORD_LEN],
                     size_t maxStopWords);

bool stopwordsIsStopWord(const char *word,
               char stopWords[][MAX_WORD_LEN],
               size_t stopWordCount);

#endif
