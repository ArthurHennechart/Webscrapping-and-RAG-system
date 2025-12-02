#include "../include/parser.h"



int parserAddBalise(Parser* p, const char* name, parserText contenu)
{
    if (!p)
        return 0;

    if (!name)
        return 0;

    // ParserBalise* balise = (ParserBalise*)calloc(1, sizeof(ParserBalise));

    ParserBalise balise = {0};

    size_t l = strlen(name);
    char* n = (char*)calloc(l + 1, sizeof(char));
   
    if (!n)
        return 0;

    n[l] = '\0';
    strncpy(n, name, l);
    
    balise.nom = n;

    if (!content)
        return 1;     
    
    balise.nom = n;
    balise.contenu = contenu;

    if (p->baliseList.size >= p->baliseList.capacity)
    {
        
    }
}

int parserCreate(Parser* p, const char* data)
{
    if (!data)
        return -1;

    

}
