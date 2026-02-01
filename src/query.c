#include "query.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

TokenList queryProcessQuery(const char *queryText, char stopWords[][MAX_WORD_LEN], size_t stopWordCount)
{
    TokenList result;
    result.count = 0;

    if (!queryText || strlen(queryText) == 0) {
        return result;
    }

    // Normaliser le texte de la requête
    char normalized[1024];
    tokenizerNormalizeText(normalized, queryText, strlen(queryText));

    // Tokenizer
    TokenList tokens;
    tokenizerTokenize(normalized, &tokens);

    // Filtrer les stopwords
    for (int i = 0; i < tokens.count; i++) {
        if (!stopwordsIsStopWord(tokens.words[i], stopWords, stopWordCount)) {
            strcpy(result.words[result.count], tokens.words[i]);
            result.count++;
            
            if (result.count >= MAX_TOKENS) {
                break;
            }
        }
    }

    return result;
}

void queryBuildQueryVector(TokenList *queryTokens, TFIDFVocabulary *vocab, double idf[], ChunkVector *queryVector)
{
    if (!queryTokens || !vocab || !idf || !queryVector) {
        return;
    }

    embeddingBuildChunkVector(queryTokens, vocab, idf, queryVector);
}

QueryResults querySearch(const char *queryText, TokenList *chunks, int chunkCount, ChunkVector *chunkVectors, TFIDFVocabulary *vocab, double idf[], char stopWords[][MAX_WORD_LEN], size_t stopWordCount, int k)
{
    QueryResults results;
    results.results = NULL;
    results.count = 0;
    results.chunks = chunks;
    results.totalChunks = chunkCount;

    // Traiter la requête
    TokenList queryTokens = queryProcessQuery(queryText, stopWords, stopWordCount);

    if (queryTokens.count == 0) {
        printf(" Attention: la requête ne contient aucun mot valide après filtrage.\n");
        return results;
    }

    // Créer le vecteur TF-IDF de la requête
    ChunkVector queryVector;
    queryBuildQueryVector(&queryTokens, vocab, idf, &queryVector);

    // Allouer de la mémoire pour les résultats
    results.results = (SimilarityResult *)malloc(sizeof(SimilarityResult) * k);
    if (!results.results) {
        return results;
    }

    // Trouver les K chunks les plus similaires
    results.count = embeddingFindTopKSimilarChunks(&queryVector, chunkVectors, chunkCount, k, results.results);

    return results;
}

void queryDisplayChunk(TokenList *chunk, int chunkIndex)
{
    if (!chunk) {
        return;
    }

    printf("  [Chunk %d] ", chunkIndex);
    
    // Afficher les premiers mots du chunk
    int maxDisplay = 20; // Limiter l'affichage à 20 mots
    for (int i = 0; i < chunk->count && i < maxDisplay; i++) {
        printf("%s ", chunk->words[i]);
    }
    
    if (chunk->count > maxDisplay) {
        printf("... (%d mots au total)", chunk->count);
    }
    
    printf("\n");
}

void queryDisplayResults(QueryResults *results)
{
    if (!results || !results->results || results->count == 0) {
        printf("\n Aucun résultat trouvé.\n");
        return;
    }

    printf("\n Résultats de la recherche (%d résultat(s)) :\n", results->count);

    for (int i = 0; i < results->count; i++) {
        int chunkIdx = results->results[i].chunkIndex;
        double similarity = 2.3*results->results[i].similarity;

        printf("\n%d. Score de pertinence: %.4f ", i + 1, similarity);

        queryDisplayChunk(&results->chunks[chunkIdx], chunkIdx);
    }

}

void queryFreeResults(QueryResults *results)
{
    if (results && results->results) {
        free(results->results);
        results->results = NULL;
        results->count = 0;
    }
}