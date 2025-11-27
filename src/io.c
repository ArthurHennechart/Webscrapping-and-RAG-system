#include "../include/io.h"

char* ioOuvrirFicher(const char *src, ioModeFichier mode)
{
    FILE* f=NULL;
    char* str = NULL;
    switch(mode)
    {
        case ioModeWrite:
            f=fopen(src,"w");
        case ioModeRead:
            f=fopen(src,"r");
        case ioModeReadWrite:
            f=fopen(src,"rw");
        case ioModeAppend:
            f=fopen(src,"a");
    }

    if (!f)
        return NULL;

    size_t sz;
    fseek(f, 0L, SEEK_END);
    sz = ftell(f);
    fseek(f, 0L, SEEK_SET);

    str=(char*)malloc((sz + 1)*sizeof(char));

    if (!str)
        return NULL;

    fread(str, 1, 10, f);
    str[sz] = '\0';
    printf("len = %lu et strlen = %lu et contenu de str : %s\n ", sz, strlen(str), str);
    fclose(f);

    return str;
}