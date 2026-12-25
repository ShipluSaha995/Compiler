
#include <stdio.h>

#define N 3
#define P 6

char nonterminal[N] = {'E', 'T', 'F'};

char lhs[P] = {'E', 'E', 'T', 'T', 'F', 'F'};

char rhs[P][10] = {
    "E+T",
    "T",
    "T*F",
    "F",
    "(E)",
    "i"
};

char leading[N][20];

int indexOf(char c)
{
    int i;

    for(i = 0; i < N; i++)
    {
        if(nonterminal[i] == c)
            return i;
    }

    return -1;
}

int add(char set[], char c)
{
    int i;

    for(i = 0; set[i] != '\0'; i++)
    {
        if(set[i] == c)
            return 0;
    }

    set[i] = c;
    set[i + 1] = '\0';

    return 1;
}

void calculateLeading()
{
    int i, j, k, changed = 1;

    while(changed)
    {
        changed = 0;

        for(i = 0; i < P; i++)
        {
            int a = indexOf(lhs[i]);

            // Case 1: First symbol is a terminal
            int b = indexOf(rhs[i][0]);

            if(b == -1)
            {
                changed |= add(leading[a], rhs[i][0]);
            }
            else
            {
                // Case 2: First symbol is a non-terminal
                // Add the second symbol if it is a terminal
                if(rhs[i][1] != '\0')
                {
                    if(indexOf(rhs[i][1]) == -1)
                    {
                        changed |= add(leading[a], rhs[i][1]);
                    }
                }

                // Copy LEADING of the first non-terminal
                for(j = 0; leading[b][j] != '\0'; j++)
                {
                    changed |= add(leading[a], leading[b][j]);
                }
            }
        }
    }
}

int main()
{
    int i, j;

    calculateLeading();

    printf("\nLEADING SETS\n");

    for(i = 0; i < N; i++)
    {
        printf("LEADING(%c) = { ", nonterminal[i]);

        for(j = 0; leading[i][j] != '\0'; j++)
        {
            printf("%c ", leading[i][j]);
        }

        printf("}\n");
    }

    return 0;
}


// ■ Write a program to determine the leading of all non-terminal in a specific grammar.

#include <stdio.h>

char leading[3][20];
char nonterminal[3] = {'E', 'T', 'F'};

char lhs[6] = {'E', 'E', 'T', 'T', 'F', 'F'};

char rhs[6][10] = {
    "E+T",
    "T",
    "T*F",
    "F",
    "(E)",
    "i"
};

int indexOf(char ch)
{
    int i;

    for(i = 0; i < 3; i++)
    {
        if(nonterminal[i] == ch)
            return i;
    }

    return -1;
}

int add(char set[], char ch)
{
    int i;

    for(i = 0; set[i] != '\0'; i++)
    {
        if(set[i] == ch)
            return 0;
    }

    set[i] = ch;
    set[i + 1] = '\0';

    return 1;
}

void calculateLeading()
{
    int i, j, changed = 1;

    while(changed)
    {
        changed = 0;

        for(i = 0; i < 6; i++)
        {
            int a = indexOf(lhs[i]);
            int b = indexOf(rhs[i][0]);

            if(b == -1)
            {
                changed |= add(leading[a], rhs[i][0]);
            }
            else
            {
                if(rhs[i][1] != '\0' &&
                   indexOf(rhs[i][1]) == -1)
                {
                    changed |= add(leading[a], rhs[i][1]);
                }

                for(j = 0; leading[b][j] != '\0'; j++)
                {
                    changed |= add(leading[a], leading[b][j]);
                }
            }
        }
    }
}

int main()
{
    int i, j;

    calculateLeading();

    printf("\nLEADING SETS\n");

    for(i = 0; i < 3; i++)
    {
        printf("LEADING(%c) = { ", nonterminal[i]);

        for(j = 0; leading[i][j] != '\0'; j++)
            printf("%c ", leading[i][j]);

        printf("}\n");
    }

    return 0;
}


// ■ Write a C program to calculate leading of all non-terminal from a given grammar rule


#include <stdio.h>
#include <string.h>

#define MAX 20

char lhs[MAX];
char rhs[MAX][MAX];
char leading[MAX][MAX];
char nonterminal[MAX];

int n, nt = 0;

int indexOf(char ch)
{
    int i;

    for(i = 0; i < nt; i++)
    {
        if(nonterminal[i] == ch)
            return i;
    }

    return -1;
}

int add(char set[], char ch)
{
    int i;

    for(i = 0; set[i] != '\0'; i++)
    {
        if(set[i] == ch)
            return 0;
    }

    set[i] = ch;
    set[i + 1] = '\0';

    return 1;
}

void calculateLeading()
{
    int i, j, changed = 1;

    while(changed)
    {
        changed = 0;

        for(i = 0; i < n; i++)
        {
            int a = indexOf(lhs[i]);
            int b = indexOf(rhs[i][0]);

            if(b == -1)
            {
                changed |= add(leading[a], rhs[i][0]);
            }
            else
            {
                if(rhs[i][1] != '\0' &&
                   indexOf(rhs[i][1]) == -1)
                {
                    changed |= add(leading[a], rhs[i][1]);
                }

                for(j = 0; leading[b][j] != '\0'; j++)
                {
                    changed |= add(leading[a], leading[b][j]);
                }
            }
        }
    }
}

int main()
{
    int i, j;

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (LHS RHS):\n");

    for(i = 0; i < n; i++)
    {
        scanf(" %c %s", &lhs[i], rhs[i]);

        if(indexOf(lhs[i]) == -1)
            nonterminal[nt++] = lhs[i];
    }

    calculateLeading();

    printf("\nLEADING SETS\n");

    for(i = 0; i < nt; i++)
    {
        printf("LEADING(%c) = { ", nonterminal[i]);

        for(j = 0; leading[i][j] != '\0'; j++)
            printf("%c ", leading[i][j]);

        printf("}\n");
    }

    return 0;
}
