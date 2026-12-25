// writing a C program that will able to calculate FIRST of a regular expression


#include <stdio.h>
#include <string.h>

int addFirst(char first[][100], int i, char c)
{
    int j;

    if (strchr(first[i] + 1, c))
        return 0;

    j = strlen(first[i]);
    first[i][j] = c;
    first[i][j + 1] = '\0';

    return 1;
}

int main()
{
    char t[21], nt[10], p[10][100], first[10][100];
    int i, j, k, m, f, changed;
    int nont, note;

    printf("Enter number of non-terminals: ");
    scanf("%d", &nont);

    printf("Enter non-terminals:\n");
    for (i = 0; i < nont; i++)
        scanf(" %c", &nt[i]);

    printf("Enter number of terminals: ");
    scanf("%d", &note);

    printf("Enter terminals:\n");
    for (i = 0; i < note; i++)
        scanf(" %c", &t[i]);

    t[note] = '\0';

    for (i = 0; i < nont; i++)
    {
        p[i][0] = nt[i];
        first[i][0] = nt[i];
        first[i][1] = '\0';
    }

    printf("Enter productions (end each with $):\n");

    for (i = 0; i < nont; i++)
    {
        printf("%c -> ", nt[i]);

        for (j = 1; j < 99; j++)
        {
            scanf(" %c", &p[i][j]);

            if (p[i][j] == '$')
                break;
        }

        if (j == 99)
            return 1;
    }

    do
    {
        changed = 0;

        for (i = 0; i < nont; i++)
        {
            f = 1;

            for (j = 1; p[i][j] != '$'; j++)
            {
                if (p[i][j] == '|')
                {
                    if (f)
                        changed += addFirst(first, i, 'e');

                    f = 1;
                }
                else if (f)
                {
                    if (p[i][j] == 'e' || p[i][j] == '#')
                        continue;

                    for (k = 0; k < nont; k++)
                        if (p[i][j] == nt[k])
                            break;

                    if (k == nont)
                    {
                        if (!strchr(t, p[i][j]))
                            return 1;

                        changed += addFirst(first, i, p[i][j]);
                        f = 0;
                    }
                    else
                    {
                        f = 0;

                        for (m = 1; first[k][m] != '\0'; m++)
                        {
                            if (first[k][m] == 'e')
                                f = 1;
                            else
                                changed += addFirst(first, i, first[k][m]);
                        }
                    }
                }
            }

            if (f)
                changed += addFirst(first, i, 'e');
        }

    } while (changed);

    printf("\nFIRST SETS:\n");

    for (i = 0; i < nont; i++)
    {
        printf("FIRST(%c) = { ", first[i][0]);

        for (j = 1; first[i][j] != '\0'; j++)
            printf("%c ", first[i][j]);

        printf("}\n");
    }

    return 0;
}

// ■ Compute FIRST for the regular expression a(a|b)*a


#include <stdio.h>
#include <string.h>

int addFirst(char first[], char c)
{
    int i;

    for (i = 0; first[i] != '\0'; i++)
    {
        if (first[i] == c)
            return 0;
    }

    first[i] = c;
    first[i + 1] = '\0';

    return 1;
}

int main()
{
    char production[] = "aS|bS|e";
    char first[10] = "";
    int i;

    for (i = 0; production[i] != '\0'; i++)
    {
        if (production[i] == '|')
            continue;

        if (production[i] == 'a' ||
            production[i] == 'b' ||
            production[i] == 'e')
        {
            addFirst(first, production[i]);
        }
    }

    printf("Production: S -> %s\n", production);
    printf("FIRST(S) = { ");

    for (i = 0; first[i] != '\0'; i++)
        printf("%c ", first[i]);

    printf("}\n");

    return 0;
}


// ■ Compute FIRST for the regular expression a(a|b)*a
#include <stdio.h>

int main()
{
    char regex[] = "a(a|b)*a";
    char first[10];
    int i = 0;

    // Find the first symbol
    first[0] = regex[0];
    first[1] = '\0';

    printf("Regular Expression: %s\n", regex);

    printf("FIRST = { ");

    for(i = 0; first[i] != '\0'; i++)
    {
        printf("%c ", first[i]);
    }

    printf("}\n");

    return 0;
}
// Write a C program to calculate the FIRST of this (a*b*)* regular expression.


#include <stdio.h>
#include <string.h>

int addFirst(char first[], char c)
{
    int i;

    for(i = 0; first[i] != '\0'; i++)
    {
        if(first[i] == c)
            return 0;
    }

    first[i] = c;
    first[i + 1] = '\0';

    return 1;
}

int main()
{
    char production[] = "aS|bS|e";
    char first[10] = "";
    int i;

    for(i = 0; production[i] != '\0'; i++)
    {
        if(production[i] == '|')
            continue;

        if(production[i] == 'a' ||
           production[i] == 'b' ||
           production[i] == 'e')
        {
            addFirst(first, production[i]);
        }
    }

    printf("Production: S -> %s\n", production);

    printf("FIRST(S) = { ");

    for(i = 0; first[i] != '\0'; i++)
    {
        printf("%c ", first[i]);
    }

    printf("}\n");

    return 0;
}
