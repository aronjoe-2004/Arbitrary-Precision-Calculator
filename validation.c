#include "apc.h"

//check whether the character is a valid operator

int is_operator(char ch)
{
    switch(ch)
    {
        case '+':
        case '-':
        case '*':
        case 'x':
        case '/':
               return SUCCESS;

       default:
            return FAILURE;
    }
}

//validate the operand
int validate_number(const char *str)
{
    int i=0;
    int count = 0;

    //check null or empty string

    if(str == NULL || str[0] == '\0')
    {
        return FAILURE;
    }

    //check optonal positive or negative sign

    if(str[i] == '+' || str[i] == '-')
    {
        i++;
    }

    //atleast one digit must be present

    if(str[i] == '\0')
    {
        return FAILURE;
    }

    //validate each character

    while(str[i] != '\0')
    {
        if(isdigit((unsigned char)str[i]))
        {
            count ++;
        }
        else
        {
            return FAILURE;
        }

        i++;
    }

    if(count == 0)
    {
        return FAILURE;
    }
    return SUCCESS;

}

int validate_arguments(int argc, char*argv[])
{
    //check argument count

    if(argc != 4)
    {
        printf("Usage: ./a.out opernad1 operand operand2\n");
        return FAILURE;
    }

    //validate operator

    if(strlen(argv[2]) !=1 || is_operator(argv[2][0]) == FAILURE)
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    //validate first operand
    if(validate_number(argv[1]) == FAILURE)
    {
        printf("Invalid first operand\n");
        return FAILURE;
    }

    //validate second operand

    if(validate_number(argv[3]) == FAILURE)
    {
        printf("Invalid secomd operand\n");
        return FAILURE;
    }

    return SUCCESS;
}

    //atoi conversion

int my_atoi_digit(char ch)
{
        if(ch >= '0' && ch <= '9')
        {
            return ch -'0';
        }
        return FAILURE;
}