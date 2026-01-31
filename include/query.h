#ifndef QUERY_H
#define QUERY_H

#include "config.h"
#include "tokenizer.h"
#include "embedding.h"
#include "stopwords.h"

typedef struct {
    SimilarityResult *results;  // Tableau des résultats triés par pertinence
    int count;                   // Nombre de résultats
    TokenList *chunks;          // Référence vers les chunks originaux
    int totalChunks;            // Nombre total de chunks disponibles
} QueryResults;

TokenList queryProcessQuery(const char *queryText, char stopWords[][MAX_WORD_LEN], size_t stopWordCount);

void queryBuildQueryVector(TokenList *queryTokens, TFIDFVocabulary *vocab, double idf[], ChunkVector *queryVector);

QueryResults querySearch(const char *queryText, TokenList *chunks, int chunkCount, ChunkVector *chunkVectors, TFIDFVocabulary *vocab, double idf[], char stopWords[][MAX_WORD_LEN], size_t stopWordCount, int k);

void queryDisplayResults(QueryResults *results);

void queryFreeResults(QueryResults *results);

void queryDisplayChunk(TokenList *chunk, int chunkIndex);

#endif