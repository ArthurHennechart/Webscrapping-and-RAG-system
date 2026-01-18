#ifndef CHUNKER_H
#define CHUNKER_H


#include "config.h"
#include "tokenizer.h"


int chunkBuildChunks(char tokens[][MAX_WORD_LEN], int tokenCount, int chunkSize, char chunks[][MAX_CHUNK_LEN]);

char **chunkBuildChunksDyn(TokenList *tokens, int chunkSize, int *chunkCountOut);

#endif
