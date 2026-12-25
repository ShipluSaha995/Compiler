// Write a C program for implementing the functionalities of predictive parser for the
// mini language


#include <stdio.h>
#include <string.h>

char prol[7][10] = {"S", "A", "A", "B", "B", "C", "C"};

char pror[7][10] = {
    "A", "Bb", "Cd", "aB", "@", "Cc", "@"
};

char prod[7][10] = {
    "S->A", "A->Bb", "A->Cd",
    "B->aB", "B->@", "C->Cc", "C->@"
};

char first[7][10] = {
    "abcd", "ab", "cd", "a@", "@", "c@", "@"
};

char follow[7][10] = {
    "$", "$", "$", "a$", "b$", "c$", "d$"
};

char table[5][6][10];

int numr(char c)
{
    switch(c)
    {
        case 'S': return 0;
        case 'A': return 1;
        case 'B': return 2;
        case 'C': return 3;

        case 'a': return 0;
        case 'b': return 1;
        case 'c': return 2;
        case 'd': return 3;
        case '$': return 4;
    }

    return -1;
}

int main()
{
    int i, j, row, col;

    // Initialize parsing table
    for(i = 0; i < 5; i++)
    {
        for(j = 0; j < 6; j++)
        {
            strcpy(table[i][j], " ");
        }
    }

    printf("\nThe following is the predictive parsing table:\n");

    for(i = 0; i < 7; i++)
    {
        printf("%s\n", prod[i]);
    }

    // Insert productions using FIRST
    for(i = 0; i < 7; i++)
    {
        for(j = 0; first[i][j] != '\0'; j++)
        {
            if(first[i][j] != '@')
            {
                row = numr(prol[i][0]) + 1;
                col = numr(first[i][j]) + 1;

                if(row >= 1 && row < 5 &&
                   col >= 1 && col < 6)
                {
                    strcpy(table[row][col], prod[i]);
                }
            }
        }
    }

    // Insert epsilon productions using FOLLOW
    for(i = 0; i < 7; i++)
    {
        if(strcmp(pror[i], "@") == 0)
        {
            for(j = 0; follow[i][j] != '\0'; j++)
            {
                row = numr(prol[i][0]) + 1;
                col = numr(follow[i][j]) + 1;

                if(row >= 1 && row < 5 &&
                   col >= 1 && col < 6)
                {
                    strcpy(table[row][col], prod[i]);
                }
            }
        }
    }

    // Table headings
    strcpy(table[0][0], " ");
    strcpy(table[0][1], "a");
    strcpy(table[0][2], "b");
    strcpy(table[0][3], "c");
    strcpy(table[0][4], "d");
    strcpy(table[0][5], "$");

    strcpy(table[1][0], "S");
    strcpy(table[2][0], "A");
    strcpy(table[3][0], "B");
    strcpy(table[4][0], "C");

    // Display parsing table
    printf("\nPredictive Parsing Table\n");

    printf("------------------------------------------------------------\n");

    for(i = 0; i < 5; i++)
    {
        for(j = 0; j < 6; j++)
        {
            printf("%-10s", table[i][j]);
        }

        printf("\n");
        printf("------------------------------------------------------------\n");
    }

    return 0;
}

/*1.implement the C program to calculate the first and follow of given grammar.
E -> TR
R -> +T R| q
T -> F Y
Y -> *F Y | q
F -> (E) | i*/


#include <stdio.h>
#include <string.h>

#define MAX 20

char lhs[] = {'E', 'R', 'R', 'T', 'Y', 'Y', 'F', 'F'};

char rhs[][MAX] = {
    "TR",
    "+TR",
    "#",
    "FY",
    "*FY",
    "#",
    "(E)",
    "i"
};

int n = 8;

int first[26][128] = {0};
int follow[26][128] = {0};

int isNonTerminal(char c)
{
    return (c >= 'A' && c <= 'Z');
}

void add(int set[], char c)
{
    set[(int)c] = 1;
}

void findFirst()
{
    int changed;

    do
    {
        changed = 0;

        for (int p = 0; p < n; p++)
        {
            char A = lhs[p];
            int nullable = 1;

            for (int j = 0; rhs[p][j] != '\0'; j++)
            {
                char c = rhs[p][j];

                if (!isNonTerminal(c))
                {
                    if (!first[A - 'A'][(int)c])
                    {
                        add(first[A - 'A'], c);
                        changed = 1;
                    }

                    nullable = 0;
                    break;
                }

                for (int k = 0; k < 128; k++)
                {
                    if (k != '#' &&
                        first[c - 'A'][k] &&
                        !first[A - 'A'][k])
                    {
                        add(first[A - 'A'], (char)k);
                        changed = 1;
                    }
                }

                if (!first[c - 'A']['#'])
                {
                    nullable = 0;
                    break;
                }
            }

            if (nullable && !first[A - 'A']['#'])
            {
                add(first[A - 'A'], '#');
                changed = 1;
            }
        }

    } while (changed);
}

void findFollow()
{
    add(follow['E' - 'A'], '$');

    int changed;

    do
    {
        changed = 0;

        for (int p = 0; p < n; p++)
        {
            char A = lhs[p];

            for (int j = 0; rhs[p][j] != '\0'; j++)
            {
                char B = rhs[p][j];

                if (!isNonTerminal(B))
                    continue;

                int nullable = 1;

                for (int k = j + 1; rhs[p][k] != '\0'; k++)
                {
                    char c = rhs[p][k];

                    if (!isNonTerminal(c))
                    {
                        if (!follow[B - 'A'][(int)c])
                        {
                            add(follow[B - 'A'], c);
                            changed = 1;
                        }

                        nullable = 0;
                        break;
                    }

                    for (int x = 0; x < 128; x++)
                    {
                        if (x != '#' &&
                            first[c - 'A'][x] &&
                            !follow[B - 'A'][x])
                        {
                            add(follow[B - 'A'], (char)x);
                            changed = 1;
                        }
                    }

                    if (!first[c - 'A']['#'])
                    {
                        nullable = 0;
                        break;
                    }
                }

                if (nullable)
                {
                    for (int x = 0; x < 128; x++)
                    {
                        if (follow[A - 'A'][x] &&
                            !follow[B - 'A'][x])
                        {
                            add(follow[B - 'A'], (char)x);
                            changed = 1;
                        }
                    }
                }
            }
        }

    } while (changed);
}

void display(char name[], int set[26][128])
{
    printf("\n%s\n", name);

    for (int i = 0; i < 26; i++)
    {
        if (first[i][0] || follow[i][0])
            continue;

        if (i == ('E' - 'A') || i == ('R' - 'A') ||
            i == ('T' - 'A') || i == ('Y' - 'A') ||
            i == ('F' - 'A'))
        {
            printf("%c = { ", i + 'A');

            for (int j = 0; j < 128; j++)
            {
                if (set[i][j])
                    printf("%c ", j);
            }

            printf("}\n");
        }
    }
}

int main()
{
    findFirst();
    findFollow();

    display("FIRST SET:", first);
    display("FOLLOW SET:", follow);

    return 0;
}
