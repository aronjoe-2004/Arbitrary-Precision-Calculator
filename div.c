#include "apc.h"

//check whether divisor is zero
static int is_zero_list(Dlist *head)
{
    while(head != NULL)
    {
        if(head -> data != 0)
         return 0;

       head = head->next;
    }
    return 1;
}

//divison operator

int division(const char*dividend,
            Dlist **head1, Dlist **tail1,
            Dlist *head2,Dlist *tail2,
            Dlist **headR, Dlist **tailR)
{
    int i=0;
    int digit;
    int count;
    int compare;
    int status;

    //temporaray character buffer for quiotent digits

    char *quiotent;
    int q_index = 0;
    int q_start = 0;

    //validate pointers

    if(dividend == NULL ||
       head1 == NULL || tail1 == NULL ||
       *head1 == NULL || *tail1 == NULL ||
       head2 == NULL || tail2 == NULL ||
       headR == NULL || tailR == NULL)
       {
        return FAILURE;
       }

       //intialize result list

       *headR = NULL;
       *tailR = NULL;

       //check divison by zero
       if(is_zero_list(head2))
       {
        printf("Error : Divison by zero\n");
        return FAILURE;
       }

       //dynamically allocate quiotent buffer
       quiotent = malloc(strlen(dividend)+1);

       if(quiotent == NULL)
        return FAILURE;

       //skip optional sign
       if(dividend[i] == '-' || dividend[i] == '+')
        i++;

       //delte original operand list

       //we will reuse operand 1 for current remainder

       delete_list(head1,tail1);

       //process divident from left to right

       while(dividend[i] != '\0')
       {
        //convert charcter into integer digit

        digit = my_atoi_digit(dividend[i]);

        if(digit == FAILURE)
        {
            goto error;
        }

        //bring down the next digit inro operand 1

    if(insert_at_last(head1,tail1,digit) == FAILURE)
    {
        goto error;
    }

    //reovve uneccessary leading zeros
    remove_zero(head1,tail1);

    //intilaize quotient digit count

    count = 0;

    //compare current remainder with divisor

    compare = compare_magnitude(*head1,head2);

    //repeated subtraction

    while(compare >=0)
    {
        //subtract divisor from current remainder
        status = subtraction(*tail1,tail2,headR,tailR);

        if(status == FAILURE)
        {
            goto error;
        }

        //delete operand 1 nodes;

        delete_list(head1,tail1);

        //transfer subtraction sresult into operand 1

        *head1 = *headR;
        *tail1 = *tailR;

        //reset result pointers

        *headR = NULL;
        *tailR = NULL;
        
        //count successful subtraction

        count++;

        //compare new remainder with divisor
        compare = compare_magnitude(*head1,head2);
    }

    //quitient digit should be 0-9

    if(count > 9)
    {
       goto error;
    }

    //store quiotent digit
    quiotent[q_index++] ='0'+count;

    //move the next divident digit
    i++;
}

//terminate quiotent string

quiotent[q_index] = '\0';

//remove uneccssary leading zeros from quotent
while(quiotent[q_start]=='0' && quiotent[q_start+1] !='\0')
{
    q_start++;
}

//convert quiotent digits into result linked list

while(quiotent[q_start] !='\0')
{
    digit = my_atoi_digit(quiotent[q_start]);

    if(insert_at_last(headR,tailR,digit) == FAILURE)
    {
        goto error;
    }

    q_start ++;
}

//remove unecssary leading zeros

remove_zero(headR,tailR);

//free temproaray quiotent buffer

free(quiotent);

return SUCCESS;

error:

    free(quiotent);

    delete_list(headR, tailR);

    return FAILURE;
}

