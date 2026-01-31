#include "pipeline.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void pipelineInit(RAGPipeline *pipeline)
{
    if (!pipeline) return;
    
    memset(pipeline, 0, sizeof(RAGPipeline));
    pipeline->chunkSize = 100;
    pipeline->chunkOverlap = 20;
    pipeline->initialized = 0;
}

int pipelineLoadHTML(RAGPipeline *pipeline, const char *htmlFilePath)
{
    if (!pipeline || !htmlFilePath) {
        printf(" Erreur: paramètres invalides\n");
        return 0;
    }

    printf(" Chargement du fichier HTML: %s\n", htmlFilePath);
    
    // Charger le fichier HTML
    pipeline->htmlContent = ioOuvrirFichier(htmlFilePath, ioModeRead);
    if (!pipeline->htmlContent) {
        printf(" Erreur: impossible de lire le fichier HTML\n");
        printf(" Vérifiez le chemin et les permissions.\n");
        printf(" Chemin fourni: %s\n", htmlFilePath);
        printf(" Assurez-vous que le fichier existe et est accessible.\n");
        return 0;
    }

    printf(" Fichier chargé (%zu caractères)\n", strlen(pipeline->htmlContent));

    // Parser le HTML
    printf(" Parsing du HTML...\n");
    Parser parser;
    if (parserCreate(&parser, pipeline->htmlContent) != PARSER_SUCCESS) {
        printf(" Erreur lors du parsing HTML\n");
        free(pipeline->htmlContent);
        pipeline->htmlContent = NULL;
        return 0;
    }

    // Extraire le texte
    printf(" Extraction du texte...\n");
    
    // Calculer la taille totale nécessaire
    size_t totalSize = parser.textList.totalTextLen + parser.textList.size + 1;
    pipeline->textContent = (char *)calloc(totalSize, sizeof(char));
    
    if (!pipeline->textContent) {
        printf(" Erreur d'allocation mémoire\n");
        parserFree(&parser);
        free(pipeline->htmlContent);
        return 0;
    }

    // Concaténer tous les textes
    size_t currentPos = 0;
    for (size_t i = 0; i < parser.textList.size; i++) {
        if (parser.textList.contenu[i].contenu) {
            memcpy(pipeline->textContent + currentPos, 
                   parser.textList.contenu[i].contenu, 
                   parser.textList.contenu[i].size);
            currentPos += parser.textList.contenu[i].size;
            
            if (pipeline->textContent[currentPos - 1] != '\n') {
                pipeline->textContent[currentPos++] = ' ';
            }
        }
    }
    pipeline->textContent[currentPos] = '\0';

    printf(" Texte extrait (%zu caractères)\n", strlen(pipeline->textContent));
    
    parserFree(&parser);
    return 1;
}

int pipelineLoadStopwords(RAGPipeline *pipeline, const char *stopwordsFilePath)
{
    if (!pipeline || !stopwordsFilePath) {
        printf(" Erreur: paramètres invalides\n");
        return 0;
    }

    printf(" Chargement des stopwords: %s\n", stopwordsFilePath);
    
    char *stopwordsContent = ioOuvrirFichier(stopwordsFilePath, ioModeRead);
    if (!stopwordsContent) {
        printf("  Attention: impossible de charger les stopwords, continuation sans filtrage\n");
        pipeline->stopWordCount = 0;
        return 1; // Pas critique, on continue
    }

    pipeline->stopWordCount = stopwordsLoadStopWords(stopwordsContent, pipeline->stopWords, MAX_STOPWORDS);
    
    free(stopwordsContent);
    
    printf(" %zu stopwords chargés\n", pipeline->stopWordCount);
    return 1;
}

void pipelineConfigureChunking(RAGPipeline *pipeline, int chunkSize, int overlap)
{
    if (!pipeline) return;
    
    pipeline->chunkSize = chunkSize;
    pipeline->chunkOverlap = overlap;
    
    printf("  Configuration chunking: taille=%d, overlap=%d\n", chunkSize, overlap);
}

int pipelineBuildChunks(RAGPipeline *pipeline)
{
    if (!pipeline || !pipeline->textContent) {
        printf(" Erreur: pipeline non initialisé\n");
        return 0;
    }

    printf(" Tokenization du texte...\n");
    
    // Normaliser
    size_t textLen = strlen(pipeline->textContent);
    char *normalized = (char *)malloc(textLen + 1);
    if (!normalized) {
        printf(" Erreur d'allocation mémoire\n");
        return 0;
    }
    
    tokenizerNormalizeText(normalized, pipeline->textContent, textLen);

    // Tokenizer
    TokenList tokens;
    tokenizerTokenize(normalized, &tokens);
    free(normalized);
    
    printf(" %d tokens créés\n", tokens.count);

    // Filtrer les stopwords
    printf(" Filtrage des stopwords...\n");
    pipeline->filteredTokens.count = 0;
    
    for (int i = 0; i < tokens.count; i++) {
        if (!stopwordsIsStopWord(tokens.words[i], pipeline->stopWords, pipeline->stopWordCount)) {
            strcpy(pipeline->filteredTokens.words[pipeline->filteredTokens.count], tokens.words[i]);
            pipeline->filteredTokens.count++;
            
            if (pipeline->filteredTokens.count >= MAX_TOKENS) {
                printf("  Attention: limite de tokens atteinte (%d)\n", MAX_TOKENS);
                break;
            }
        }
    }
    
    printf(" %d tokens après filtrage\n", pipeline->filteredTokens.count);

    // Créer les chunks
    printf(" Création des chunks (taille=%d, overlap=%d)...\n", 
           pipeline->chunkSize, pipeline->chunkOverlap);
    
    pipeline->chunks = chunkBuildChunksWithOverlap(&pipeline->filteredTokens, pipeline->chunkSize, pipeline->chunkOverlap, &pipeline->chunkCount);
    
    if (!pipeline->chunks) {
        printf(" Erreur lors de la création des chunks\n");
        return 0;
    }
    
    printf(" %d chunks créés\n", pipeline->chunkCount);
    return 1;
}

int pipelineBuildVectors(RAGPipeline *pipeline)
{
    if (!pipeline || !pipeline->chunks) {
        printf(" Erreur: chunks non créés\n");
        return 0;
    }

    printf(" Construction du vocabulaire TF-IDF...\n");
    
    int vocabSize = embeddingBuildTFIDFVocab(pipeline->chunks, pipeline->chunkCount, &pipeline->vocab);
    
    printf(" Vocabulaire: %d mots uniques\n", vocabSize);

    // Calculer IDF
    printf(" Calcul de l'IDF...\n");
    embeddingComputeIDF(pipeline->chunks, pipeline->chunkCount, 
                       &pipeline->vocab, pipeline->idf);

    // Créer les vecteurs TF-IDF
    printf(" Création des vecteurs TF-IDF...\n");
    pipeline->chunkVectors = (ChunkVector *)malloc(sizeof(ChunkVector) * pipeline->chunkCount);
    
    if (!pipeline->chunkVectors) {
        printf(" Erreur d'allocation mémoire\n");
        return 0;
    }

    for (int i = 0; i < pipeline->chunkCount; i++) {
        embeddingBuildChunkVector(&pipeline->chunks[i], &pipeline->vocab, pipeline->idf, &pipeline->chunkVectors[i]);
    }
    
    printf(" %d vecteurs créés\n", pipeline->chunkCount);
    
    pipeline->initialized = 1;
    return 1;
}

QueryResults pipelineQuery(RAGPipeline *pipeline, const char *queryText, int k)
{
    QueryResults emptyResults = {NULL, 0, NULL, 0};
    
    if (!pipeline || !pipeline->initialized) {
        printf(" Erreur: pipeline non initialisé\n");
        return emptyResults;
    }

    if (!queryText || strlen(queryText) == 0) {
        printf(" Erreur: requête vide\n");
        return emptyResults;
    }

    printf("\n Recherche: \"%s\"\n", queryText);
    
    return querySearch(queryText, pipeline->chunks, pipeline->chunkCount, pipeline->chunkVectors, &pipeline->vocab, pipeline->idf, pipeline->stopWords, pipeline->stopWordCount, k);
}

void pipelineDisplayStats(RAGPipeline *pipeline)
{
    if (!pipeline) return;

    printf("   STATISTIQUES DU PIPELINE RAG     \n");

    
    if (pipeline->htmlContent) {
        printf(" Taille HTML:      %8zu caractères \n", strlen(pipeline->htmlContent));
    }
    
    if (pipeline->textContent) {
        printf(" Texte extrait:    %8zu caractères \n", strlen(pipeline->textContent));
    }
    
    printf(" Stopwords:        %8zu mots       \n", pipeline->stopWordCount);
    printf(" Tokens filtrés:   %8d            \n", pipeline->filteredTokens.count);
    printf(" Chunks créés:     %8d            \n", pipeline->chunkCount);
    printf(" Taille chunk:     %8d tokens     \n", pipeline->chunkSize);
    printf(" Overlap:          %8d tokens     \n", pipeline->chunkOverlap);
    printf(" Vocabulaire:      %8d mots       \n", pipeline->vocab.size);
    printf(" État:             %s           \n", 
           pipeline->initialized ? " Prêt   " : " Non init");
    
}

void pipelineFree(RAGPipeline *pipeline)
{
    if (!pipeline) return;

    if (pipeline->htmlContent) {
        free(pipeline->htmlContent);
        pipeline->htmlContent = NULL;
    }

    if (pipeline->textContent) {
        free(pipeline->textContent);
        pipeline->textContent = NULL;
    }

    if (pipeline->chunks) {
        free(pipeline->chunks);
        pipeline->chunks = NULL;
    }

    if (pipeline->chunkVectors) {
        free(pipeline->chunkVectors);
        pipeline->chunkVectors = NULL;
    }

    pipeline->initialized = 0;
}

int pipelineSetup(RAGPipeline *pipeline, 
                  const char *htmlFilePath, 
                  const char *stopwordsFilePath,
                  int chunkSize,
                  int overlap)
{
    printf("   INITIALISATION DU PIPELINE RAG       \n");

    pipelineInit(pipeline);
    
    if (!pipelineLoadHTML(pipeline, htmlFilePath)) {
        return 0;
    }

    if (!pipelineLoadStopwords(pipeline, stopwordsFilePath)) {
        return 0;
    }

    pipelineConfigureChunking(pipeline, chunkSize, overlap);

    if (!pipelineBuildChunks(pipeline)) {
        pipelineFree(pipeline);
        return 0;
    }

    if (!pipelineBuildVectors(pipeline)) {
        pipelineFree(pipeline);
        return 0;
    }

    printf("\n Pipeline initialisé avec succès!\n");
    pipelineDisplayStats(pipeline);
    
    return 1;
}