#include "apc.h"

//create a new node

Dlist *create_node(int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if(new == NULL)
     return NULL;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    return new;
}

//insert node at the begining

int insert_at_first(Dlist **head,Dlist **tail,int data)
{
    Dlist *new;

    if(head == NULL || tail == NULL)
     return FAILURE;

    new = create_node(data);

    if(new == NULL)
     return FAILURE;

    //if list is empty

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    
        return SUCCESS;
    }

    new->next = *head;
    (*head)->prev = new;
    *head = new;

    return SUCCESS;
}

//insert node at the end
int insert_at_last(Dlist **head, Dlist **tail,int data)
{
    Dlist *new;

    if(head == NULL || tail ==  NULL)
        return FAILURE;

    new = create_node(data);

    if(new == NULL)
     return FAILURE;
    
     //if list is empty

     if(*head == NULL)
     {
        *head = new;
        *tail = new;

        return SUCCESS;
     }

     new->prev = *tail;
     (*tail)->next = new;

     *tail = new;

     return SUCCESS;
}


 //print linked list
void print_list(Dlist *head)
    {
        Dlist *temp = head;
        
        while(temp!=NULL)
        {
            printf("%d",temp->data);
            temp = temp->next;
        }
        printf("\n");
    }

int delete_first(Dlist **head , Dlist **tail)
{
    Dlist *temp;

    if(head == NULL || tail == NULL || *head == NULL)
    {
        return FAILURE;
    }

    temp = *head;

    //if only one node is present

    if(*head == *tail)
    {
        *head = NULL;
        *tail = NULL;

        free(temp);

        return SUCCESS;
    }

    //if multiple nodes are present

    *head = (*head)->next;
    
    (*head)->prev = NULL;

    free(temp);

    return SUCCESS;
}

//remove unwanted leading zeros
void remove_zero(Dlist **head,Dlist **tail)
{
    while(*head != NULL && *head!=*tail &&(*head)->data == 0)
    {
       delete_first(head,tail);
    }
}

//delete entire linked list
void delete_list(Dlist **head,Dlist **tail)
{
    Dlist *temp;

    if(head == NULL || tail == NULL)
    {
        return;
    }

    temp = *head;

    while(temp != NULL)
    {
        Dlist *next = temp->next;

        free(temp);

        temp = next;
    }

    *head = NULL;
    *tail = NULL;
}

//convert string into linked list

int convert_number_to_list(const char *number,Dlist **head,Dlist **tail,int*sign)
{
    int i=0;
    int digit;
    int non_zero = 0;

    if(number == NULL || head == NULL || tail == NULL || sign == NULL)
    {
        return FAILURE;
    }

    //intialize list

    *head = NULL;
    *tail = NULL;
    *sign = 1;

    //extract sign

    if(number[i] == '-')
    {
        *sign = -1;
        i++;
    }

    else if(number[i] == '+')
    {
        i++;
    }

    //convert each charcater into integer digit

    while(number[i] !='\0')
    {
        digit = my_atoi_digit(number[i]);

        if(digit == FAILURE)
        {
            delete_list(head,tail);
            return FAILURE;
        }

        if(digit !=0)
         non_zero = 1;

        //insert digit into linked list

        if(insert_at_last(head,tail,digit)==FAILURE)
        {
            delete_list(head,tail);
            return FAILURE;
        }

        i++;
    }

    //remove unwanted leading zeros
    remove_zero(head,tail);

    //handle negatuve zerp=o
    if(non_zero == 0)
    {
        *sign = 1;
    }

    return SUCCESS;
} 
