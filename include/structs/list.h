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

/// @brief Init the list
/// @param l list to init
void list_init(list_t* l);

/// @brief Add an element to the list
/// @param l list to add an element to
/// @param item item to add
void list_add(list_t* l, void* item);

/// @brief remove a node from a list
/// @param l the list from which to remove the node
/// @param node the node to remove
void list_remove(list_t* l, list_node_t* node);

/// @brief remove an item from the list
/// @param l the list from which to remove the item
/// @param item the item to remove
/// @param equals a function to compare the items
void list_remove_item(list_t* l, void* item, bool (*equals)(void*, void*));

/// @brief check for list emptiness
/// @param l the list to check
/// @return return true if empty, false otherwise
bool list_is_empty(list_t* l);

/// @brief destroy and free the list elemets
/// @param l the list to destroy
void list_destroy(list_t* l);

/// @brief get the size of a list
/// @param l the list to get the size
/// @return return the size of the list
size_t list_size(list_t* l);

/// @brief get the item at index
/// @param l the list where to get the item
/// @param index index to get
/// @return return the item if index exist, NULL otherwise
void* list_item_at(list_t* l, size_t index);

/// @brief check if the list contains a value
/// @param l the list to check
/// @param data data to compare
/// @param comparator function to compare the elements
/// @return return true if found, false otherwise
bool list_contains(list_t* l, void* data, int (*comparator)(void*, void*));

/// @brief push an item in the list
/// @param l the list to push the item into
/// @param item item to push
void list_push(list_t* l, void* item);

/// @brief pop an item in the list
/// @param l the list to pop the item
/// @return return the item, NULL if empty
void* list_pop(list_t* l);

#endif // LIST_H