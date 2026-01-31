#ifndef PIPELINE_H
#define PIPELINE_H

#include "config.h"
#include "parser.h"
#include "tokenizer.h"
#include "stopwords.h"
#include "chunk.h"
#include "embedding.h"
#include "query.h"

typedef struct {
    // Données brutes
    char *htmlContent;
    char *textContent;
    
    // Stopwords
    char stopWords[MAX_STOPWORDS][MAX_WORD_LEN];
    size_t stopWordCount;
    
    // Tokens et chunks
    TokenList filteredTokens;
    TokenList *chunks;
    int chunkCount;
    
    // TF-IDF
    TFIDFVocabulary vocab;
    double idf[MAX_VOCAB_SIZE];
    ChunkVector *chunkVectors;
    
    // Configuration
    int chunkSize;
    int chunkOverlap;
    
    // État
    int initialized;
} RAGPipeline;

void pipelineInit(RAGPipeline *pipeline);

int pipelineLoadHTML(RAGPipeline *pipeline, const char *htmlFilePath);

int pipelineLoadStopwords(RAGPipeline *pipeline, const char *stopwordsFilePath);

void pipelineConfigureChunking(RAGPipeline *pipeline, int chunkSize, int overlap);

int pipelineBuildChunks(RAGPipeline *pipeline);

int pipelineBuildVectors(RAGPipeline *pipeline);

QueryResults pipelineQuery(RAGPipeline *pipeline, const char *queryText, int k);

void pipelineDisplayStats(RAGPipeline *pipeline);

void pipelineFree(RAGPipeline *pipeline);

int pipelineSetup(RAGPipeline *pipeline, const char *htmlFilePath, const char *stopwordsFilePath,int chunkSize,int overlap);

#endif