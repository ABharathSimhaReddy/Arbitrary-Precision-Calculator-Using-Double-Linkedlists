/*******************************************************************************************************************************************************************
*Title            : Division
*Description      : This function performs division of two given large numbers and stores the result (quotient and remainder) in doubly linked lists.
*Prototype        : int division(Dlist **head1, Dlist **tail1,
*                                Dlist **head2, Dlist **tail2,
*                                Dlist **headR, Dlist **tailR);
*Input Parameters : head1 : Pointer to the first node of the first double linked list (Dividend)
*                  : tail1 : Pointer to the last node of the first double linked list
*                  : head2 : Pointer to the first node of the second double linked list (Divisor)
*                  : tail2 : Pointer to the last node of the second double linked list
*                  : headR : Pointer to the first node of the resultant double linked list (Quotient)
*                  : tailR : Pointer to the last node of the resultant double linked list
*Output           : Status (SUCCESS / FAILURE)
*Notes            : The function simulates long division for large numbers represented as doubly linked lists.
*                   It repeatedly subtracts the divisor from the current remainder until the remainder becomes smaller than the divisor.
*                   The quotient digits are built step by step, and the final remainder is printed at the end.
*******************************************************************************************************************************************************************/
#include "apc.h"

/*--------------------------------------------------------------------------------------------------
 * Function Name : compare_list
 * Description   : Compares two doubly linked lists representing large numbers.
 * Return Value  : 1  → First number is greater
 *                 -1 → Second number is greater
 *                  0 → Both numbers are equal
 *--------------------------------------------------------------------------------------------------*/
int compare_list(Dlist **R_head, Dlist **R_tail, Dlist **div_head, Dlist **div_tail)
{
    Dlist *temp1 = *R_head;
    Dlist *temp2 = *div_head;
    int len1 = 0, len2 = 0;

    // Find lengths
    while (temp1)
    {
        len1++;
        temp1 = temp1->next;
    }
    while (temp2)
    {
        len2++;
        temp2 = temp2->next;
    }

    // Compare lengths
    if (len1 > len2)
        return 1;
    if (len1 < len2)
        return -1;

    // Compare digit by digit
    Dlist *t1 = *R_head;
    Dlist *t2 = *div_head;
    while (t1 && t2)
    {
        if (t1->data > t2->data)
            return 1;
        if (t1->data < t2->data)
            return -1;
        t1 = t1->next;
        t2 = t2->next;
    }

    return 0; // Equal
}

/*--------------------------------------------------------------------------------------------------
 * Function Name : division
 * Description   : Performs division of two large numbers represented as doubly linked lists.
 *--------------------------------------------------------------------------------------------------*/
int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    // Error check: Empty lists
    if (*head1 == NULL || *head2 == NULL)
    {
        printf("ERROR: One of the lists is empty\n");
        return FAILURE;
    }

    // Check for dividend = 0
    if (*head1 && (*head1)->data == 0 && (*head1)->next == NULL)
    {
        insert_at_last(headR, tailR, 0);
        printf("\nQuotient : \n0\n");
        printf("\nRemainder: \n0\n");
        return SUCCESS;
    }

    // Check for division by zero
    if (*head2 && (*head2)->data == 0 && (*head2)->next == NULL)
    {
        printf("ERROR: Division by zero not allowed\n");
        return FAILURE;
    }

    // Initialize lists
    Dlist *Q_head = NULL, *Q_tail = NULL;     // Quotient
    Dlist *R_head = NULL, *R_tail = NULL;     // Remainder
    Dlist *sub_head = NULL, *sub_tail = NULL; // Temporary subtraction result

    Dlist *div_head = *head2;
    Dlist *div_tail = *tail2;

    Dlist *cur = *head1;

    // Step 1: Traverse through dividend digits
    while (cur != NULL)
    {
        // Append current digit to remainder
        insert_at_last(&R_head, &R_tail, cur->data);

        // Remove leading zeroes
        delete_zeroes_present_at_first(&R_head);

        int count = 0; // Quotient digit for this position

        // Step 2: Subtract divisor repeatedly while remainder >= divisor
        while (compare_list(&R_head, &R_tail, &div_head, &div_tail) >= 0)
        {
            subtraction(&R_head, &R_tail, &div_head, &div_tail, &sub_head, &sub_tail, 0);
            
            // Free previous remainder
            free_list(&R_head, &R_tail);

            // Update remainder with subtraction result
            R_head = sub_head;
            R_tail = sub_tail;

            // Reset temporary subtraction list
            sub_head = NULL;
            sub_tail = NULL;

            // Remove leading zeroes
            delete_zeroes_present_at_first(&R_head);

            count++; // Increment quotient digit
        }

        // Step 3: Store quotient digit
        insert_at_last(&Q_head, &Q_tail, count);

        // Step 4: Move to next dividend digit
        cur = cur->next;
    }

    // Step 5: Clean up quotient (remove leading zeros)
    delete_zeroes_present_at_first(&Q_head);

    // Step 6: Assign final quotient result
    *headR = Q_head;
    *tailR = Q_tail;

    // Step 7: Display results
    printf("\nQuotient : \n");
    print_list(*headR, 1);

    printf("\nRemainder: \n");
    if (R_head)
        print_list(R_head, 1);
    else
        printf("0\n");

    // Free remainder memory
    free_list(&R_head, &R_tail);

    return SUCCESS;
}
