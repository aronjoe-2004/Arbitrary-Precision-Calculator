#include "apc.h"

//compare magnitude of two numbers

int compare_magnitude(Dlist *head1, Dlist *head2)
{
    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    int count1 = 0;
    int count2 = 0;

    //count digits in opernad 1

    while(temp1!= NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    // count digits in operand 2

    while(temp2!= NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    //compare the number of digits

    if(count1 > count2)
    {
        return 1;
    }

    if(count1 < count2)
    {
        return -1;
    }

    //if digit counts are equal, compare digit by digit

    while(head1 != NULL && head2 != NULL)
    {
        if(head1->data > head2->data)
        {
            return 1;
        }

        if(head1 -> data < head2->data)
        {
            return -1;
        }

         head1 = head1->next;
         head2 = head2->next;
    }

   

    //both numbers are equal

    return 0;
    
}

//subtraction operation

int subtraction(Dlist *tail1,Dlist *tail2,Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = tail1;
    Dlist *temp2 = tail2;

    int value1;
    int value2;
    int digit;
    int borrow = 0;

    //validate pointers;

    if(headR == NULL || tailR == NULL || tail1 == NULL || tail2 == NULL)
    {
        return FAILURE;
    }

    //Intialize result list;

    *headR = NULL;
    *tailR = NULL;

    //process digits from left to right

    while(temp1 != NULL || temp2 != NULL)
    {
        value1 = 0;
        value2 = 0;

        //get digit from operand 1

        if(temp1 != NULL)
        {
            value1 = temp1->data;
            temp1 = temp1->prev;
        }

        //get digit from operand 2

        if(temp2 != NULL)
        {
            value2 = temp2->data;
            temp2 = temp2->prev;
        }

        //apply previous borrow

        value1 = value1 - borrow;

        //check whether borrowing is required

        if(value1 < value2)
        {
            value1 = value1 + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        //calculate result digit

        digit = value1 - value2;

        //insert result digit at benginnng

        if(insert_at_first(headR, tailR, digit) == FAILURE)
        {
            delete_list(headR,tailR);
            return FAILURE;
        }
    }

    //check final borrow
    if(borrow != 0)
    {
        delete_list(headR ,tailR);
        return FAILURE;
    }

    //remove leading zeros

    remove_zero(headR , tailR);

    return SUCCESS;

}