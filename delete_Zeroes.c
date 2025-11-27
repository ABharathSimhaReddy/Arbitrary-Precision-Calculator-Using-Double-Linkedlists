/*******************************************************************************************************************************************************************
*Title            : delete_zeroes_present_at_first
*Description      : Removes all leading zeroes from the resultant doubly linked list.
*Prototype        : void delete_zeroes_present_at_first(Dlist **headR);
*Input Parameters : headR - Pointer to the head pointer of the resultant doubly linked list.
*Output           : None
*Notes            : This function ensures that no unnecessary leading zeroes remain at the beginning of the list,
*                   except when the number itself is zero (e.g., "00045" → "45", "0000" → "0").
*******************************************************************************************************************************************************************/
#include "apc.h"

void delete_zeroes_present_at_first(Dlist **headR)
{
    // If list is empty, nothing to do
    if (*headR == NULL)
        return;

    Dlist *temp = *headR;

    // Traverse and remove all leading zeroes (except last remaining node)
    while (temp && temp->data == 0 && temp->next != NULL)
    {
        Dlist *del = temp;
        temp = temp->next;
        temp->prev = NULL;
        free(del);
    }

    // Update head pointer after deletion
    *headR = temp;
}
