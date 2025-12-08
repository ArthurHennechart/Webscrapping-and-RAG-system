#include "../include/io.h"
#include "../include/parser.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int main()
{
    //char* t;
    //t = ioOuvrirFicher("../https___www.telecom-physique.fr_formation_presentation-des-diplomes_.html", ioModeRead);
    
    //ioEcrireFicher("test.txt", "Ceci est un test d'ecriture dans un fichier.\nDeuxieme ligne.");
    
    //Parser p={0};
    //p.textList.capacity = 3;
    //p.textList.size = 2;
    //p.textList.texts = malloc(3 * sizeof(parserText));
    //p.textList.texts[0].contenu = "Premier texte.\n";
    //p.textList.texts[0].size = strlen("Premier texte.\n");
    //p.textList.texts[1].contenu = "Deuxieme texte."; 
    //p.textList.texts[1].size = strlen("Deuxieme texte.");
    //p.textList.totalTextSize = p.textList.texts[0].size + p.textList.texts[1].size;
    //parserCreate(&p, t); 
    
    //free(t);
    //ioEcrireParser("parser_output.txt", p);


    Parser p;
    p.textList.size = 3;
    p.textList.totalTextSize = 0;

    p.textList.texts = malloc(sizeof(ParserText) * p.textList.size);


    p.textList.texts[0].contenu = strdup("Bonjour;");
    p.textList.texts[0].size = strlen(p.textList.texts[0].contenu);


    p.textList.texts[1].contenu = strdup("Ceci est un test\navec retour ligne");
    p.textList.texts[1].size = strlen(p.textList.texts[1].contenu);


    p.textList.texts[2].contenu = strdup("Dernière ligne");
    p.textList.texts[2].size = strlen(p.textList.texts[2].contenu);


    p.textList.totalTextSize =
        p.textList.texts[0].size +
        p.textList.texts[1].size +
        p.textList.texts[2].size;


    int r = ioEcrireCSV("test.csv", p);

    printf("Résultat écriture CSV = %d\n", r);


    for (size_t i = 0; i < p.textList.size; i++)
        free(p.textList.texts[i].contenu);

    free(p.textList.texts);

    return 0;
}




