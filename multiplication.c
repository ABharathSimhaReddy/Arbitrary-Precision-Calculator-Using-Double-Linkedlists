/*******************************************************************************************************************************************************************
*Title            : Multiplication
*Description      : This function performs multiplication of two given large numbers and stores the result in the resultant double linked list.
*Prototype        : int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
*Input Parameters : head1: Pointer to the first node of the first double linked list.
*                  : tail1: Pointer to the last node of the first double linked list.
*                  : head2: Pointer to the first node of the second double linked list.
*                  : tail2: Pointer to the last node of the second double linked list.
*                  : headR: Pointer to the first node of the resultant double linked list.
*                  : tailR: Pointer to the last node of the resultant double linked list.
*Output           : Status (SUCCESS / FAILURE)
*Notes            : The function simulates manual multiplication of large numbers by multiplying each digit of one number with every digit of the other number,
*                   managing carry values, and constructing the resultant linked list in the correct order.
*                   Intermediate sums are calculated silently (without displaying "Sum :") to maintain clean output.
*******************************************************************************************************************************************************************/
#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR)
{
    Dlist *temp2 = *tail2;     // Pointer to traverse num2 from least significant digit
    int count = 0;             // Used to track trailing zeros (for positional shift)

    while (temp2 != NULL)      // For each digit of num2
    {
        Dlist *temp1 = *tail1; // Traverse num1 from least significant digit
        Dlist *h2 = NULL, *t2 = NULL;  // Temporary list for storing partial product
        int carry = 0;         // Variable to hold carry after each multiplication

        // Multiply current digit of num2 with all digits of num1
        while (temp1 != NULL)
        {
            int mul = (temp2->data * temp1->data) + carry; // Multiply + add carry
            carry = mul / 10;                              // Compute new carry
            insert_at_first(&h2, &t2, mul % 10);           // Insert last digit at front
            temp1 = temp1->prev;                           // Move one digit left in num1
        }

        if (carry)                                          // If carry remains after loop
            insert_at_first(&h2, &t2, carry);               // Insert it at beginning

        // Add required trailing zeros for positional place value
        for (int i = 0; i < count; i++)
            insert_at_last(&h2, &t2, 0);

        // Temporary lists for addition result
        Dlist *h1 = NULL, *t1 = NULL;

        // Add partial result (h2) to total result (*headR)
        // Pass '0' to addition() → disables "Sum :" printing
        addition(&h2, &t2, headR, tailR, &h1, &t1, 0);

        // Update resultant head and tail
        *headR = h1;
        *tailR = t1;

        // Free temporary partial result list
        free_list(&h2, &t2);

        // Move to next higher digit of num2
        temp2 = temp2->prev;
        count++;               // Increment position (number of zeros)
    }

    // Remove leading zeros if any
    delete_zeroes_present_at_first(headR);

    // Display the final result only once
    // printf("\nResult :\n");
    // print_list(*headR, 1);

    return SUCCESS;            // Return success status
}
