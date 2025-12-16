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
    if (p->data.i >= p->data.len)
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

int parserParseData(Parser *p)
{
    if (!p)
        return PARSER_ERROR_INVALID_POINTER;

    if (parserEnded(p) == PARSER_END_REACHED)
        return PARSER_END_REACHED;
    
    bool contenu_lu = false;

    p->data.textbuf_idx = 0;
    p->data.balisebuf_idx = 0;

    size_t i = 0;
    int r = PARSER_FUNCTION_SUCCESS;
    
    char endbuf[100];
    size_t endbuf_idx = 0;

    ParserBalise balise = {};
    ParserText text = {};

    while (parserLastChar(p) != '<')
        parserAdvance(p, 1);
    printf("parsing\n"); 

    if (parserLastChar(p) == '<')
    {    
        parserAdvance(p, 1);
        
        // ignorer les commentaires
        if (parserRelCharAt(p,0) == '!' && parserRelCharAt(p,1) == '-' && parserRelCharAt(p,2) == '-')
        {
            //printf("commentaire : %c%c%c\n", data[i], data[i+1], data[i+2]);
            parserAdvance(p, 3);
            while (!(parserRelCharAt(p,0) == '-' && parserRelCharAt(p,1) == '-' && parserRelCharAt(p,2) == '>'))
                parserAdvance(p, 1);
            parserAdvance(p,2);
            //printf("%c%c%c\n", data[i-2], data[i-1], data[i]);
            return PARSER_CONTINUE;
        }

        // lire le nom de la balise
        while (parserLastChar(p) != ' ' && parserLastChar(p) != '>')
        {
            //printf("%c\n",parserLastChar(p));
            p->data.balisebuf[p->data.balisebuf_idx++] = parserLastChar(p);
            parserAdvance(p, 1);
        }
        //putchar('\n');
        p->data.balisebuf[p->data.balisebuf_idx] = '\0';
       
        // on fait un push de la nouvelle balise 
        balise = (ParserBalise){strdup(p->data.balisebuf), (ParserText){0}};
        LIST_PUSH(p->data.balisePile, balise, ParserBalise);

        endbuf[endbuf_idx++] = '<';
        endbuf[endbuf_idx++] = '/';
        endbuf[endbuf_idx] = '\0';
        strncat(endbuf, p->data.balisebuf, p->data.balisebuf_idx);
        endbuf_idx += p->data.balisebuf_idx;
        endbuf[endbuf_idx++] = '>';
        endbuf[endbuf_idx] = '\0';
        printf("fermeture = %s\n", endbuf);

        printf("balise : %s\n", p->data.balisebuf);
        if (parserLastChar(p) == ' ')
        {
            printf("espace dans balise\n");
            while (parserLastChar(p) != '>')
            {
                //putchar(parserLastChar(p));
                // si on ouvre une nouvelle balise sans fermer la derniere
                if (parserLastChar(p) == '<')
                {
                    printf("balise non fermee!\n");
                    //parserBalisePileFree(&balisepile);
                    return PARSER_ERROR_INVALID_FORMAT;
                }
                parserAdvance(p,1);
            }
            //putchar('\n');
        }
    }
    
    parserAdvance(p,1);

    // on cherche la balise fermante ou une sous-balise et on lit le contenu en mm temps s'il existe
    while (parserLastChar(p) != '<')
    {
            
        //printf("en train de lire %c\n", parserLastChar(p));
        p->data.textbuf[p->data.textbuf_idx++] = parserLastChar(p);
        //parserAdvance(p,1);
        
        if (parserLastChar(p) != '\n' && parserLastChar(p) != '\t' && parserLastChar(p)  != ' ' && parserLastChar(p) != '<')
            contenu_lu = true;
        parserAdvance(p, 1);
        
        if (parserLastChar(p) == '<')
        {
            if (strncmp(endbuf, p->data.contenu + parserGetPos(p), endbuf_idx) == 0)
            {
                break;
            }
            else
            {
                if (parserBaliseIsVoid(p->data.balisebuf))
                    break;

                while (parserLastChar(p) == '<' && strncmp(endbuf, p->data.contenu + parserGetPos(p), endbuf_idx) != 0)
                {
                    //printf("hi\n");
                    p->data.textbuf[p->data.textbuf_idx++] = parserLastChar(p);
                    parserAdvance(p,1);
                }
            }
        }
    }
    p->data.textbuf[p->data.textbuf_idx] = '\0';

    if (parserLastChar(p) == '<')
    {
        parserAdvance(p, 1);
        if (parserLastChar(p) == '/') 
        {
            printf("fermeture de la balise %s\n", p->data.balisebuf);
            // on compare la balise ouverte actuellement avec la cloture pour voir si elle a bien ete fermee
            parserAdvance(p,1);

            for (size_t j = 0; j < p->data.balisebuf_idx && (parserEnded(p) != PARSER_END_REACHED) && parserLastChar(p) != '>'; j += 1)
            {
                if (parserLastChar(p) != p->data.balisebuf[j])
                {
                    printf("yo balise %s\n", p->data.balisebuf);
                    //parserBalisePileFree(&balisepile);
                    return PARSER_ERROR_INVALID_FORMAT;
                }
                parserAdvance(p, 1);
            }

            // ici la balise est bien cloturee, donc on l'ajoute
            printf("ajout de balise avec texte : %s\n", p->data.balisebuf);
            
            size_t textlen = strlen(p->data.textbuf);
            
            text = (ParserText){strdup(p->data.textbuf), textlen};
            //ParserBalise b = {strdup(p->data.balisebuf), t, NULL};
            
            LIST_POP(p->data.balisePile, last, ParserBalise);
            last.contenu = text;

            LIST_PUSH(p->textList, text, ParserText);
            LIST_PUSH(p->baliseList, last, ParserBalise);
        }
        else 
        {
            // si on ouvre une nouvelle balise alors qu'on a du contenu texte on aborte
            if (contenu_lu)
            {
                //parserBalisePileFree(&balisepile);

                printf("yo balise %s\n", p->data.balisebuf);
                return PARSER_ERROR_INVALID_FORMAT;
            }
             
            if (!parserBaliseIsVoid(p->data.balisebuf))
                printf("balise %s ne se ferme pas\n\n", p->data.balisebuf);
                //parserBalisePileAdd(&balisepile, balisebuf); 
            parserAdvance(p, -1);
        }
    }
      
    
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
                case PARSER_END_NOT_REACHED : printf("End not reached\n"); break;
                case PARSER_ERROR_INVALID_ARGUMENT : printf("Invalid arg\n"); break;
                case PARSER_FUNCTION_SUCCESS : printf("Function success\n");break;
                case PARSER_SUCCESS : printf("wtf\n"); break;
                case PARSER_ERROR_INVALID_FORMAT: printf("Erreur de syntaxe dans le fichier HTML\n"); break;
                default:
                    printf("Erreur inconnue : %d\n", res);
            }
            return res;
        }

        printf("boucle\n");
    } 

    //parserBalisePileFree(&balisepile);
    
    printf("Parser succes\n");
    return PARSER_SUCCESS;
}


//int parserCreateOld(Parser* p, const char* data)
//{
//
//    if (!data)
//        return PARSER_ERROR_INVALID_POINTER;
//    
//    p->data = data;
//    size_t l = strlen(data);
//    size_t i = 0;
//
//    char textbuf[3000];
//    char balisebuf[3000];
//
//    size_t textbuf_idx = 0;
//    size_t balisebuf_idx = 0;
//    
//    if (!parserBaliseListCreate(p))
//        return 0;
//
//    if (!parserTextListCreate(p))
//        return 0;
//
//    ParserBalisePile balisepile;
//    if (!parserBalisePileCreate(&balisepile))
//        return 0;
//
//
//    bool contenu_lu = false;
//    
//    printf("Parser commence\n");
//    while (parserEnded(p) != PARSER_END_REACHED)
//    {
//        textbuf_idx = 0;
//        balisebuf_idx = 0;
//
//        while (data[i] != '<' && i < l)
//            i += 1;
//        
//        if (data[i] == '<')
//        {    
//            i += 1;
//            
//            // ignorer les commentaires
//            if (data[i] == '!' && (data[i+1] == '-' && data[i+2] == '-'))
//            {
//                //printf("commentaire : %c%c%c\n", data[i], data[i+1], data[i+2]);
//                i += 3;
//                while (i < l && !(data[i] == '-' && data[i+1] == '-' && data[i+2] == '>'))
//                    i += 1;
//                i += 2;
//                //printf("%c%c%c\n", data[i-2], data[i-1], data[i]);
//                continue;
//            }
//
//            // lire le nom de la balise
//            while (i < l && data[i] != ' ' && data[i] != '>')
//                balisebuf[balisebuf_idx++] = data[i++];
//            balisebuf[balisebuf_idx] = '\0';
//            
//            printf("balise : %s\n", balisebuf);
//            if (i < l && data[i] == ' ')
//            {
//                while (i < l && data[i] != '>')
//                {
//                    // si on ouvre une nouvelle balise sans fermer la derniere
//                    if (data[i] == '<')
//                    {
//                        printf("balise non fermee!\n");
//                        parserBalisePileFree(&balisepile);
//                        return 0;
//                    }
//                    i+=1;
//                }
//            }
//        }
//        
//        i += 1;
//        // on cherche la balise fermante ou une sous-balise et on lit le contenu en mm temps s'il existe
//        while (i < l && data[i] != '<')
//        {
//            //printf("en train de lire %c\n", data[i]);
//            textbuf[textbuf_idx++] = data[i];
//            
//            if (data[i] != '\n' && data[i] != '\t' && data[i] != ' ' && data[i] != '<')
//                contenu_lu = true;
//            i += 1;
//        }
//        textbuf[textbuf_idx] = '\0';
//
//        if (data[i] == '<')
//        {
//            if (data[++i] == '/') 
//            {
//                printf("fermeture de la balise %s\n", balisebuf);
//                // on compare la balise ouverte actuellement avec la cloture pour voir si elle a bien ete fermee
//                i += 1;
//
//                for (size_t j = 0; j < balisebuf_idx && i < l && data[i] != '>'; j += 1, i += 1)
//                {
//                    if (data[i] != balisebuf[j])
//                    {
//                        parserBalisePileFree(&balisepile);
//                        return 0;
//                    }
//                }
//
//                // ici la balise est bien cloturee, donc on l'ajoute
//                printf("ajout de balise avec texte : %s\n", balisebuf);
//                parserAddText(p, textbuf);
//                parserAddBalise(p, balisebuf, p->textList.texts[p->textList.size - 1]); 
//            }
//            else 
//            {
//                // si on ouvre une nouvelle balise alors qu'on a du contenu texte on aborte
//                if (contenu_lu)
//                {
//                    parserBalisePileFree(&balisepile);
//                    return 0;
//                }
//                 
//                if (!parserBaliseIsVoid(balisebuf))
//                    parserBalisePileAdd(&balisepile, balisebuf); 
//                    //printf("balise %s ne se ferme pas\n\n", balisebuf);
//                i -= 1;
//            }
//        }
//        
//    }
//
//    parserBalisePileFree(&balisepile);
//    
//    printf("Parser succes\n");
//    return PARSER_SUCCESS;
//}
