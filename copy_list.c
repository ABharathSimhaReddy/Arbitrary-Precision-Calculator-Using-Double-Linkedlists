#include "apc.h"

/* Function to copy one doubly linked list into another */
int copy_list(Dlist **src_head, Dlist **src_tail,
              Dlist **dest_head, Dlist **dest_tail)
{
    // Initialize destination list as empty
    *dest_head = *dest_tail = NULL;

    // Start from the head of the source list
    Dlist *temp = *src_head;

    // Traverse source list and copy each node
    while (temp != NULL)
    {
        insert_at_last(dest_head, dest_tail, temp->data); // Insert data into destination list
        temp = temp->next; // Move to next node
    }

    // Return success status
    return SUCCESS;
}
