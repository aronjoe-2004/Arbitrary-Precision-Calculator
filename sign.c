#include "apc.h"

//check whethre the result is zero

static int is_zero_result(Dlist *head)
{
    if(head == NULL)
     return 0;

    while(head != NULL)
    {
        if(head->data !=0)
        {
            return 0;
        }

        head = head->next;
    }
    return 1;
}

//perform all arithemetic operations with sign handling

int perform_operation(char op,const char*num1,
                      Dlist **head1,Dlist**tail1,int sign1,
                      Dlist *head2, Dlist *tail2, int sign2,
                      Dlist **headR, Dlist **tailR, int*result_sign)

{
    int effective_sign2;
    int compare;
    int status = FAILURE;

    //validate pointers

    if(num1 == NULL ||
       head1 == NULL || tail1 == NULL ||
       *head1 == NULL || *tail1 == NULL ||
        head2 == NULL || tail2 == NULL ||
        headR == NULL || tailR == NULL||
        result_sign == NULL)
    {
        return FAILURE;
    }

    //intialize result;

    *headR = NULL;
    *tailR = NULL;
    *result_sign = 1;

    //adddtion and subtraction;

    if(op == '+' || op == '-')
    {
        //determine effective sign of operand 2

        if(op == '+')
        {
            effective_sign2 = sign2;
        }
        else
        {
            effective_sign2 = -sign2;
        }

        //check operand signs

        if(sign1 == effective_sign2)
        {
            //same signs : Add magnitude

            status = addition(*tail1,tail2,headR,tailR);

            *result_sign = sign1;
        }
        else
        {
            //different signs:compare magnitude

            compare = compare_magnitude(*head1,head2);

            if(compare == 0)
            {
                //equal magnitudes resukr is zero

                status = insert_at_first(headR, tailR,0);

                *result_sign = 1;
            }

            else if(compare>0)
            {
                //operand 1 is greater

                status = subtraction(*tail1, tail2,headR,tailR);

                *result_sign = sign1;
            }
            else
            {
                //operand 2 is greater

                status = subtraction(tail2,*tail1,headR,tailR);

                *result_sign = effective_sign2;
            }
        }
    }

    else if(op == '*' || op == 'x')
    {
        status = multiplication(*head1, *tail1, head2, tail2, headR,tailR);

        //determine multiplication sign;

        *result_sign = sign1 * sign2;
    }

    //division

    else if(op == '/')
    {
        status = division(num1, head1, tail1, head2,tail2,headR,tailR);

        //determine divsion sign;
        *result_sign = sign1 *sign2;
    }

    //invalid operator
    else
    {
        return FAILURE;
    }

    //check arithemetic status

    if(status != SUCCESS)
    {
      return FAILURE;
    }

    //negative zero should always be positive

    if(is_zero_result(*headR))
    {
        *result_sign = 1;
    }
    return SUCCESS;
}