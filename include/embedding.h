#ifndef EMBEDDING_H
#define EMBEDDING_H

#include "config.h"

typedef struct {
    char word[MAX_WORD_LEN];
    int id;
    int frequency;
} VocabularyEntry;

typedef struct {
    VocabularyEntry entries[MAX_VOCAB_SIZE];
    int size;
} Vocabulary;

typedef struct {
    int wordCounts[MAX_VOCAB_SIZE];
    int docId;
} DocumentBoW;

int addOrGetWordId(Vocabulary *vocab, const char *word);

void buildBoW(DocumentBoW *doc, char tokens[][MAX_WORD_LEN],
              int tokenCount, Vocabulary *vocab);

#endif
