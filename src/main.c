#include "../include/config.h"
#include "../include/tokenizer.h"
#include "../include/stopwords.h"
#include "../include/embedding.h"
#include "../include/chunk.h"
#include "../include/parser.h"
#include "../include/types.h"
#include "../include/io.h"
#include <stdio.h>
#include <string.h>

int main()
{
    // Charger stopwords
    char stopWords[MAX_STOPWORDS][MAX_WORD_LEN];
    size_t stopWordCount = stopwordsLoadStopWords("data/stopwords.txt",
                                         stopWords,
                                         MAX_STOPWORDS);

    if (stopWordCount == 0)
    {
        printf("Erreur : stopwords non chargés\n");
        return 1;
    }

    // Texte exemple (temporaire)
    char text[] = "Les ingénieurs de Telecom Physique développent des projets en C";
    TokenList tokens;
    tokenizerTokenize(text, &tokens);

    // Supprimer les stopwords
    TokenList filtered;
    filtered.count = 0;
    for (int i = 0; i < tokens.count; i++)
    {
        if (!stopwordsIsStopWord(tokens.words[i], stopWords, stopWordCount))
        {   
            strcpy(filtered.words[filtered.count++], tokens.words[i]);
        }
    }

    // Créer vocabulaire et BoW
    Vocabulary vocab = {.size = 0};
    DocumentBoW doc;
    embeddingBuildBoW(&doc, filtered.words, filtered.count, &vocab);

    // Affichage
    printf("Vocabulaire :\n");
    for (int i = 0; i < vocab.size; i++)
        printf("%s : %d\n", vocab.entries[i].word, vocab.entries[i].frequency);

    return 0;
}
