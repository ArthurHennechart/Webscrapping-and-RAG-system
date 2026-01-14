
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "../include/io.h"
#include "../include/parser.h"
#include "../include/tokenizer.h"
#include "../include/stopwords.h"
#include "../include/embedding.h"  


void testTokenize();
void testBoW();
void testStopwords();

int main()
{
   
    char* t;
    t = ioOuvrirFichier("../https___www.telecom-physique.fr_formation_presentation-des-diplomes_.html", ioModeRead);
    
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

    Parser p;
    if (parserCreate(&p, t) != PARSER_SUCCESS)
    {
        printf("oops\n");
        return 0;
    }
    printf("total text len = %lu\n", p.textList.totalTextLen);
    ioEcrireParser("parsed.html", p);
    free(t);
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
    
    testTokenize();
    testBoW();
    testStopwords();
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
    buildBoW(&doc, tokens, 3, &vocab);
    for(int i=0; i<vocab.size; i++)
        printf("%s: %d\n", vocab.entries[i].word, vocab.entries[i].frequency);
}

void testStopwords() {
    printf("\nTest tokenize 3\n\n");

    char text[] = "À la cuisine, le chat dort dans le salon";

    char normalized[200];
    tokenizerNormalizeText(normalized, text, strlen(text));

    TokenList tokens;
    tokenizerTokenize(normalized, &tokens);

    char stopWords[MAX_STOPWORDS][MAX_WORD_LEN];

    char* stpwords = ioOuvrirFichier("../data/stopwords.txt", ioModeRead);
    //printf("fichier ouvert %s\n", stpwords);
    size_t stopWordCount = stopwordsLoadStopWords(stpwords, stopWords, MAX_STOPWORDS);

    TokenList filtered;
    filtered.count = 0;
    for(int i = 0; i < tokens.count; i++) {
        if(!stopwordsIsStopWord(tokens.words[i], stopWords, stopWordCount)) {
            strcpy(filtered.words[filtered.count++], tokens.words[i]);
        }
    }

    printf("Tokens après suppression des stopwords (%zu stopwords chargés) :\n", stopWordCount);
    for(int i = 0; i < filtered.count; i++) {
        printf("%s\n", filtered.words[i]);
    }
    
    free(stpwords);
}
