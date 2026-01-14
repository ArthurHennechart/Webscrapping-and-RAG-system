#include "../include/embedding.h"
#include <string.h>

int addOrGetWordId(Vocabulary *vocab, const char *word)
{
    for (int i = 0; i < vocab->size; i++)
    {
        if (strcmp(vocab->entries[i].word, word) == 0)
        {
            vocab->entries[i].frequency++;
            return vocab->entries[i].id;
        }
    }

    if (vocab->size >= MAX_VOCAB_SIZE)
        return -1;

    int id = vocab->size;
    strcpy(vocab->entries[vocab->size].word, word);
    vocab->entries[vocab->size].id = id;
    vocab->entries[vocab->size].frequency = 1;
    vocab->size++;

    return id;
}

void buildBoW(DocumentBoW *doc, char tokens[][MAX_WORD_LEN],
              int tokenCount, Vocabulary *vocab)
{
    for (int i = 0; i < MAX_VOCAB_SIZE; i++)
        doc->wordCounts[i] = 0;

    for (int i = 0; i < tokenCount; i++)
    {
        int id = addOrGetWordId(vocab, tokens[i]);
        if (id != -1)
            doc->wordCounts[id]++;
    }
}
