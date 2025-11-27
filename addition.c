/*******************************************************************************************************************************************************************
*Title            : Addition
*Description      : This function performs addition of two given large numbers and stores the result in the resultant double linked list.
*Prototype        : int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,
*                                Dlist **headR, Dlist **tailR, int show_result);
*Input Parameters : head1       - Pointer to the first node of the first double linked list.
*                  : tail1       - Pointer to the last node of the first double linked list.
*                  : head2       - Pointer to the first node of the second double linked list.
*                  : tail2       - Pointer to the last node of the second double linked list.
*                  : headR       - Pointer to the first node of the resultant double linked list.
*                  : tailR       - Pointer to the last node of the resultant double linked list.
*                  : show_result - Flag to control whether to print the result (1 = print, 0 = silent)
*Output           : Status (SUCCESS / FAILURE)
*Notes            : The function adds two large numbers represented as doubly linked lists by traversing from the least significant digit to the most significant digit,
*                   handling carry values, and storing the sum in the resultant list.
*******************************************************************************************************************************************************************/
#include "apc.h"

int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR,
            int show_result)
{
    int carry = 0, sum;                          // Variables to hold carry and sum for each digit
    Dlist *temp1 = *tail1;                       // Start from the least significant digit of first number
    Dlist *temp2 = *tail2;                       // Start from the least significant digit of second number

    /* If both inputs are NULL, result is zero */
    if (temp1 == NULL && temp2 == NULL)
    {
        insert_at_first(headR, tailR, 0);
        if (show_result)
        {
            printf("\nSum : \n");
            print_list(*headR, 1);
        }
        return SUCCESS;
    }

    /* Loop until both lists and carry are processed */
    while (temp1 != NULL || temp2 != NULL || carry != 0)
    {
        int val1 = (temp1) ? temp1->data : 0;    // Get current digit from first number (0 if NULL)
        int val2 = (temp2) ? temp2->data : 0;    // Get current digit from second number (0 if NULL)

        sum = val1 + val2 + carry;               // Add both digits and carry
        carry = sum / 10;                        // Extract carry for next iteration
        sum = sum % 10;                          // Extract single digit to store in result

        insert_at_first(headR, tailR, sum);      // Insert the result digit at the beginning of result list

        if (temp1)                               // Move to previous digit in first number
            temp1 = temp1->prev;
        if (temp2)                               // Move to previous digit in second number
            temp2 = temp2->prev;
    }

    /* Remove leading zeros if any */
    delete_zeroes_present_at_first(headR);

    /* Display the result only if show_result is enabled */
    if (show_result)
    {
        printf("\nSum : \n");
        print_list(*headR, 1);                   // Print result with positive sign
    }

    return SUCCESS;                              // Return status on successful addition
}
