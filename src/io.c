#include "../include/io.h"
#include "../include/parser.h"

char* ioOuvrirFichier(const char *src, ioModeFichier mode)
{
    FILE* f = NULL;
    switch(mode)
    {
        case ioModeWrite: 
            f = fopen(src, "w"); 
            break;
        case ioModeRead: 
            f = fopen(src, "r"); 
            break;
        case ioModeReadWrite: 
            f = fopen(src, "r+"); 
            break;
        case ioModeAppend: 
            f = fopen(src, "a"); 
            break;
    }

    if (!f)
        return NULL;

    fseek(f, 0L, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0L, SEEK_SET);

    char* str = malloc(sz + 1);
    if (!str)
    {
        fclose(f);
        return NULL;
    }

    size_t read = fread(str, 1, sz, f);  
    str[read] = '\0';                    

    fclose(f);
    return str;
}


int ioEcrireFichier(const char *src, const char* contenu)
{
    //0 en cas d'erreur, 1 sinon
    FILE* f = fopen(src, "w");
    if (!f)
        return 0;

    size_t len = strlen(contenu);
    size_t w = fwrite(contenu, 1, len, f);
    fclose(f);

    if (w != len)
        return 0;

    return 1;
}


int ioEcrireParser(const char *src, Parser p)
{
    if (!p.textList.contenu)
        return 0;

    size_t sz = p.textList.totalTextLen;
    size_t nb = p.textList.size;

    char *buffer = (char*)calloc(sz + 1 + nb, sizeof(char));
    if (!buffer)
        return 0;

    size_t cur_size = 0;

    for (size_t i = 0; i < nb; i++) {
        if (!p.textList.contenu[i].contenu) continue;

        memcpy(buffer + cur_size, p.textList.contenu[i].contenu, p.textList.contenu[i].size);
        cur_size += p.textList.contenu[i].size;

        if (buffer[cur_size - 1] != '\n') {
            buffer[cur_size] = '\n';
            cur_size++;
        }
    }
    buffer[cur_size] = '\0';

    int r = ioEcrireFichier(src, buffer);
    free(buffer);
    return r;
}

int ioEcrirePageSimplifiee(const char* src, Parser p)
{
    if (!p.textList.contenu)
        return 0;

    size_t sz = p.textList.totalTextLen;
    size_t nb = p.baliseList.size;

    size_t cap = sz + 1 + nb;
    char *buffer = (char*)calloc(cap, sizeof(char));
    if (!buffer)
        return 0;

    size_t cur_size = 0;

    for (size_t i = 0; i < nb; i++) {
        if (!p.baliseList.contenu[i].contenu.contenu) continue;


        if (cur_size >= cap)
        {
            cap *= 2;
            buffer = (char*)realloc(buffer, cap*sizeof(char*));
        }
        
        int l = strlen(p.baliseList.contenu[i].nom);

        strcat(buffer, "<");
        strcat(buffer, p.baliseList.contenu[i].nom);
        strcat(buffer, ">");
        cur_size = cur_size + 2 + l;

        char* cont = p.baliseList.contenu[i].contenu.contenu;
        size_t tsz = p.baliseList.contenu[i].contenu.size;

        if (cur_size + tsz >= cap)
        {
            cap *= 2;
            buffer = (char*)realloc(buffer, cap*sizeof(char*));
        }

        //printf("%s\n", cont);

        memcpy(buffer + cur_size, cont, tsz);
        cur_size += tsz;

        if (buffer[cur_size - 1] != '\n') {
            buffer[cur_size] = '\n';
            cur_size++;
        }
        
        if (cur_size >= cap)
        {
            cap *= 2;
            buffer = (char*)realloc(buffer, cap*sizeof(char*));
        }

        strcat(buffer, "</");
        strcat(buffer, p.baliseList.contenu[i].nom);
        strcat(buffer,">\n");
        cur_size = cur_size + 4 + l;
    }
    buffer[cur_size] = '\0';

    int r = ioEcrireFichier(src, buffer);
    free(buffer);
    return r;
}

int ioEcrireCSV(const char *src, Parser p)
{
    if (!src || !p.textList.contenu)
        return 0;
    
    FILE* f = fopen(src, "w");
    if (!f)
        return 0;
    
    size_t nb = p.textList.size;

    for (size_t i=0; i<nb; i++)
    {
        const char *txt= p.textList.contenu[i].contenu;
        size_t sz= p.textList.contenu[i].size;

        if (!txt)
        {
            fprintf(f, "%zu,0,\n", i);
            continue;
        }
        char *safe=malloc((sz + 1) * sizeof(char));
        if (!safe)
        {
            fclose(f);
            return 0;
        }

        for (size_t j=0; j<sz; j++)
        {
            if (txt[j]==';' || txt[j] == '\n')
            {
                safe[j]=',';
            }
            else
            {
                safe[j]=txt[j];
            }
        }
        safe[sz]='\0';
        
        fprintf(f, "%zu,%zu,%s\n", i, sz, safe);
        free(safe);
    }
    fclose(f);
    return 1;
}

    
int ioConcatText(const char *src, Parser p)
{
    size_t sz = p.textList.totalTextLen;
    size_t nb = p.textList.size;

    char *buffer = malloc(sz+nb+1);
    if (!buffer)
        return 0;
    
    size_t cur_size =0;

    for (size_t i=0; i<nb; i++)
    {
        if (!p.textList.contenu[i].contenu)
            continue;
        
        memcpy(buffer +  cur_size, p.textList.contenu[i].contenu, p.textList.contenu[i].size);
        cur_size += p.textList.contenu[i].size;
        
        if (buffer[cur_size]-1 != '\n')
        {
            buffer[cur_size]='\n';
            cur_size++;
        }
    }
    buffer[cur_size]='\0';

    int r = ioEcrireFichier(src, buffer);

    free(buffer);
    return r;
}

int ioExportSimplifiedHTML(Parser p, const char *output) {
    FILE *f = fopen(output, "w");
    if (!f) return 0;

    fprintf(f, "<html><body>\n");
    for (size_t i = 0; i < p.textList.size; i++) {
        if (p.textList.contenu[i].contenu) {
            fprintf(f, "<p>%s</p>\n", p.textList.contenu[i].contenu);
        }
    }
    fprintf(f, "</body></html>\n");

    fclose(f);
    return 1;
}
