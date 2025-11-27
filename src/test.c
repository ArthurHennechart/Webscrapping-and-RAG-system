#include "../include/io.h"

int main()
{
    char* t;
    t = ioOuvrirFicher("https___www.telecom-physique.fr_formation_presentation-des-diplomes_.html", ioModeRead);
    printf("%s\n", t);
    free(t);
    return 0;
}