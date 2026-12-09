#ifndef LIST_H
#define LIST_H

#include <stdbool.h>

typedef struct list_node
{
    void* value;
    struct list_node* next;
    struct list_node* prec;
} list_node_t;

typedef struct list
{
    list_node_t* head;
    list_node_t* tail;
    size_t size;

} list_t;

void list_init(list_t* l);

void list_add(list_t* l, void* item);

void list_remove(list_t* l, list_node_t* node);

void list_remove_item(list_t* l, void* item, bool (*equals)(void*, void*));

bool list_is_empty(list_t* l);

void list_destroy(list_t* l);

size_t list_size(list_t* l);

void* list_item_at(list_t* l, size_t index);

bool list_contains(list_t* l, void* data, int (*comparator)(void*, void*));

void list_push(list_t* l, void* item);

void* list_pop(list_t* l);

#endif // LIST_H