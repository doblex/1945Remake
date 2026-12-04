#include "structs\list.h"
#include <stdio.h>
#include <stdlib.h>

void list_init(list_t* l)
{
    l->head = NULL;
    l->tail = NULL;
}

void list_add(list_t* l, void* item)
{
    list_node_t* node = malloc(sizeof(list_node_t));
    node->value = item;
    node->next = NULL;
    node->prec = l->tail;

    if(list_is_empty(l))
    {
        l->head = node;
        l->tail = node;
    }
    else
    {
        l->tail->next = node;
        l->tail = node;
    }
}

void list_remove(list_t* l, list_node_t* node)
{
    if (node == NULL)
        return;

    if (node->prec != NULL)
        node->prec->next = node->next;
    else
        l->head = node->next;

    if (node->next != NULL)
        node->next->prec = node->prec;
    else
        l->tail = node->prec;

    free(node);
}
bool list_is_empty(list_t* l)
{
    return l->head == NULL;
}

void list_destroy(list_t* l)
{
    list_node_t* current = l->head;

    while(current)
    {
        list_node_t* next = current->next;

        current->value = NULL;
        current->next = NULL;
        current->prec = NULL;

        free(current);

        current = next;
    }

    l->head = NULL;
    l->tail = NULL;
}

size_t list_size(list_t* l)
{
    size_t counter = 0;
    list_node_t* current = l->head;

    while(current)
    {
        counter++;
        current = current->next;
    }

    return counter;
}

void* list_item_at(list_t* l, size_t index)
{
    size_t counter = 0;
    list_node_t* current = l->head;

    while(current)
    {   
        if(counter == index)
        {
            return current->value;
        }
        
        counter++;
        current = current->next;
    }

    return NULL;
}

bool list_contains(list_t* l, void* data, int (*comparator)(void*, void*))
{
    list_node_t* current = l->head;

    while(current)
    {   
        if(comparator(data, current->value) == 0)
        {
            return true;
        }
        
        current = current->next;
    }

    return false;
}

void list_push(list_t* l, void* item)
{
    //create the node
    list_node_t* node = malloc(sizeof(list_node_t));
    node->value = item;
    node->next = l->head;
    node->prec = NULL;

    //adding previous element
    l->head->prec = node;

    //changing head
    l->head = node;
}

void* list_pop(list_t* l)
{
    void* item = l->tail->value;
    
    list_node_t* node = l->tail;
    l->tail = node->prec;

    node->value = NULL;
    node->next = NULL;
    node->prec = NULL;

    free(node);
    
    return item;
}