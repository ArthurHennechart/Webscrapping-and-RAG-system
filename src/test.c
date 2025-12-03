#include "../include/io.h"
#include "../include/parser.h"

int main()
{
    char* t;
    t = ioOuvrirFicher("../https___www.telecom-physique.fr_formation_presentation-des-diplomes_.html", ioModeRead);
    
    //ioEcrireFicher("test.txt", "Ceci est un test d'ecriture dans un fichier.\nDeuxieme ligne.");
    
    Parser p={0};
    //p.textList.capacity = 3;
    //p.textList.size = 2;
    //p.textList.texts = malloc(3 * sizeof(parserText));
    //p.textList.texts[0].contenu = "Premier texte.\n";
    //p.textList.texts[0].size = strlen("Premier texte.\n");
    //p.textList.texts[1].contenu = "Deuxieme texte."; 
    //p.textList.texts[1].size = strlen("Deuxieme texte.");
    //p.textList.totalTextSize = p.textList.texts[0].size + p.textList.texts[1].size;
    parserCreate(&p, t); 
    
    free(t);
    //ioEcrireParser("parser_output.txt", p);
}


