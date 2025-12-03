#include "../include/parser.h"

const char** voidbalises = {
    "br",
    "hr",
    "img",
    "input",
    "link",
    "base",
    "meta",
    "param",
    "area",
    "embed",
    "col",
    "track",
    "source"
};
const size_t nb_voidbalises = 13;

bool parserBaliseIsVoid(const char* name)
{
    for (size_t i = 0; i < nb_voidbalises; i += 1)
        if (strcmp(name, voidbalises[i], strlen(voidbalises[i]) == 0))
            return true;

    return false;
}

int parserAddText(Parser* p, const char* contenu)
{
    if (!p)
        return 0;

    if (!contenu)
        return 0;

    parserText txt = {0};

    size_t l = strlen(contenu);
    char* str = (char*)calloc(l + 1, sizeof(char));

    if (!str)
        return 0;
    str[l] = '\0';

    txt.contenu = str;
    txt.size = l + 1;
    
     
    if (p->textListe.size >= p->textListe.capacity)
    {
       p->textListe.capacity *= 2;
       p->textListe.texts = (ParserText*)realloc(p->textListe.texts, p->textListe.capacity*sizeof(ParserText));
    }
    p->textListe[p->textListe.size++] = text;

    return 1;
}

int parserAddBalise(Parser* p, const char* name, ParserText contenu)
{
    if (!p)
        return 0;

    if (!name)
        return 0;

    ParserBalise balise = {0};

    size_t l = strlen(name);
    char* str = (char*)calloc(l + 1, sizeof(char));
   
    if (!n)
        return 0;

    str[l] = '\0';
    strncpy(str, name, l);
    
    balise.nom = str;

    if (!content)
        return 1;     
    
    balise.nom = n;
    balise.contenu = contenu;

    if (p->baliseList.size >= p->baliseList.capacity)
    {
       p->baliseList.capacity *= 2;
       p->baliseList.balises = (parserBalise*)realloc(p->baliseList.balises, p->baliseList.capacity*sizeof(ParserBalise));
    }
    p->baliseList[p->baliseList.size++] = balise;
}

int parserCreate(Parser* p, const char* data)
{
    if (!data)
        return 0;
    
    size_t l = strlen(data);
    size_t i = 0;

    char textbuf[3000];
    char balisebuf[3000];

    size_t textbuf_idx = 0;
    size_t balisebuf_idx = 0;

    bool openbracket = false;
    bool closedbracket = false;

    while (i < l)
    {
        textbuf_idx = 0;
        balisebuf_idx = 0;

        if (data[i] == '<')
        {
            openbracket = true;
            
            i += 1;
            while (i != ' ' && i < l)
                balisebuf[balisebuf_idx++] = data[i++];
            balisebuf[balisebuf_idx] = '\0';    
            
            i+=1;
            while (i != '>' && i < l)
            {
                // si on ouvre une nouvelle balise sans fermer la derniere
                if (data[i] == '<')
                    return 0;
                i+=1;
            }
            closedbracket = true;
        }
    }

    return 1;
}
