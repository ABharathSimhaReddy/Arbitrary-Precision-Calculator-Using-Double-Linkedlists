/***************************************************************************************************
* Name           : A. Bharath Simha Reddy
* Date           : 01-11-2025
* File Name      : main.c
* Description    :
*   This program performs arithmetic operations (+, -, X or x, /, %) on very large integers using
*   doubly linked lists. It supports signed numbers and prints the final result neatly.
***************************************************************************************************/

#include "apc.h"
#include <ctype.h>
#include <string.h>

// Function to check if input string is a valid number with optional sign
int is_valid_number(const char *str)
{
    if (!str || *str == '\0')
        return 0;

    int i = 0;
    if (str[i] == '+' || str[i] == '-') // Allow optional sign
        i++;

    if (!isdigit(str[i])) // Must have at least one digit
        return 0;

    for (; str[i]; i++)
        if (!isdigit(str[i])) // Check all characters are digits
            return 0;

    return 1;
}

// Converts string digits into doubly linked list
void convert_to_list(Dlist **head, Dlist **tail, const char *num)
{
    for (int i = 0; num[i]; i++)
        insert_at_last(head, tail, num[i] - '0');
}

// Main function
int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("Usage: ./a.out <num1> <operator> <num2>\n");
        printf("Example: ./a.out -456 + 45\n");
        return 1;
    }

    // Validate operands
    if (!is_valid_number(argv[1]) || !is_valid_number(argv[3]))
    {
        printf("Error: Invalid operands. Only digits and one optional sign (+ or -) are allowed.\n");
        return 1;
    }

    // Validate operator
    char op = argv[2][0];
    if (strlen(argv[2]) != 1 || (op != '+' && op != '-' && op != 'X' && op !='x' && op != '/'))
    {
        printf("Error: Invalid operator '%s'. Use +, -, X, x, /, %%\n", argv[2]);
        return 1;
    }

    // Initialize variables
    int sign1 = 1, sign2 = 1, signR = 1;
    const char *num1 = argv[1];
    const char *num2 = argv[3];

    // Handle sign for num1
    if (num1[0] == '-')
    {
        sign1 = -1;
        num1++;
    }
    else if (num1[0] == '+')
            num1++;

    // Handle sign for num2
    if (num2[0] == '-')
    {
        sign2 = -1;
        num2++;
    }
    else if (num2[0] == '+')
            num2++;

    // Initialize linked lists
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    // Convert strings to linked lists
    convert_to_list(&head1, &tail1, num1);
    convert_to_list(&head2, &tail2, num2);

    // Display operands
    printf("\nOperand 1:\n");
    print_list(head1, sign1);
    printf("Operand 2:\n");
    print_list(head2, sign2);

    printf("\nPerforming Operation: %c\n\n", op);

    // Perform arithmetic operation
    switch (op)
    {
        case '+': // Addition
            if (sign1 == sign2)
            {
                addition(&head1, &tail1, &head2, &tail2, &headR, &tailR, 0);
                signR = sign1;
            }
            else
            {
                if (sign1 == 1)
                {
                    subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR, 0);
                    if (compare_list(&head1, &tail1, &head2, &tail2) < 0)
                        signR = -1;
                }
                else
                {
                    subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR, 0);
                    if (compare_list(&head2, &tail2, &head1, &tail1) < 0)
                        signR = -1;
                }
            }
            break;

        case '-': // Subtraction
            if (sign1 != sign2)
            {
                addition(&head1, &tail1, &head2, &tail2, &headR, &tailR, 0);
                signR = sign1;
            }
            else
            {
                subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR, 0);
                if (compare_list(&head1, &tail1, &head2, &tail2) < 0)
                    signR = -sign1;
                else
                    signR = sign1;
            }
            break;

        case 'X':
        case 'x':
         // Multiplication
            multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            signR = (sign1 * sign2);
            break;

        case '/': // Division
            division(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            signR = (sign1 * sign2);
            break;
    }

    // Display final result only
    printf("Result:\n");
    print_list(headR, signR);

    // Free memory of all lists
    free_list(&head1, &tail1);
    free_list(&head2, &tail2);
    free_list(&headR, &tailR);

    return 0;
}
