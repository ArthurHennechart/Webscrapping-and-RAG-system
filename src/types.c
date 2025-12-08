#include "../include/types.h"

#define DEFAULT_CAPACITY 20

static int list_init(void* list)
{
    if (!list)
        return 0;

    list->capacity = DEFAULT_CAPACITY;
    list->size = 0;
    return 1;
}
