/*******************************************************************************************************************************************************************
*Title            : insert_at_first
*Description      : Inserts a new node with the given data at the beginning of a doubly linked list.
*Prototype        : int insert_at_first(Dlist **head, Dlist **tail, int data);
*Input Parameters : head : Pointer to the head pointer of the doubly linked list.
*                  : tail : Pointer to the tail pointer of the doubly linked list.
*                  : data : Integer data to be inserted in the new node.
*Output           : Status (SUCCESS / FAILURE)
*Notes            : If the list is empty, the new node becomes both head and tail.
*                   Otherwise, it is inserted at the beginning and head pointer is updated.
*******************************************************************************************************************************************************************/
#include "apc.h"

int insert_at_first(Dlist **head, Dlist **tail, int data)
{
    // Allocate memory for new node
    Dlist *newnode = malloc(sizeof(Dlist));
    if (!newnode)
        return FAILURE;  // Memory allocation failed

    // Initialize new node
    newnode->data = data;
    newnode->prev = NULL;
    newnode->next = *head;

    // If list is not empty, link old head to new node
    if (*head != NULL)
        (*head)->prev = newnode;
    else
        *tail = newnode; // If list was empty, tail = new node

    // Update head pointer
    *head = newnode;

    return SUCCESS;
}
