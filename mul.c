#include "apc.h"

//count number of nodes

static int count_nodes(Dlist *head)
{
    int count = 0;

    while(head != NULL)
    {
        count++;
        head = head->next;
    }

    return count;
}

//copy one linked list to another
static int copy_list(Dlist *source,Dlist **dest_head,Dlist **dest_tail)
{
    if(source == NULL || dest_head == NULL || dest_tail == NULL)
    {
        return FAILURE;
    }

    *dest_head = NULL;
    *dest_tail = NULL;

    while(source != NULL)
    {
        if(insert_at_last(dest_head, dest_tail,source->data) == FAILURE)
        {
            delete_list(dest_head, dest_tail);
            return FAILURE;
        }

        source = source->next;
    }

    return SUCCESS;
}

//multiply a linke dlist by a single digit

static int multiply_by_digit(Dlist *tail,int multiplier, Dlist **headR, Dlist **tailR)
{
    Dlist *temp = tail;

    int product;
    int digit;
    int carry = 0;

    if(tail == NULL || headR == NULL || tailR == NULL)
    {
        return FAILURE;
    }

    *headR = NULL;
    *tailR = NULL;

    while(temp != NULL || carry != 0)
    {
        product = carry;

        if(temp != NULL)
        {
            product = product + (temp->data * multiplier);

            temp = temp->prev;
        }

        digit = product%10;

        carry = product/10;

        if(insert_at_first(headR,tailR,digit) == FAILURE)
        {
            delete_list(headR,tailR);
            return FAILURE;
        }
    }

    remove_zero(headR,tailR);
    
    return SUCCESS;
}

//Multiplication operation

int multiplication(Dlist *head1,Dlist *tail1, Dlist *head2, Dlist*tail2, Dlist **headR, Dlist **tailR)
{
    //R1 previous accumulated result

    Dlist *headR1 = NULL;
    Dlist *tailR1 = NULL;

    //R2 current accumulated result

    Dlist *headR2 = NULL;
    Dlist *tailR2 = NULL;

    Dlist *temp;

    int size1;
    int size2;

    int shift = 0;
    int digit;
    int i;
    int first = 1;

    //validate pointers

    if (head1 == NULL || tail1 == NULL || head2 == NULL || tail2== NULL || 
        headR ==NULL  || tailR == NULL)
    {
        return FAILURE;
    }

    //intialize R3

    *headR = NULL;
    *tailR = NULL;

    //compare the sizes of both operands

    size1 = count_nodes(head1);
    size2 = count_nodes(head2);

    //make operand 1 the larger multiplicand

    if(size1 < size2)
    {
        temp = head1;
        head1 = head2;
        head2 = temp;

        temp = tail1;
        tail1 = tail2;
        tail2 = temp;
    }

    //start from the last digit of opernad 2

    temp = tail2;

    while(temp != NULL)
    {
        digit = temp->data;

        //calculate partial product in R2

        if(multiply_by_digit(tail1, digit, &headR2, &tailR2) == FAILURE)
        {
            goto error;
        }

        //add positional zeros

        for(i=0;i<shift;i++)
        {
            if(insert_at_last(&headR2, &tailR2,0)==FAILURE)
            {
                goto error;
            }
        }

        remove_zero(&headR2,&tailR2);

        //first partial product

        if(first == 1)
        {
            if(copy_list(headR2,&headR1,&tailR1) == FAILURE)
            {
                goto error;
            }

            delete_list(&headR2,&tailR2);

            first = 0;
        }

        else
        {
           //add r1 and R2, store the result in r3

           if(addition(tailR1,tailR2,headR,tailR) == FAILURE)
           {
            goto error;
           }
 
           //check whether more multiplier digits remain

           if(temp->prev != NULL)
           {
             //delete old R1

             delete_list(&headR1,&tailR1);

             //copy r3 to r1

             if(copy_list(*headR,&headR1,&tailR1) == FAILURE)
             {
                goto error;
             }

             //clear R2 and R3

             delete_list(&headR2,&tailR2);

             delete_list(headR, tailR);
           }

           else
           {
             //final iteration : perserve R3
             
             delete_list(&headR1,&tailR1);

             delete_list(&headR2 , &tailR2);
           }
        }

        //move to pervious multiplier digit

        temp = temp->prev;

        shift++;
    }

    //handle single digit multiplier
    if(*headR == NULL)
    {
        if(copy_list(headR1,headR,tailR) == FAILURE)
        {
            goto error;
        }
    }

    //delete temporary lists

    delete_list(&headR1, &tailR1);

    delete_list(&headR2, &tailR2);

    //remove uneccessary leading zeros

    remove_zero(headR,tailR);

    return SUCCESS;

error:
    delete_list(&headR1,&tailR1);
    delete_list(&headR2,&tailR2);
    delete_list(headR,tailR);

    return FAILURE;
 }

