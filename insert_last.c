/*******************************************************************************************************************************************************************
*Title            : insert_at_last
*Description      : Inserts a new node with the given data at the end of a doubly linked list.
*Prototype        : int insert_at_last(Dlist **head, Dlist **tail, int data);
*Input Parameters : head : Pointer to the head pointer of the doubly linked list.
*                  : tail : Pointer to the tail pointer of the doubly linked list.
*                  : data : Integer data to be inserted in the new node.
*Output           : Status (SUCCESS / FAILURE)
*Notes            : If the list is empty, the new node becomes both head and tail. 
*                   Otherwise, it appends the node to the end and updates the tail pointer.
*******************************************************************************************************************************************************************/
#include "apc.h"

int insert_at_last(Dlist **head, Dlist **tail, int data)
{
    // Allocate memory for a new node
    Dlist *newnode = malloc(sizeof(Dlist));
    if (!newnode)
        return FAILURE; // Memory allocation failed

    // Initialize new node
    newnode->data = data;
    newnode->next = NULL;
    newnode->prev = NULL;

    // Case 1: Empty list -> new node becomes head and tail
    if (*head == NULL)
    {
        *head = *tail = newnode;
        return SUCCESS;
    }

    // Case 2: Non-empty list -> attach at the end
    (*tail)->next = newnode;
    newnode->prev = *tail;
    *tail = newnode;

    return SUCCESS;
}
