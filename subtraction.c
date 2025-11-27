/*******************************************************************************************************************************************************************
*Title            : Subtraction
*Description      : This function performs subtraction of two given large numbers and stores the result in the resultant doubly linked list.
*Prototype        : int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,
*                                   Dlist **headR, Dlist **tailR, int show_result);
*Input Parameters : head1        - Pointer to the first node of the first doubly linked list (minuend)
*                  : tail1        - Pointer to the last node of the first doubly linked list
*                  : head2        - Pointer to the first node of the second doubly linked list (subtrahend)
*                  : tail2        - Pointer to the last node of the second doubly linked list
*                  : headR        - Pointer to the first node of the resultant doubly linked list
*                  : tailR        - Pointer to the last node of the resultant doubly linked list
*                  : show_result  - Flag to control whether to print the result (1 = print, 0 = silent)
*Output           : Status (SUCCESS / FAILURE)
*Notes            : The function subtracts two large numbers represented as doubly linked lists by traversing from the least significant digit to the most significant digit,
*                   handling borrow operations when necessary, and storing the difference in the resultant list.
*                   The function ensures correct sign handling when the second number is greater than the first.
*******************************************************************************************************************************************************************/
#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR,
                int show_result)
{
    int borrow = 0, diff;
    int sign = 1;                                    // Default positive result

    // Step 1: Determine which number is larger
    Dlist *t1 = *head1, *t2 = *head2;
    int len1 = 0, len2 = 0;

    // Count digits of both numbers
    while (t1)
    {
        len1++;
        t1 = t1->next;
    }
    while (t2)
    {
        len2++;
        t2 = t2->next;
    }

    Dlist *bigTail = NULL, *smallTail = NULL;

    if (len1 > len2)                                // First number larger
    {
        bigTail = *tail1;
        smallTail = *tail2;
    }
    else if (len1 < len2)                           // Second number larger
    {
        bigTail = *tail2;
        smallTail = *tail1;
        sign = -1;                                  // Result negative
    }
    else                                             // Equal length — compare digits
    {
        Dlist *c1 = *head1, *c2 = *head2;
        while (c1 && c2 && c1->data == c2->data)
        {
            c1 = c1->next;
            c2 = c2->next;
        }

        if (c1 && c2 && c1->data < c2->data)
        {
            bigTail = *tail2;
            smallTail = *tail1;
            sign = -1;
        }
        else
        {
            bigTail = *tail1;
            smallTail = *tail2;
        }
    }

    // Step 2: Perform subtraction
    Dlist *temp1 = bigTail;
    Dlist *temp2 = smallTail;

    while (temp1 || temp2)
    {
        int val1 = (temp1) ? temp1->data : 0;
        int val2 = (temp2) ? temp2->data : 0;

        val1 -= borrow;

        if (val1 < val2)
        {
            val1 += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        diff = val1 - val2;
        insert_at_first(headR, tailR, diff);

        if (temp1) temp1 = temp1->prev;
        if (temp2) temp2 = temp2->prev;
    }

    // Step 3: Remove leading zeros
    delete_zeroes_present_at_first(headR);

    // Step 4: Print result only if show_result is enabled
    if (show_result)
    {
        printf("\nDifference : \n");
        print_list(*headR, sign);
    }

    return SUCCESS;
}
