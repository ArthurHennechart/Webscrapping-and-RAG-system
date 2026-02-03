#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "../include/io.h"
#include "../include/parser.h"
#include "../include/tokenizer.h"
#include "../include/stopwords.h"
#include "../include/embedding.h"  
#include "../include/chunk.h"

int main(int argc, char* argv[])
{
    
    if (argc != 2)
    {
        fprintf(stderr, "Entrez un unique parametre qui est le chemin vers le fichier HTML\n");
        return 1;
    }
    char* htmlFile = argv[1];
    
    size_t l = strlen(htmlFile);

    if (l < 6)
    {
        fprintf(stderr, "'%s' n'est pas un fichier HTML valide.\n", htmlFile);
        return 1;
    }

    if (strcmp(htmlFile + l - 5, ".html") != 0)
    {
        fprintf(stderr, "'%s' n'est pas un fichier HTML valide.\n", htmlFile);
        return 1;
    }

    size_t l2 = strlen("_simplified");
    size_t sz = l2 + strlen(htmlFile);

    char* path = (char*)calloc(sz + 1, sizeof(char));

    int inx = strcspn(htmlFile, ".");

    strncat(path, htmlFile, inx);
    strcat(path, "_simplified.html");

    printf("path = %s\n", path);

    char* f = ioOuvrirFichier(htmlFile, ioModeRead);
    if (!f)
        return 1;

    Parser p;
    int ret = parserCreate(&p, f);
    if (ret != PARSER_SUCCESS)
    {
        fprintf(stderr, "Erreur dans le parsing\n");
        exit(1);
    }

    int r = ioEcrirePageSimplifiee(path, p);
    if (!r)
    {
        fprintf(stderr, "Erreur dans l'ecriture\n");
        exit(1);
    }

    parserFree(&p);
    free(path);
    return 0;
}
