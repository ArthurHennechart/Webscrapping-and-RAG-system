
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

int main()
{
   
    //char* t;
    //t = ioOuvrirFichier("../https___www.telecom-physique.fr_formation_presentation-des-diplomes_.html", ioModeRead);
    
<<<<<<< HEAD
    Parser p;
    if (parserCreate(&p, t) != PARSER_SUCCESS)
    {
        printf("oops\n");
        return 0;
    }
    printf("total text len = %lu\n", p.textList.totalTextLen);
    ioEcrireParser("parsed.html", p);
    free(t);
=======
    //ioEcrireFicher("test.txt", "Ceci est un test d'ecriture dans un fichier.\nDeuxieme ligne.");
    
    //Parser p={0};
    //p.textList.capacity = 3;
    //p.textList.size = 2;
    //p.textList.contenu = malloc(3 * sizeof(parserText));
    //p.textList.contenu[0].contenu = "Premier texte.\n";
    //p.textList.contenu[0].size = strlen("Premier texte.\n");
    //p.textList.contenu[1].contenu = "Deuxieme texte."; 
    //p.textList.contenu[1].size = strlen("Deuxieme texte.");
    //p.textList.totalTextLen = p.textList.contenu[0].size + p.textList.contenu[1].size;
    //parserCreate(&p, t); 
    
    //free(t);
    //ioEcrireParser("parser_output.txt", p);


   // Parser p;
   // p.textList.size = 3;
   // p.textList.totalTextLen = 0;

   // p.textList.contenu = malloc(sizeof(ParserText) * p.textList.size);


   // p.textList.contenu[0].contenu = strdup("Bonjour;");
   // p.textList.contenu[0].size = strlen(p.textList.contenu[0].contenu);


   // p.textList.contenu[1].contenu = strdup("Ceci est un test\navec retour ligne");
   // p.textList.contenu[1].size = strlen(p.textList.contenu[1].contenu);


   // p.textList.contenu[2].contenu = strdup("Dernière ligne");
   // p.textList.contenu[2].size = strlen(p.textList.contenu[2].contenu);


   // p.textList.totalTextLen =
   //     p.textList.contenu[0].size +
   //     p.textList.contenu[1].size +
   //     p.textList.contenu[2].size;

    //Parser p;
    //if (parserCreate(&p, t) != PARSER_SUCCESS)
    //{
    //    printf("oops\n");
    //    return 0;
    //}
    //printf("total text len = %lu\n", p.textList.totalTextLen);
    //ioEcrireParser("parsed.html", p);
    //free(t);
    //
    //int r = ioEcrireCSV("test.csv", p);
    //
    //printf("Résultat écriture CSV = %d\n", r);
    //
    //
    //for (size_t i = 0; i < p.textList.size; i++)
    //    free(p.textList.contenu[i].contenu);
    //
    //free(p.textList.contenu);
    //
    //return 0;*/
>>>>>>> f275805 (ajout quelques modifs)
    
    testTFIDF();
  
    printf("test complet\n");
    parserFree(&p);

    return 0;
}


void testTokenize() {
    printf("\nTest tokenize 1\n\n");

    char text[] = "Le chat dort";
    char normalized[100];
    tokenizerNormalizeText(normalized, text, strlen(text));
    TokenList tokens;
    tokenizerTokenize(normalized, &tokens);
    printf("Tokens count: %d\n", tokens.count);
    for(int i=0; i<tokens.count; i++) printf("%s\n", tokens.words[i]);
}

void testBoW() {
    printf("\nTest tokenize 2\n\n");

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
    char *fileContent = ioOuvrirFichier("../data/stopwords.txt", ioModeRead);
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
