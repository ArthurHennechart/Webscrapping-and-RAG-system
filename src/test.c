#include "../include/io.h"
#include "../include/parser.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int main()
{
    char* t;
    t = ioOuvrirFicher("../https___www.telecom-physique.fr_formation_presentation-des-diplomes_.html", ioModeRead);
    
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


    int r = ioEcrireCSV("test.csv", p);

    printf("Résultat écriture CSV = %d\n", r);


    for (size_t i = 0; i < p.textList.size; i++)
        free(p.textList.contenu[i].contenu);

    free(p.textList.contenu);

    return 0;
}




