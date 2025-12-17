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

// fonctions privees pour manipulation de listes
//static int list_init(void* list);
//static int list_add(void* list, size_t i ,void* el);
//static int list_push(void* list, void* el);

// Définitions pour le parser
//LIST(ParserText, char*);
typedef struct ParserText ParserText;
typedef struct ParserBalise ParserBalise;

//LIST(ParserTextList, ParserText, size_t totalTextLen;);
//LIST(ParserBaliseList, ParserBalisei,);
typedef struct ParserTextList ParserTextList;
typedef struct ParserBaliseList ParserBaliseList;

typedef struct Parser Parser;

#endif
