#ifndef TYPES_H
#define TYPES_H

// macro pour creer des listes
#define LIST(name, type, attribs) struct name { type* contenu; size_t capacity; size_t size; attribs;};

#define LIST_CREATE(varname, listname, type)\
            struct listname varname = {0};\
            varname.capacity = 20;\
            varname.contenu = (type*)calloc(20,sizeof(type))\

#define LIST_INIT(varname, listname, type)\
            varname = (listname){0};\
            varname.capacity = 20;\
            varname.contenu = (type*)calloc(20,sizeof(type))\

#define LIST_PUSH(listname, e, type)\
            if (listname.size >= listname.capacity)\
            {\
                listname.capacity*=2;\
                listname.contenu = (type*)realloc(listname.contenu, listname.capacity*sizeof(type));\
            }\
            listname.contenu[listname.size++] = e

#define LIST_POP(listname, e, type)\
            if (listname.size >= listname.capacity)\
            {\
                listname.capacity*=2;\
                listname.contenu = (type*)realloc(listname.contenu, listname.capacity*sizeof(type));\
            }\
            type* e = &(listname.contenu[--listname.size])

#define LIST_TAIL(listname, e, type)\
            type* e = &(listname.contenu[listname.size - 1])

#define LIST_HEAD(listname, e, type)\
            type* e = &(listname.contenu[0])

// Définitions pour le parser
typedef enum ParserBaliseCloseType
{
    PARSER_BALISE_CLOSE_TYPE_VOID,
    PARSER_BALISE_CLOSE_TYPE_CLOSES
} ParserBaliseCloseType;

typedef enum ParserBaliseInlineType
{
    PARSER_BALISE_INLINE_TYPE_BLOCK,
    PARSER_BALISE_INLINE_TYPE_INLINE
} ParserBaliseInlineType;

typedef struct ParserText ParserText;

typedef struct ParserBaliseInfo ParserBaliseInfo;
typedef struct ParserBalise ParserBalise;

typedef struct ParserTextList ParserTextList;
typedef struct ParserBaliseList ParserBaliseList;

typedef struct Parser Parser;

// Definitions pour la tokenization
typedef struct TokenList TokenList;

#endif
