#include "../include/io.h"

int main()
{
    char* t;
    t = ioOuvrirFicher("../https___www.telecom-physique.fr_formation_presentation-des-diplomes_.html", ioModeRead);
    printf("%s\n", t);
    free(t);
    
    ioEcrireFicher("test.txt", "Ceci est un test d'ecriture dans un fichier.\nDeuxieme ligne.");
    return 0;
}