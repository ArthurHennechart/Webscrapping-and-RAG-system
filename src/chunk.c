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