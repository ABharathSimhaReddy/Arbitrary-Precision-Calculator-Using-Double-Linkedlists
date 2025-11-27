#include "apc.h"

/************************************************************************************************************
 * FUNCTION NAME : free_list
 *
 * DESCRIPTION   :
 *   This function frees all dynamically allocated nodes in a doubly linked list.
 *   It ensures that all memory used by the list is released properly to avoid memory leaks.
 *
 * PARAMETERS    :
 *   @head  - Pointer to the head pointer of the list
 *   @tail  - Pointer to the tail pointer of the list
 *
 * RETURN VALUE  :
 *   This function does not return any value.
 *
 * EXAMPLE :
 *   free_list(&head, &tail);
 *
 ************************************************************************************************************/
void free_list(Dlist **head, Dlist **tail)
{
    Dlist *temp = *head;
    Dlist *next;

    // Traverse the list and free each node
    while (temp != NULL)
    {
        next = temp->next;  // Store pointer to next node
        free(temp);         // Free current node
        temp = next;        // Move to next node
    }

    // Reset both head and tail after deletion
    *head = NULL;
    *tail = NULL;
}
