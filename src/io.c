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
    fseek(fp, 0L, SEEK_END);
    sz = ftell(fp);
    fseek(f, 0L, SEEK_SET);
    str=malloc(sz);
    if (!str)
        return NULL;
    fread(str, sz, sz, f);

    fclose(f);

    return str;
}