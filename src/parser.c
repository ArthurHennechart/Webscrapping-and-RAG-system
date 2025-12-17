#include "../include/parser.h"

const char voidbalises[][30] = {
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

/////

bool parserBaliseIsVoid(const char* name)
{
    for (size_t i = 0; i < nb_voidbalises; i += 1)
        if (strcmp(name, voidbalises[i]) == 0)
            return true;

    return false;
} 

int parserGetPos(Parser* p)
{
    return p->data.i;
}

char parserLastChar(Parser* p)
{
    return p->data.contenu[parserGetPos(p)];
}

char parserRelCharAt(Parser* p, size_t n)
{
    return p->data.contenu[parserGetPos(p) + n];
}

char parserCharAt(Parser* p, size_t i)
{
    if (i < 0 || i > p->data.len)
        return PARSER_ERROR_INVALID_ARGUMENT;

   return p->data.contenu[i]; 
}

int parserEnded(Parser* p)
{ 
    if (p->data.i > p->data.len - 1)
        return PARSER_END_REACHED;
    return PARSER_END_NOT_REACHED;
}

int parserAdvance(Parser* p, size_t n)
{
    if (parserEnded(p) == PARSER_END_REACHED)
        return PARSER_END_REACHED;

    p->data.i += n;

    return PARSER_FUNCTION_SUCCESS; 
}

void printBalisePile(Parser* p)
{
    size_t l = p->data.balisePile.size;

    //printf("-- Pile actuelle: taille %lu --\n", l);
    if (l == 0)
        return;

    for (size_t i = 0; i < l; i += 1)
    {
        //printf(" - %lu : %s\n", l - i - 1, p->data.balisePile.contenu[l - i - 1].nom);
    }
}

int parserParseBaliseOuvrante(Parser* p)
{
    if (parserEnded(p) == PARSER_END_REACHED)
        return PARSER_END_REACHED;
   
    p->data.textbuf_idx = 0;
    p->data.balisebuf_idx = 0;
    
    p->data.dans_script = false;
    
    // ignorer les commentaires
    if (parserRelCharAt(p,0) == '!' && parserRelCharAt(p,1) == '-' && parserRelCharAt(p,2) == '-')
    {
        ////printf("commentaire : %c%c%c\n", data[i], data[i+1], data[i+2]);
        parserAdvance(p, 3);
        while (!(parserRelCharAt(p,0) == '-' && parserRelCharAt(p,1) == '-' && parserRelCharAt(p,2) == '>'))
            parserAdvance(p, 1);
        parserAdvance(p,2);
        ////printf("%c%c%c\n", data[i-2], data[i-1], data[i]);
        return PARSER_CONTINUE;
    }

    p->data.contenu_lu = false;
    
    // lire le nom de la balise
    while (parserLastChar(p) != ' ' && parserLastChar(p) != '>')
    {
        p->data.balisebuf[p->data.balisebuf_idx++] = parserLastChar(p);
        parserAdvance(p, 1);
    }
    p->data.balisebuf[p->data.balisebuf_idx] = '\0';
     
    // on fait un push de la nouvelle balise (si elle n'est pas un script) 
    p->data.currentBalise = (ParserBalise){strdup(p->data.balisebuf), (ParserText){0}};
    
    p->data.dans_script = strcmp(p->data.balisebuf, "script") == 0;
    
    p->data.balise_void = (parserBaliseIsVoid(p->data.currentBalise.nom) == true);

    if (p->data.balise_void == false)
    {   LIST_PUSH(p->data.balisePile, p->data.currentBalise, ParserBalise);}
    else
    {/*printf("void: %s\n", p->data.balisebuf);*/ p->data.contenu_lu = false;}

    //printf("\nbalise : %s\n", p->data.balisebuf);
    
    //parserAdvance(p,1);
    //printf("%c\n", parserLastChar(p));
    if (parserLastChar(p) != '>')
    {
        //if (strcmp(p->data.balisebuf, "a") == 0)
            //printf("well well well\n");

        ////printf("espace dans balise\n");
        while (parserLastChar(p) != '>')
        {
            // si on ouvre une nouvelle balise sans fermer la derniere
            if (parserLastChar(p) == '<')
            {
                //printf("balise non fermee!\n");
                //parserBalisePileFree(&balisepile);
                return PARSER_ERROR_INVALID_FORMAT;
            }
            parserAdvance(p,1);
        }
    }
    
    if (parserLastChar(p) == '>')
        parserAdvance(p,1);

    return PARSER_FUNCTION_SUCCESS;
}

int parserParseBaliseFermante(Parser* p)
{    
    if (parserEnded(p) == PARSER_END_REACHED)
        return PARSER_END_REACHED;
    
    LIST_TAIL(p->data.balisePile, tail, ParserBalise);
    size_t tail_l = strlen(tail->nom);
    
    //printf("fermeture de la balise %s\n", tail.nom);
    
    // on compare la balise ouverte actuellement avec la cloture pour voir si elle a bien ete fermee
    //printf("Derniere balise : %s\n", tail.nom);
    parserAdvance(p,1);
    for (size_t j = 0; j < tail_l && (parserEnded(p) != PARSER_END_REACHED) && parserLastChar(p) != '>'; j += 1)
    {
        if (parserLastChar(p) != tail->nom[j])
        {
            //printf("bruh\n");
            return PARSER_ERROR_INVALID_FORMAT;
        }
        parserAdvance(p, 1);
    }

    
    // ici la balise est bien cloturee, donc on l'ajoute
    size_t textlen = (p->data.contenu_lu) ? strlen(p->data.textbuf) : 0;
    char* cnt = (p->data.contenu_lu) ? strdup(p->data.textbuf) : NULL;
    ParserText text = (ParserText){strdup(p->data.textbuf), textlen};
    
    //if (p->data.contenu_lu)
    printf("ajout de balise %s avec texte : %s\n", p->data.currentBalise.nom, p->data.textbuf);
    
    tail->contenu = text;
    LIST_POP(p->data.balisePile, last, ParserBalise); 
    
    LIST_PUSH(p->textList, text, ParserText);
    LIST_PUSH(p->baliseList, *tail, ParserBalise);

    p->data.contenu_lu = false;

    return PARSER_FUNCTION_SUCCESS;
}

int parserParseText(Parser* p)
{
    if (parserEnded(p) == PARSER_END_REACHED)
        return PARSER_END_REACHED;

    while (parserLastChar(p) != '<')
    {
        p->data.textbuf[p->data.textbuf_idx++] = parserLastChar(p);
        if (parserLastChar(p) != '\n' && parserLastChar(p) != '\t' && parserLastChar(p)  != ' ' && parserLastChar(p) != '<')
            p->data.contenu_lu = true;
        parserAdvance(p, 1);
        
        if (p->data.dans_script)
            p->data.contenu_lu = false;
        
        if (p->data.balise_void)
            p->data.contenu_lu = false;
        
        if (parserLastChar(p) == '<' && p->data.dans_script)
        {
            bool valid = false;
            while ((valid = (strncmp("</script>", p->data.contenu + parserGetPos(p), strlen("</script>"))) == 0) == false && parserEnded(p) != PARSER_END_REACHED)
            {
                ////printf("%c", parserLastChar(p));
                parserAdvance(p, 1);
                
            }
            ////printf("\n");

            if (parserEnded(p) == PARSER_END_REACHED && !valid)
            {
                //printf("olala\n");
                return PARSER_ERROR_INVALID_FORMAT;
            }
            if (valid)
                break;
        }
    }
    if (!p->data.contenu_lu)
        p->data.textbuf_idx = 0;
    p->data.textbuf[p->data.textbuf_idx] = '\0';
    return PARSER_FUNCTION_SUCCESS;
}

int parserParseData(Parser *p)
{
    if (!p)
        return PARSER_ERROR_INVALID_POINTER;

    if (parserEnded(p) == PARSER_END_REACHED)
        return PARSER_END_REACHED;
    
    //printf("la : %d : %lu\n", parserGetPos(p), p->data.len);
    int r = PARSER_FUNCTION_SUCCESS;
    

    while (parserLastChar(p) != '<' && (parserEnded(p) != PARSER_END_REACHED))
        parserAdvance(p, 1);
    //printf("\nparsing\n");

    bool balise_ouvrante = false;

    printBalisePile(p);
    if (parserLastChar(p) == '<')
    {
        r = parserAdvance(p,1);
        if (r == PARSER_END_REACHED)
            return PARSER_ERROR_INVALID_FORMAT;

        if (parserLastChar(p) == '/')
        {    r  = parserParseBaliseFermante(p);  }
        else
        {    r = parserParseBaliseOuvrante(p); balise_ouvrante = true;}

        if (r != PARSER_FUNCTION_SUCCESS)
            return r;
    }
    //parserAdvance(p,1);

    if (balise_ouvrante)
        r = parserParseText(p);

    if (r != PARSER_FUNCTION_SUCCESS)
        return r;

    //if (parserLastChar(p) == '<')
    //    parserAdvance(p, -1);

    return PARSER_FUNCTION_SUCCESS;
}

int parserCreate(Parser* p, const char* data)
{
    if (!data)
        return PARSER_ERROR_INVALID_POINTER;
    
    p->data.contenu = data;
    p->data.len = strlen(data);
    p->data.i = 0;
    p->data.textbuf_idx = 0;
    p->data.balisebuf_idx = 0;
    
    LIST_INIT(p->baliseList, ParserBaliseList, ParserBalise);
    if (!p->baliseList.contenu)
        return PARSER_ERROR_INVALID_POINTER;
    
    LIST_INIT(p->textList, ParserTextList, ParserText);
    if (!p->textList.contenu)
        return PARSER_ERROR_INVALID_POINTER;

    LIST_INIT(p->data.balisePile, ParserBalisePile, ParserBalise);
    if (!p->data.balisePile.contenu)
        return PARSER_ERROR_INVALID_POINTER;

    int res = 0;

    printf("Parser commence\n");
    while (parserEnded(p) != PARSER_END_REACHED)
    {
        res = parserParseData(p);
        
        if (res)
        {
            switch (res)
            {
                case PARSER_END_REACHED : printf("End reached\n"); break;
                case PARSER_ERROR_INVALID_ARGUMENT : printf("Invalid arg\n"); return res;
                case PARSER_ERROR_INVALID_FORMAT: printf("Erreur de syntaxe dans le fichier HTML\n"); return res;
                default: printf("Erreur inconnue : %d\n", res); break;
            }
        }

        ////printf("boucle\n");
    } 

    //parserBalisePileFree(&balisepile);
    size_t l = p->baliseList.size;

    printf("Size = %lu\n", l);
    //for (size_t i = 0; i < 20; i += 1)
    //{
    //    printf("\n-- Balise : %s\n", p->baliseList.contenu[i].nom); 
    //    if (p->baliseList.contenu[i].contenu.contenu)
    //        printf("   Contenu : %s\n", p->baliseList.contenu[i].contenu.contenu);
    //    else
    //        printf("   Pas de contenu\n");
    //}
    

    //printf("Parser succes\n");
    return PARSER_SUCCESS;
}
