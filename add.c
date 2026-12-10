#include "apc.h"

int addition(Dlist *tail1,Dlist *tail2, Dlist **headR,Dlist **tailR)
{
    Dlist *temp1 = tail1;
    Dlist *temp2 = tail2;

    int sum;
    int carry = 0;
    int digit;

    *headR = NULL;
    *tailR = NULL;

    while(temp1 != NULL || temp2 != NULL || carry != 0)
    {
        sum = carry;

        //add digit from operand 1

        if(temp1 != NULL)
        {
            sum = sum + temp1->data;
            temp1 = temp1->prev;
        }

        //add digit operand 2

        if(temp2 != NULL)
        {
            sum = sum + temp2->data;
            temp2 = temp2 ->prev;
        }

        //calculate digit and carry

        digit = sum % 10;
        carry = sum / 10;

        //insert at begininng

        if(insert_at_first(headR, tailR, digit) == FAILURE)
        {
            delete_list(headR, tailR);
            return FAILURE;
        }
    }

    remove_zero(headR , tailR);

    return SUCCESS;

}