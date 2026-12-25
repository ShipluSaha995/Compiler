// write a C program for the manual's Problem 01, using the exact NFA transition table.


#include <stdio.h>

int transition[3][2] = {
    {1, 3},
    {0, 4},
    {0, 0}
};

int dfa[8][2];
int states[8];
int count = 0;

int findState(int s)
{
    int i;

    for(i = 0; i < count; i++)
    {
        if(states[i] == s)
            return i;
    }

    return -1;
}

int main()
{
    int i, j, k, next;

    states[count++] = 1;  // Start state q0

    for(i = 0; i < count; i++)
    {
        for(j = 0; j < 2; j++)
        {
            next = 0;

            for(k = 0; k < 3; k++)
            {
                if(states[i] & (1 << k))
                    next |= transition[k][j];
            }

            dfa[i][j] = next;

            if(findState(next) == -1)
                states[count++] = next;
        }
    }

    printf("\nDFA TRANSITION TABLE\n");
    printf("State\t\t a\t b\n");

    for(i = 0; i < count; i++)
    {
        printf("{");

        for(j = 0; j < 3; j++)
        {
            if(states[i] & (1 << j))
                printf("q%d", j);
        }

        printf("}\t\t");

        for(j = 0; j < 2; j++)
        {
            printf("{");

            for(k = 0; k < 3; k++)
            {
                if(dfa[i][j] & (1 << k))
                    printf("q%d", k);
            }

            printf("}\t");
        }

        if(states[i] & (1 << 2))
            printf(" FINAL");

        printf("\n");
    }

    return 0;
}
