#ifndef APC_H
#define APC_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
}Dlist;

//validation

int is_operator(char ch);
int validate_number(const char *str);
int validate_arguments(int argc, char*argv[]);

//string conversion
int my_atoi_digit(char ch);

//linked list
Dlist *create_node(int data);

int insert_at_first(Dlist **head,Dlist **tail ,int data);

int insert_at_last(Dlist **head,Dlist **tail, int data);

void print_list(Dlist *head);

void delete_list(Dlist **head,Dlist **tail);

int convert_number_to_list(const char *number,Dlist **head,Dlist **tail,int*sign);

int delete_first(Dlist **head,Dlist **tail);

void remove_zero(Dlist **head,Dlist **tail);

int perform_operation(char op,
                      const char *num1,
                      Dlist **head1, Dlist **tail1, int sign1,
                      Dlist *head2, Dlist *tail2, int sign2,
                      Dlist **headR, Dlist **tailR,
                      int *result_sign);

//arithemetic

int compare_magnitude(Dlist *head1, Dlist *head2);

int addition(Dlist *tail1,Dlist *tail2,Dlist **headR,Dlist **tailR);

int subtraction(Dlist *tail1, Dlist *tail2,Dlist **headR, Dlist **tailR);

int multiplication(Dlist *head1, Dlist *tail1, Dlist *head2, Dlist *tail2,Dlist **headR, Dlist **tailR);

int division(const char *dividend,
             Dlist **head1, Dlist **tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **headR, Dlist **tailR);

#endif