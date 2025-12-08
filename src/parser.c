#include "../include/parser.h"

#define PARSER_END_REACHED 2
#define PARSER_ERROR_INVALID_POINTER 0
#define PARSER_SUCCESS 1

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
        return PARSER_ERROR_INVALID_POINTER;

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

int parserEnded(Parser* p)
{ 
    if (!p)
        return PARSER_ERROR_INVALID_POINTER;

    if (p->data.i >= p->data.len)
        return 1;
    return 0;
}

int parserAdvance(Parser* p)
{
    if (!p)
        return PARSER_ERROR_INVALID_POINTER;

    if (parserEnded(p))
        return 2;

    p->data.i++;

    return 1; 
}

int parserCreate(Parser* p, const char* data)
{
    if (!data)
        return PARSER_ERROR_INVALID_POINTER;
    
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
    return PARSER_SUCCESS;
}
