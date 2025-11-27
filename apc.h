#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1

/* Doubly Linked List Node Structure */
typedef struct node {
    struct node *prev;     // Pointer to previous node
    int data;              // Data of the current node
    struct node *next;     // Pointer to next node
} Dlist;

/* =========================================================================
   MAIN FUNCTIONS
   ========================================================================= */
int insert_at_first(Dlist **head, Dlist **tail, int data);     // Insert node at beginning
int insert_at_last(Dlist **head, Dlist **tail, int data);      // Insert node at end
int compare_list(Dlist **R_head, Dlist **R_tail,
                 Dlist **div_head, Dlist **div_tail);          // Compare two lists
int copy_list(Dlist **src_head, Dlist **src_tail,
              Dlist **dest_head, Dlist **dest_tail);           // Copy one list to another
void delete_zeroes_present_at_first(Dlist **headR);            // Remove leading zeroes from result list
int delete_list(Dlist **head, Dlist **tail);                   // Delete all nodes in list
void free_list(Dlist **head, Dlist **tail);                    // Free the entire list memory

/* =========================================================================
   ARITHMETIC FUNCTIONS
   ========================================================================= */
int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR,
             int show_result);                                 // Perform addition (with/without print)

int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR,
                int show_result);                              // Perform subtraction (with/without print)

int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR);              // Perform multiplication

int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR);                    // Perform division

/* =========================================================================
   UTILITY FUNCTION
   ========================================================================= */
void print_list(Dlist *head, int sign);                        // Print list with sign

#endif
