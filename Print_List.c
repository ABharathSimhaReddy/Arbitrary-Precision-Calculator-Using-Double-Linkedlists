/***************************************************************************************************
* Description     : Function to print the elements of a doubly linked list.
*                   This function displays the list in the format:
*                   head->data1->data2->...->tail
*                   It also handles negative numbers using the 'sign' parameter.
*
* Function Name   : print_list
*
* Parameters      :
*   Dlist *head   - Pointer to the head of the doubly linked list.
*   int sign      - Indicates the sign of the number (1 for positive, -1 for negative).
*
* Return          : void
*
* Example Usage   :
*   print_list(headR, 1);
*   print_list(headR, -1);
*
***************************************************************************************************/
#include "apc.h"

/* Function to print the doubly linked list */
void print_list(Dlist *head, int sign)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    Dlist *temp = head;
    printf("head->");

    // Print sign if number is negative
    if (sign == -1)
        printf("-");

    // Print all digits in linked list format
    while (temp)
    {
        printf("%d", temp->data);
        if (temp->next)
            printf("<->");   // double arrow for doubly linked representation
        temp = temp->next;
    }

    printf("->tail\n");
}
