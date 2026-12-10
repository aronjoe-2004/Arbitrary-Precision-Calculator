
#include "apc.h"

int main(int argc, char *argv[])
{
    char op;

    /* Operand 1 */

    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;

    /* Operand 2 */

    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;

    /* Result */

    Dlist *headR = NULL;
    Dlist *tailR = NULL;

    /* Operand signs */

    int sign1 = 1;
    int sign2 = 1;
    int result_sign = 1;

    int status = FAILURE;

    /* Validate command line arguments */

    if(validate_arguments(argc, argv) == FAILURE)
    {
        return FAILURE;
    }

    op = argv[2][0];

    /* Convert operand 1 into linked list */

    if(convert_number_to_list(argv[1],
                              &head1, &tail1,
                              &sign1) == FAILURE)
    {
        printf("Operand 1 conversion failed\n");
        goto cleanup;
    }

    /* Convert operand 2 into linked list */

    if(convert_number_to_list(argv[3],
                              &head2, &tail2,
                              &sign2) == FAILURE)
    {
        printf("Operand 2 conversion failed\n");
        goto cleanup;
    }

    /* Print operand 1 */

    printf("\nOperand 1: ");

    if(sign1 == -1)
    {
        printf("-");
    }

    print_list(head1);

    /* Print operand 2 */

    printf("Operand 2: ");

    if(sign2 == -1)
    {
        printf("-");
    }

    print_list(head2);

    printf("Operator: %c\n", op);


    /* Perform arithmetic operation using sign.c */

    status = perform_operation(op,
                               argv[1],
                               &head1, &tail1, sign1,
                               head2, tail2, sign2,
                               &headR, &tailR,
                               &result_sign);

    /* Check arithmetic status */

    if(status == FAILURE)
    {
        printf("Arithmetic operation failed\n");
        goto cleanup;
    }

    /* Negative zero should be printed as zero */

    if(headR != NULL &&
       headR == tailR &&
       headR->data == 0)
    {
        result_sign = 1;
    }

    /* Print final result */

    printf("\nResult: ");

    if(result_sign == -1)
    {
        printf("-");
    }

    print_list(headR);

    printf("\nCalculation Successful!\n");

cleanup:

    /* Free operand 1 */

    delete_list(&head1, &tail1);

    /* Free operand 2 */

    delete_list(&head2, &tail2);

    /* Free result */

    delete_list(&headR, &tailR);

    return status;
}
