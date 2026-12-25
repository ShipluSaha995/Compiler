
#include <stdio.h>

#define N 3
#define MAX 8

int nfa[N][2][N] = {
    {{1, 0, 0}, {0, 1, 1}},  
    {{0, 1, 1}, {0, 0, 1}}, 
    {{1, 1, 0}, {0, 1, 0}}   
};

int dfa[MAX][2];
int states[MAX][N];
int count = 1;

int findState(int s[]) {
    for (int i = 0; i < count; i++) {
        int same = 1;

        for (int j = 0; j < N; j++) {
            if (states[i][j] != s[j]) {
                same = 0;
                break;
            }
        }

        if (same)
            return i;
    }

    return -1;
}

int main() {
    int temp[N];

    states[0][0] = 1;
    states[0][1] = 0;
    states[0][2] = 0;

    for (int i = 0; i < count; i++) {

        for (int input = 0; input < 2; input++) {

            for (int j = 0; j < N; j++)
                temp[j] = 0;

            for (int j = 0; j < N; j++) {
                if (states[i][j]) {
                    for (int k = 0; k < N; k++) {
                        if (nfa[j][input][k])
                            temp[k] = 1;
                    }
                }
            }

            int pos = findState(temp);

            if (pos == -1) {
                pos = count++;

                for (int j = 0; j < N; j++)
                    states[pos][j] = temp[j];
            }

            dfa[i][input] = pos;
        }
    }

    printf("\nNFA TO DFA CONVERSION\n\n");
    printf("DFA Transition Table\n\n");
    printf("State\tInput 0\tInput 1\n");
    printf("--------------------------------\n");

    for (int i = 0; i < count; i++) {

        printf("%c\t", 'A' + i);

        printf("%c\t", 'A' + dfa[i][0]);
        printf("%c\n", 'A' + dfa[i][1]);
    }

    printf("\nDFA States:\n");

    for (int i = 0; i < count; i++) {
        printf("%c = {", 'A' + i);

        for (int j = 0; j < N; j++) {
            if (states[i][j])
                printf("q%d ", j);
        }

        printf("}\n");
    }

    printf("\nInitial State: A\n");

    printf("Final States: ");

    for (int i = 0; i < count; i++) {
        if (states[i][2])
            printf("%c ", 'A' + i);
    }

    printf("\n\nConversion Completed Successfully!\n");

    return 0;
}
