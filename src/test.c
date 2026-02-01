
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "../include/io.h"
#include "../include/parser.h"
#include "../include/tokenizer.h"
#include "../include/stopwords.h"
#include "../include/embedding.h"  
#include "../include/chunk.h"



void testTokenize();
void testBoW();
void testStopwords();
void testChunker();
void testTFIDF();
void testChunkingWithOverlap();
void testTopKSimilarity();

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        printf("Usage : ./test <nom_du_test>\n\n");
        printf("Tests disponibles :\n");
        printf("  tokenize\n");
        printf("  bow\n");
        printf("  stopwords\n");
        printf("  chunker\n");
        printf("  tfidf\n");
        printf("  overlap\n");
        printf("  topk\n");
        return 1;
    }

    if (strcmp(argv[1], "tokenize") == 0)
        testTokenize();
    else if (strcmp(argv[1], "bow") == 0)
        testBoW();
    else if (strcmp(argv[1], "stopwords") == 0)
        testStopwords();
    else if (strcmp(argv[1], "chunker") == 0)
        testChunker();
    else if (strcmp(argv[1], "overlap") == 0)
        testChunkingWithOverlap();
    else if (strcmp(argv[1], "topk") == 0)
        testTopKSimilarity();
    else
    {
        printf("Test inconnu : %s\n", argv[1]);
        printf("Utilise l'un des tests disponibles. (tokenize, bow, stopwords, chunker, overlap, topk)\n");
        return 1;
    }

    return 0;
}



void testTokenize() {
    printf("\nTest tokenize \n\n");

    char text[] = "Le chat dort";
    char normalized[100];
    tokenizerNormalizeText(normalized, text, strlen(text));
    TokenList tokens;
    tokenizerTokenize(normalized, &tokens);
    printf("Tokens count: %d\n", tokens.count);
    for(int i=0; i<tokens.count; i++) printf("%s\n", tokens.words[i]);
}

void testBoW() {
    printf("\nTest bow\n\n");

    Vocabulary vocab = {.size = 0};
    DocumentBoW doc;
    char tokens[3][MAX_WORD_LEN] = {"chat","dort","chat"};
    embeddingBuildBoW(&doc, tokens, 3, &vocab);
    for(int i=0; i<vocab.size; i++)     printf("%s: %d\n", vocab.entries[i].word, vocab.entries[i].frequency);
}


void testStopwords() {
    printf("\nTest stopwords\n\n");

    char text[] = "À la cuisine, le chat dort dans le salon";

    // Normalisation
    char normalized[200];
    tokenizerNormalizeText(normalized, text, strlen(text));

    // Tokenisation
    TokenList tokens;
    tokenizerTokenize(normalized, &tokens);

    // Lecture fichier stopwords
    char *fileContent = ioOuvrirFichier("data/stopwords.txt", ioModeRead);
    if (!fileContent) {
        printf("Erreur : impossible de lire stopwords.txt\n");
        return;
    }

    char stopWords[MAX_STOPWORDS][MAX_WORD_LEN];
    size_t stopWordCount = stopwordsLoadStopWords(fileContent, stopWords, MAX_STOPWORDS);
    free(fileContent);

    printf("Stopwords chargés : %zu\n", stopWordCount);

    // Filtrage
    TokenList filtered;
    filtered.count = 0;

    for (int i = 0; i < tokens.count; i++) {
        if (!stopwordsIsStopWord(tokens.words[i], stopWords, stopWordCount)) {
            strcpy(filtered.words[filtered.count++], tokens.words[i]);
        }
    }

    // Affichage tokens filtrés
    printf("Tokens après suppression des stopwords :\n");
    for (int i = 0; i < filtered.count; i++) {
        printf("%s\n", filtered.words[i]);
    }
}




void testChunker() {
    printf("\nTest chunker\n\n");

    char text[] = "À la cuisine, le chat dort dans le salon";

    // Normalisation
    char normalized[200];
    tokenizerNormalizeText(normalized, text, strlen(text));

    // Tokenisation
    TokenList tokens;
    tokenizerTokenize(normalized, &tokens);

    // Chargement stopwords
    char *fileContent = ioOuvrirFichier("data/stopwords.txt", ioModeRead);
    if (!fileContent) {
        printf("Erreur : impossible de lire stopwords.txt\n");
        return;
    }

    char stopWords[MAX_STOPWORDS][MAX_WORD_LEN];
    size_t stopWordCount = stopwordsLoadStopWords(fileContent, stopWords, MAX_STOPWORDS);
    free(fileContent);

    // Filtrage stopwords
    TokenList filtered;
    filtered.count = 0;
    for (int i = 0; i < tokens.count; i++) {
        if (!stopwordsIsStopWord(tokens.words[i], stopWords, stopWordCount)) {
            strcpy(filtered.words[filtered.count++], tokens.words[i]);
        }
    }

    printf("Tokens après suppression des stopwords (%zu stopwords chargés) :\n", stopWordCount);
    for (int i = 0; i < filtered.count; i++) {
        printf("%s\n", filtered.words[i]);
    }

    // Chunker sur tokens filtrés
    char chunks[MAX_CHUNKS][MAX_CHUNK_LEN];
    int chunkSize = 3;

    int chunkCount = chunkBuildChunks(filtered.words, filtered.count, chunkSize, chunks);

    printf("Chunks (%d):\n", chunkCount);
    for (int i = 0; i < chunkCount; i++) {
        printf("%s\n", chunks[i]);
    }
}

void testTFIDF() {
    printf("Test TF-IDF\n\n");

    char *text = ioOuvrirFichier("data/montecristo.txt", ioModeRead);
    if (!text) {
        printf("Erreur : impossible de lire le fichier texte\n");
        return;
    }

    printf("Texte chargé (%zu caractères)\n", strlen(text));

    // Normalisation
    char normalized[4096];
    tokenizerNormalizeText(normalized, text, strlen(text));

    // Tokenisation
    TokenList tokens;
    tokenizerTokenize(normalized, &tokens);

    // Stopwords
    char *fileContent = ioOuvrirFichier("../data/stopwords.txt", ioModeRead);
    if (!fileContent) {
        printf("Erreur stopwords\n");
        return;
    }
    char stopWords[MAX_STOPWORDS][MAX_WORD_LEN];
    size_t stopWordCount = stopwordsLoadStopWords(fileContent, stopWords, MAX_STOPWORDS);
    free(fileContent);

    // Filtrage stopwords
    TokenList filtered;
    filtered.count = 0;
    for (int i = 0; i < tokens.count; i++)
        if (!stopwordsIsStopWord(tokens.words[i], stopWords, stopWordCount))
            strcpy(filtered.words[filtered.count++], tokens.words[i]);

    // Chunking
    int chunkSize = 100;
    printf("Longueur des chunks: %d\n", chunkSize);
    int chunkCount = (filtered.count - chunkSize + 1 > 0) ? filtered.count - chunkSize + 1 : 0;

    TokenList *chunkTokens = malloc(sizeof(TokenList) * chunkCount);
    for (int i = 0; i < chunkCount; i++) {
        chunkTokens[i].count = 0;
        for (int j = 0; j < chunkSize; j++)
            strcpy(chunkTokens[i].words[chunkTokens[i].count++], filtered.words[i + j]);
    }

    // Vocabulaire TF-IDF
    TFIDFVocabulary tfvocab;
    int vocabSize = embeddingBuildTFIDFVocab(chunkTokens, chunkCount, &tfvocab);
    printf("Vocabulaire (%d mots) :\n", vocabSize);
    for (int i = 0; i < tfvocab.size; i++)
        printf("%s ", tfvocab.entries[i].word);
    printf("\n");

    // IDF
    double idf[MAX_VOCAB_SIZE] = {0};
    embeddingComputeIDF(chunkTokens, chunkCount, &tfvocab, idf);

    // Calculer tous les vecteurs TF-IDF et les stocker
    ChunkVector *chunkVectors = malloc(sizeof(ChunkVector) * chunkCount);
    for (int i = 0; i < chunkCount; i++)
        embeddingBuildChunkVector(&chunkTokens[i], &tfvocab, idf, &chunkVectors[i]);

    // Affichage TF-IDF
    printf("\nVecteurs TF-IDF :\n");
    for (int i = 0; i < chunkCount; i++) {
        printf("Chunk %d : ", i);
        for (int j = 0; j < chunkVectors[i].length; j++)
            if (chunkVectors[i].values[j] > 0.0)
                printf("%s=%.2f ", tfvocab.entries[j].word, chunkVectors[i].values[j]);
        printf("\n");
    }

    // Similitude cosinus entre premier et deuxième chunks
    if (chunkCount >= 2) {
        double sim = embeddingCosineSimilarity(&chunkVectors[0], &chunkVectors[1]);
        printf("\nSimilitude cosinus entre chunk 0 et chunk 1 : %.4f\n", sim);
    }

    // Trouver le chunk le plus proche de chaque chunk
    for (int i = 0; i < chunkCount; i++) {
        double sim;
        int nearest = embeddingFindMostSimilarChunk(&chunkVectors[i], chunkVectors, chunkCount, &sim);
        printf("Chunk %d est le plus proche de Chunk %d (sim=%.4f)\n", i, nearest, sim);
    }

    // Libération
    free(chunkTokens);
    free(chunkVectors);
}

void testChunkingWithOverlap()
{
    printf("test overlap\n");
    
    // Créer une liste de tokens de test
    TokenList tokens;
    tokens.count = 10;
    
    // Tokens: ["mot1", "mot2", "mot3", ..., "mot10"]
    for (int i = 0; i < tokens.count; i++) {
        sprintf(tokens.words[i], "mot%d", i + 1);
    }
    
    printf("Tokens originaux (%d tokens):\n", tokens.count);
    for (int i = 0; i < tokens.count; i++) {
        printf("%s ", tokens.words[i]);
    }
    printf("\n\n");
    
    // Test 1: chunkSize=4, overlap=2
    printf("Configuration 1: chunkSize=4, overlap=2\n");
    printf("(Chaque chunk a 4 mots, 2 mots en commun avec le suivant)\n");
    
    int chunkCount1;
    TokenList *chunks1 = chunkBuildChunksWithOverlap(&tokens, 4, 2, &chunkCount1);
    
    if (chunks1) {
        printf("Nombre de chunks créés: %d\n", chunkCount1);
        for (int i = 0; i < chunkCount1; i++) {
            printf("  Chunk %d (%d mots): ", i, chunks1[i].count);
            for (int j = 0; j < chunks1[i].count; j++) {
                printf("%s ", chunks1[i].words[j]);
            }
            printf("\n");
        }
        free(chunks1);
    }
    
    printf("\n");
    
    // Test 2: chunkSize=5, overlap=3
    printf("Configuration 2: chunkSize=5, overlap=3\n");
    printf("(Chaque chunk a 5 mots, 3 mots en commun avec le suivant)\n");
    
    int chunkCount2;
    TokenList *chunks2 = chunkBuildChunksWithOverlap(&tokens, 5, 3, &chunkCount2);
    
    if (chunks2) {
        printf("Nombre de chunks créés: %d\n", chunkCount2);
        for (int i = 0; i < chunkCount2; i++) {
            printf("  Chunk %d (%d mots): ", i, chunks2[i].count);
            for (int j = 0; j < chunks2[i].count; j++) {
                printf("%s ", chunks2[i].words[j]);
            }
            printf("\n");
        }
        free(chunks2);
    }
    
    printf("\n");
    
    // Test 3: chunkSize=3, overlap=1 (fenêtre glissante classique)
    printf("Configuration 3: chunkSize=3, overlap=1\n");
    printf("(Fenêtre glissante avec 1 mot de chevauchement)\n");
    
    int chunkCount3;
    TokenList *chunks3 = chunkBuildChunksWithOverlap(&tokens, 3, 1, &chunkCount3);
    
    if (chunks3) {
        printf("Nombre de chunks créés: %d\n", chunkCount3);
        for (int i = 0; i < chunkCount3; i++) {
            printf("  Chunk %d (%d mots): ", i, chunks3[i].count);
            for (int j = 0; j < chunks3[i].count; j++) {
                printf("%s ", chunks3[i].words[j]);
            }
            printf("\n");
        }
        free(chunks3);
    }
}

void testTopKSimilarity()
{
    printf("test Top-K résultats les plus similaires\n");
    
    // Créer des chunks de test avec des mots différents
    int numChunks = 6;
    TokenList *chunks = (TokenList *)malloc(sizeof(TokenList) * numChunks);
    
    // Chunk 0: "chat dort maison"
    chunks[0].count = 3;
    strcpy(chunks[0].words[0], "chat");
    strcpy(chunks[0].words[1], "dort");
    strcpy(chunks[0].words[2], "maison");
    
    // Chunk 1: "chat joue jardin" (similaire à 0: a "chat")
    chunks[1].count = 3;
    strcpy(chunks[1].words[0], "chat");
    strcpy(chunks[1].words[1], "joue");
    strcpy(chunks[1].words[2], "jardin");
    
    // Chunk 2: "chien dort niche" (similaire à 0: a "dort")
    chunks[2].count = 3;
    strcpy(chunks[2].words[0], "chien");
    strcpy(chunks[2].words[1], "dort");
    strcpy(chunks[2].words[2], "niche");
    
    // Chunk 3: "oiseau vole ciel" (différent)
    chunks[3].count = 3;
    strcpy(chunks[3].words[0], "oiseau");
    strcpy(chunks[3].words[1], "vole");
    strcpy(chunks[3].words[2], "ciel");
    
    // Chunk 4: "chat dort confortable" (très similaire à 0: a "chat" et "dort")
    chunks[4].count = 3;
    strcpy(chunks[4].words[0], "chat");
    strcpy(chunks[4].words[1], "dort");
    strcpy(chunks[4].words[2], "confortable");
    
    // Chunk 5: "maison grande belle" (similaire à 0: a "maison")
    chunks[5].count = 3;
    strcpy(chunks[5].words[0], "maison");
    strcpy(chunks[5].words[1], "grande");
    strcpy(chunks[5].words[2], "belle");
    
    printf("Chunks de test:\n");
    for (int i = 0; i < numChunks; i++) {
        printf("  Chunk %d: ", i);
        for (int j = 0; j < chunks[i].count; j++) {
            printf("%s ", chunks[i].words[j]);
        }
        printf("\n");
    }
    printf("\n");
    
    // Construire le vocabulaire TF-IDF
    TFIDFVocabulary vocab;
    embeddingBuildTFIDFVocab(chunks, numChunks, &vocab);
    
    printf("Vocabulaire construit: %d mots uniques\n\n", vocab.size);
    
    // Calculer IDF
    double idf[MAX_VOCAB_SIZE];
    embeddingComputeIDF(chunks, numChunks, &vocab, idf);
    
    // Créer les vecteurs TF-IDF pour tous les chunks
    ChunkVector *vectors = (ChunkVector *)malloc(sizeof(ChunkVector) * numChunks);
    for (int i = 0; i < numChunks; i++) {
        embeddingBuildChunkVector(&chunks[i], &vocab, idf, &vectors[i]);
    }
    
    // Test: trouver les 3 chunks les plus similaires au chunk 0
    printf("Recherche des 3 chunks les plus similaires au Chunk 0 (\"chat dort maison\")\n");
    printf("(en excluant le chunk 0 lui-même)\n\n");
    
    int k = 3;
    SimilarityResult *results = (SimilarityResult *)malloc(sizeof(SimilarityResult) * k);
    
    int resultCount = embeddingFindTopKSimilarChunksExcludeSelf(&vectors[0], vectors, numChunks, k, results);
    
    printf("Top-%d résultats:\n", resultCount);
    for (int i = 0; i < resultCount; i++) {
        int chunkIdx = results[i].chunkIndex;
        double sim = results[i].similarity;
        
        printf("  %d. Chunk %d (similarité: %.4f): ", i + 1, chunkIdx, sim);
        for (int j = 0; j < chunks[chunkIdx].count; j++) {
            printf("%s ", chunks[chunkIdx].words[j]);
        }
        printf("\n");
    }
    
    printf("\n");
    
    // Test 2: Créer une requête et trouver les chunks les plus pertinents
    printf("Test avec une requête: \"chat maison\"\n\n");
    
    TokenList query;
    query.count = 2;
    strcpy(query.words[0], "chat");
    strcpy(query.words[1], "maison");
    
    ChunkVector queryVector;
    embeddingBuildChunkVector(&query, &vocab, idf, &queryVector);
    
    int k2 = 5;
    SimilarityResult *results2 = (SimilarityResult *)malloc(sizeof(SimilarityResult) * k2);
    
    int resultCount2 = embeddingFindTopKSimilarChunks(&queryVector, vectors, numChunks, k2, results2);
    
    printf("Top-%d chunks pour la requête \"chat maison\":\n", resultCount2);
    for (int i = 0; i < resultCount2; i++) {
        int chunkIdx = results2[i].chunkIndex;
        double sim = results2[i].similarity;
        
        printf("  %d. Chunk %d (similarité: %.4f): ", i + 1, chunkIdx, sim);
        for (int j = 0; j < chunks[chunkIdx].count; j++) {
            printf("%s ", chunks[chunkIdx].words[j]);
        }
        printf("\n");
    }
    
    // Nettoyage
    free(chunks);
    free(vectors);
    free(results);
    free(results2);
}
