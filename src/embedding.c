#include "../include/embedding.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>

// BoW
int embeddingAddOrGetWordId(Vocabulary *vocab, const char *word)
{
    for (int i = 0; i < vocab->size; i++) {
        if (strcmp(vocab->entries[i].word, word) == 0) {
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

void embeddingBuildBoW(DocumentBoW *doc, char tokens[][MAX_WORD_LEN], int tokenCount, Vocabulary *vocab)
{
    for (int i = 0; i < MAX_VOCAB_SIZE; i++)
        doc->wordCounts[i] = 0;

    for (int i = 0; i < tokenCount; i++) {
        int id = embeddingAddOrGetWordId(vocab, tokens[i]);
        if (id != -1)
            doc->wordCounts[id]++;
    }
}

// TF-IDF
int embeddingBuildTFIDFVocab(TokenList chunks[], int chunkCount, TFIDFVocabulary *vocab)
{
    vocab->size = 0;

    for (int i = 0; i < chunkCount; i++) {
        TokenList *tokens = &chunks[i];
        for (int j = 0; j < tokens->count; j++) {
            char *word = tokens->words[j];
            int found = -1;
            for (int k = 0; k < vocab->size; k++) {
                if (strcmp(vocab->entries[k].word, word) == 0) {
                    found = k;
                    break;
                }
            }

            if (found == -1 && vocab->size < MAX_VOCAB_SIZE) {
                strcpy(vocab->entries[vocab->size].word, word);
                vocab->entries[vocab->size].docCount = 1;
                vocab->size++;
            } else if (found != -1) {
                int alreadyCounted = 0;
                for (int k2 = 0; k2 < i; k2++) {
                    TokenList *prev = &chunks[k2];
                    for (int w = 0; w < prev->count; w++) {
                        if (strcmp(prev->words[w], word) == 0) {
                            alreadyCounted = 1;
                            break;
                        }
                    }
                    if (alreadyCounted) break;
                }
                if (!alreadyCounted)
                    vocab->entries[found].docCount++;
            }
        }
    }
    return vocab->size;
}

void embeddingComputeTF(TokenList *chunk, TFIDFVocabulary *vocab, double tf[])
{
    for (int i = 0; i < vocab->size; i++)
        tf[i] = 0.0;

    for (int i = 0; i < chunk->count; i++) {
        for (int j = 0; j < vocab->size; j++) {
            if (strcmp(chunk->words[i], vocab->entries[j].word) == 0)
                tf[j] += 1.0;
        }
    }

    if (chunk->count > 0) {
        for (int i = 0; i < vocab->size; i++)
            tf[i] /= chunk->count;
    }
}

void embeddingComputeIDF(TokenList chunks[], int chunkCount, TFIDFVocabulary *vocab, double idf[])
{
    for (int i = 0; i < vocab->size; i++)
    {
        int df = 0;

        for (int j = 0; j < chunkCount; j++)
        {
            TokenList *chunk = &chunks[j];

            for (int k = 0; k < chunk->count; k++)
            {
                if (strcmp(chunk->words[k], vocab->entries[i].word) == 0)
                {
                    df++;
                    break; // un mot compté une fois par chunk
                }
            }
        }

        // IDF toujours positif
        idf[i] = log(1.0 + (double)chunkCount / (double)df);
    }
}


void embeddingBuildChunkVector(TokenList *chunk, TFIDFVocabulary *vocab, double idf[], ChunkVector *vec)
{
    vec->length = vocab->size;
    double tf[MAX_VOCAB_SIZE];
    embeddingComputeTF(chunk, vocab, tf);
    for (int i = 0; i < vocab->size; i++)
        vec->values[i] = tf[i] * idf[i];
}

// Exploitation des vecteurs

double embeddingCosineSimilarity(ChunkVector *vec1, ChunkVector *vec2)
{
    double dot = 0.0;
    double norm1 = 0.0;
    double norm2 = 0.0;

    for (int i = 0; i < vec1->length; i++)
    {
        dot += vec1->values[i] * vec2->values[i];
        norm1 += vec1->values[i] * vec1->values[i];
        norm2 += vec2->values[i] * vec2->values[i];
    }

    if (norm1 == 0.0 || norm2 == 0.0)
        return 0.0;

    return  dot / (sqrt(norm1) * sqrt(norm2));
}

int embeddingFindMostSimilarChunk(ChunkVector *target, ChunkVector chunkVectors[], int chunkCount, double *similarity)
{
    int bestIndex = -1;
    double bestSim = -1.0;

    for (int i = 0; i < chunkCount; i++)
    {
        // ne pas comparer avec lui-même
        if (&chunkVectors[i] == target) continue;

        double sim = embeddingCosineSimilarity(target, &chunkVectors[i]);
        if (sim > bestSim)
        {
            bestSim = sim;
            bestIndex = i;
        }
    }

    if (similarity) *similarity = bestSim;
    return bestIndex;
}


// Fonction utilitaire pour comparer deux SimilarityResult (pour qsort)
static int embeddingCompareResults(const void *a, const void *b)
{
    SimilarityResult *resA = (SimilarityResult *)a;
    SimilarityResult *resB = (SimilarityResult *)b;
    
    // Tri décroissant par similarité
    if (resB->similarity > resA->similarity) return 1;
    if (resB->similarity < resA->similarity) return -1;
    return 0;
}

int embeddingFindTopKSimilarChunks(ChunkVector *target, ChunkVector chunkVectors[], int chunkCount, int k, SimilarityResult *results)
{
    if (!target || !chunkVectors || !results || k <= 0 || chunkCount <= 0) {
        return 0;
    }

    // Allouer un tableau temporaire pour stocker toutes les similarités
    SimilarityResult *allResults = (SimilarityResult *)malloc(sizeof(SimilarityResult) * chunkCount);
    if (!allResults) {
        return 0;
    }

    // Calculer la similarité avec tous les chunks
    for (int i = 0; i < chunkCount; i++) {
        allResults[i].chunkIndex = i;
        allResults[i].similarity = embeddingCosineSimilarity(target, &chunkVectors[i]);
    }

    // Trier par similarité décroissante
    qsort(allResults, chunkCount, sizeof(SimilarityResult), embeddingCompareResults);

    // Copier les K meilleurs résultats
    int resultCount = (k < chunkCount) ? k : chunkCount;
    for (int i = 0; i < resultCount; i++) {
        results[i] = allResults[i];
    }

    free(allResults);
    return resultCount;
}

int embeddingFindTopKSimilarChunksExcludeSelf(ChunkVector *target, ChunkVector chunkVectors[], int chunkCount, int k, SimilarityResult *results)
{
    if (!target || !chunkVectors || !results || k <= 0 || chunkCount <= 0) {
        return 0;
    }

    // Allouer un tableau temporaire pour stocker toutes les similarités
    SimilarityResult *allResults = (SimilarityResult *)malloc(sizeof(SimilarityResult) * chunkCount);
    if (!allResults) {
        return 0;
    }

    int validCount = 0;

    // Calculer la similarité avec tous les chunks sauf lui-même
    for (int i = 0; i < chunkCount; i++) {
        // Exclure si c'est le même chunk (même adresse mémoire)
        if (&chunkVectors[i] == target) {
            continue;
        }

        allResults[validCount].chunkIndex = i;
        allResults[validCount].similarity = embeddingCosineSimilarity(target, &chunkVectors[i]);
        validCount++;
    }

    // Trier par similarité décroissante
    qsort(allResults, validCount, sizeof(SimilarityResult), embeddingCompareResults);

    // Copier les K meilleurs résultats
    int resultCount = (k < validCount) ? k : validCount;
    for (int i = 0; i < resultCount; i++) {
        results[i] = allResults[i];
    }

    free(allResults);
    return resultCount;
}