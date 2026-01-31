#ifndef EMBEDDING_H
#define EMBEDDING_H

#include "config.h"
#include "tokenizer.h"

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

// BoW
int embeddingAddOrGetWordId(Vocabulary *vocab, const char *word);

void embeddingBuildBoW(DocumentBoW *doc, char tokens[][MAX_WORD_LEN], int tokenCount, Vocabulary *vocab);

// TF-IDF
typedef struct {
    char word[MAX_WORD_LEN];
    int docCount;  // nombre de chunks/documents contenant le mot
} TFIDFEntry;

typedef struct {
    TFIDFEntry entries[MAX_VOCAB_SIZE];
    int size;
} TFIDFVocabulary;

typedef struct {
    double values[MAX_VOCAB_SIZE]; // vecteur TF-IDF
    int length;                     // = vocab.size
} ChunkVector;

int embeddingBuildTFIDFVocab(TokenList chunks[], int chunkCount, TFIDFVocabulary *vocab);

void embeddingComputeTF(TokenList *chunk, TFIDFVocabulary *vocab, double tf[]);

void embeddingComputeIDF(TokenList chunks[], int chunkCount, TFIDFVocabulary *vocab, double idf[]);

void embeddingBuildChunkVector(TokenList *chunk, TFIDFVocabulary *vocab, double idf[], ChunkVector *vec);

// Exploitation des vecteurs

double embeddingCosineSimilarity(ChunkVector *vec1, ChunkVector *vec2);

int embeddingFindMostSimilarChunk(ChunkVector *target, ChunkVector chunkVectors[], int chunkCount, double *similarity);

typedef struct {
    int chunkIndex;      // Indice du chunk dans le tableau original
    double similarity;   // Score de similarité (cosinus)
} SimilarityResult;


int embeddingFindTopKSimilarChunks(ChunkVector *target, ChunkVector chunkVectors[], int chunkCount, int k, SimilarityResult *results);

int embeddingFindTopKSimilarChunksExcludeSelf(ChunkVector *target, ChunkVector chunkVectors[], int chunkCount, int k, SimilarityResult *results);

#endif
