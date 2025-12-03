#include "../include/parser.h"


const char voidbalises[14][20] = {
    "!DOCTYPE",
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

// definition d'une pile car les balises peuvent contenir des sous balises
typedef struct ParserBalisePile
{
   char** names;
   size_t capacity;
   size_t size;
} ParserBalisePile;

int parserBalisePileCreate(ParserBalisePile* p)
{
    if (!p)
        return 0;
    
    p->capacity = 20;
    p->size = 0;
    p->names = (char**)calloc(p->capacity, sizeof(char*));

    if (!p->names)
        return 0;

    return 1;
}

int parserBalisePileAdd(ParserBalisePile* p, char* name)
{
    if (!p)
        return 0;

    if (p->size >= p->capacity)
    {
        p->capacity *= 2;
        p->names = (char**)realloc(p->names, p->capacity*sizeof(char*));
    }

    p->names[p->size++] = strdup(name);
    return 1;
}

int parserBalisePileDepile(ParserBalisePile* p)
{
    if (!p)
        return 0;

    if (p->size <= 0)
        return 0;

    free(p->names[--p->size]);
    return 1;
}

int parserBalisePileFree(ParserBalisePile* p)
{
    if (!p)
        return 0;

    for (size_t i = 0; i < p->capacity; i += 1)
        free(p->names[i]);
    free(p->names);
    
    return 1;
}

/////

bool parserBaliseIsVoid(const char* name)
{
    for (size_t i = 0; i < nb_voidbalises; i += 1)
        if (strcmp(name, voidbalises[i]) == 0)
            return true;

    return false;
}


int parserTextListCreate(Parser* p)
{
    if (!p)
        return 0;

    p->textList.capacity = 20;
    p->textList.size = 0;
    p->textList.texts = (ParserText*)calloc(p->textList.capacity, sizeof(ParserText));

    if (!p->textList.texts)
        return 0;
    
    return 1;
}

int parserAddText(Parser* p, const char* contenu)
{
    if (!p)
        return 0;

    if (!contenu)
        return 0;

    ParserText txt = {0};

    size_t l = strlen(contenu);
    char* str = (char*)calloc(l + 1, sizeof(char));

    if (!str)
        return 0;
    str[l] = '\0';

    txt.contenu = str;
    txt.size = l + 1;
    
     
    if (p->textList.size >= p->textList.capacity)
    {
       p->textList.capacity *= 2;
       p->textList.texts = (ParserText*)realloc(p->textList.texts, p->textList.capacity*sizeof(ParserText));
    }
    p->textList.texts[p->textList.size++] = txt;

    return 1;
}

int parserBaliseListCreate(Parser* p)
{
    if (!p)
        return 0;

    p->baliseList.capacity = 20;
    p->baliseList.size = 0;
    p->baliseList.balises = (ParserBalise*)calloc(p->baliseList.capacity, sizeof(ParserBalise));

    if (!p->baliseList.balises)
        return 0;
    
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
   
    if (!str)
        return 0;

    str[l] = '\0';
    strncpy(str, name, l);
    
    balise.nom = str;
 
    balise.nom = str;
    balise.contenu = contenu;

    if (p->baliseList.size >= p->baliseList.capacity)
    {
       p->baliseList.capacity *= 2;
       p->baliseList.balises = (ParserBalise*)realloc(p->baliseList.balises, p->baliseList.capacity*sizeof(ParserBalise));
    }
    p->baliseList.balises[p->baliseList.size++] = balise;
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
    
    if (!parserBaliseListCreate(p))
        return 0;

    if (!parserTextListCreate(p))
        return 0;

    ParserBalisePile balisepile;
    if (!parserBalisePileCreate(&balisepile))
        return 0;


    bool contenu_lu = false;
    
    printf("Parser commence\n");
    while (i < l)
    {
        textbuf_idx = 0;
        balisebuf_idx = 0;

        while (data[i] != '<' && i < l)
            i += 1;
        
        if (data[i] == '<')
        {    
            i += 1;
            
            // ignorer les commentaires
            if (data[i] == '!' && (data[i+1] == '-' && data[i+2] == '-'))
            {
                //printf("commentaire : %c%c%c\n", data[i], data[i+1], data[i+2]);
                i += 3;
                while (i < l && !(data[i] == '-' && data[i+1] == '-' && data[i+2] == '>'))
                    i += 1;
                i += 2;
                //printf("%c%c%c\n", data[i-2], data[i-1], data[i]);
                continue;
            }

            // lire le nom de la balise
            while (i < l && data[i] != ' ' && data[i] != '>')
                balisebuf[balisebuf_idx++] = data[i++];
            balisebuf[balisebuf_idx] = '\0';
            
            printf("balise : %s\n", balisebuf);
            if (i < l && data[i] == ' ')
            {
                while (i < l && data[i] != '>')
                {
                    // si on ouvre une nouvelle balise sans fermer la derniere
                    if (data[i] == '<')
                    {
                        printf("balise non fermee!\n");
                        parserBalisePileFree(&balisepile);
                        return 0;
                    }
                    i+=1;
                }
            }
        }
        
        i += 1;
        // on cherche la balise fermante ou une sous-balise et on lit le contenu en mm temps s'il existe
        while (i < l && data[i] != '<')
        {
            //printf("en train de lire %c\n", data[i]);
            textbuf[textbuf_idx++] = data[i];
            
            if (data[i] != '\n' && data[i] != '\t' && data[i] != ' ' && data[i] != '<')
                contenu_lu = true;
            i += 1;
        }
        textbuf[textbuf_idx] = '\0';

        if (data[i] == '<')
        {
            if (data[++i] == '/') 
            {
                printf("fermeture de la balise %s\n", balisebuf);
                // on compare la balise ouverte actuellement avec la cloture pour voir si elle a bien ete fermee
                i += 1;

                for (size_t j = 0; j < balisebuf_idx && i < l && data[i] != '>'; j += 1, i += 1)
                {
                    if (data[i] != balisebuf[j])
                    {
                        parserBalisePileFree(&balisepile);
                        return 0;
                    }
                }

                // ici la balise est bien cloturee, donc on l'ajoute
                printf("ajout de balise avec texte : %s\n", balisebuf);
                parserAddText(p, textbuf);
                parserAddBalise(p, balisebuf, p->textList.texts[p->textList.size - 1]); 
            }
            else 
            {
                // si on ouvre une nouvelle balise alors qu'on a du contenu texte on aborte
                if (contenu_lu)
                {
                    parserBalisePileFree(&balisepile);
                    return 0;
                }
                 
                if (!parserBaliseIsVoid(balisebuf))
                    parserBalisePileAdd(&balisepile, balisebuf); 
                    //printf("balise %s ne se ferme pas\n\n", balisebuf);
                i -= 1;
            }
        }
        
    }

    parserBalisePileFree(&balisepile);
    
    printf("Parser succes\n");
    return 1;
}
