#include "../include/chunk.h"
#include "../include/config.h"
#include "../include/tokenizer.h"
#include <string.h>

int chunkBuildChunks(char tokens[][MAX_WORD_LEN], int tokenCount, int chunkSize, char chunks[][MAX_CHUNK_LEN])
/* Crée une liste de chunks à partir d'une liste de tokens */
{
    int chunkCount = 0;

    if (chunkSize <= 0 || chunkSize > tokenCount)
        return 0;

    for (int i = 0; i <= tokenCount - chunkSize; i++)
    {
        chunks[chunkCount][0] = '\0';

        for (int j = 0; j < chunkSize; j++)
        {
            strcat(chunks[chunkCount], tokens[i + j]);

            if (j < chunkSize - 1)
                strcat(chunks[chunkCount], " ");
        }

        chunkCount++;

        if (chunkCount >= MAX_CHUNKS)
            break;
    }

    return chunkCount;
}

char **chunkBuildChunksDyn(TokenList *tokens, int chunkSize, int *chunkCountOut) 
/* Crée une liste de chunks à partir d'une liste de tokens (de manière dynamique pour résoudre des bugs) */
{
    if (!tokens || chunkSize <= 0) {
        *chunkCountOut = 0;
        return NULL;
    }

    int totalChunks = tokens->count - chunkSize + 1;
    if (totalChunks < 1) totalChunks = 1;

    char **chunks = malloc(sizeof(char*) * totalChunks);
    if (!chunks) {
        *chunkCountOut = 0;
        return NULL;
    }

    for (int i = 0; i < totalChunks; i++) {
        chunks[i] = malloc(MAX_CHUNK_LEN);
        if (!chunks[i]) {
            // nettoyage si erreur malloc
            for (int k = 0; k < i; k++) free(chunks[k]);
            free(chunks);
            *chunkCountOut = 0;
            return NULL;
        }

        chunks[i][0] = '\0';
        for (int j = 0; j < chunkSize && (i + j) < tokens->count; j++) {
            strcat(chunks[i], tokens->words[i + j]);
            if (j != chunkSize - 1 && (i + j + 1) < tokens->count)
                strcat(chunks[i], " ");
        }
    }

    *chunkCountOut = totalChunks;
    return chunks;
}

TokenList *chunkBuildChunksWithOverlap(TokenList *tokens, int chunkSize, int overlap, int *chunkCountOut)
{
    //contrôle des paramètres
    if (!tokens || !chunkCountOut || chunkSize <= 0 || overlap < 0 || overlap >= chunkSize) {
        if (chunkCountOut) *chunkCountOut = 0;
        return NULL;
    }

    // Calculer le nombre de chunks
    // step = nombre de tokens d'avancement entre chaque chunk
    int step = chunkSize - overlap;
    
    if (step <= 0) {
        *chunkCountOut = 0;
        return NULL;
    }

    // Nombre de chunks possibles
    int totalChunks = 0;
    int currentPos = 0;
    
    while (currentPos + chunkSize <= tokens->count) {
        totalChunks++;
        currentPos += step;
    }
    
    // Si on a des tokens restants, on peut créer un dernier chunk
    if (currentPos < tokens->count && totalChunks > 0) {
        totalChunks++;
    }
    
    if (totalChunks == 0) {
        // Pas assez de tokens pour former un chunk
        if (tokens->count > 0) {
            totalChunks = 1; // On crée quand même un chunk avec ce qu'on a
        } else {
            *chunkCountOut = 0;
            return NULL;
        }
    }

    // Allouer le tableau de chunks
    TokenList *chunks = (TokenList *)malloc(sizeof(TokenList) * totalChunks);
    if (!chunks) {
        *chunkCountOut = 0;
        return NULL;
    }

    // Créer les chunks
    int chunkIdx = 0;
    currentPos = 0;

    while (chunkIdx < totalChunks) {
        chunks[chunkIdx].count = 0;
        
        // Remplir le chunk courant
        for (int i = 0; i < chunkSize && (currentPos + i) < tokens->count; i++) {
            strcpy(chunks[chunkIdx].words[chunks[chunkIdx].count], 
                   tokens->words[currentPos + i]);
            chunks[chunkIdx].count++;
        }
        
        chunkIdx++;
        currentPos += step;
        
        // Si on est au dernier chunk potentiel et qu'il reste des tokens
        if (chunkIdx == totalChunks - 1 && currentPos < tokens->count && 
            currentPos + chunkSize > tokens->count) {
            // Le dernier chunk prend tous les tokens restants
            continue;
        }
        
        // Arrêter si on ne peut plus former de chunk complet
        if (currentPos + chunkSize > tokens->count && chunkIdx < totalChunks) {
            break;
        }
    }

    *chunkCountOut = chunkIdx;
    return chunks;
}
