#include "../include/io.h"

char* ioOuvrirFicher(const char *src, ioModeFichier mode)
{
    FILE* f=NULL;
    char* str = NULL;
    switch(mode)
    {
        case ioModeWrite:
            f=fopen(src,"w");
            break;
        case ioModeRead:
            f=fopen(src,"r");
            break;
        case ioModeReadWrite:
            f=fopen(src,"r+");
            break;
        case ioModeAppend:
            f=fopen(src,"a");
            break;
    }

    if (!f)
        return NULL;

    int sz = 0;
    fseek(f, 0L, SEEK_END);
    sz = ftell(f);
    fseek(f, 0L, SEEK_SET);

    str=(char*)malloc((sz + 1)*sizeof(char));

    if (!str)
    {
        fclose(f);
        return NULL;
    }
        

    int r = fread(str, 1, sz, f);
    //printf("%d\n", r);
    str[sz] = '\0';
    //printf("len = %d et strlen = %lu et contenu de str : %s\n ", sz, strlen(str), str);
    fclose(f);

    return str;
}

int ioEcrireFicher(const char *src, const char* contenu)
{
    //0 en cas d'erreur, 1 sinon
    FILE* f = fopen(src, "w");
    if (!f)
        return 0;

    int len = strlen(contenu);
    int w = fwrite(contenu, 1, len, f);
    fclose(f);

    if (w != len)
        return 0;

    return 1;
}

