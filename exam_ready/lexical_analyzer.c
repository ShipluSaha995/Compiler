//lexiacal analysis 
/*Design a Lexical analyzer. The lexical analyzer should ignore redundant s tabs and new
lines. It should also ignore comments. Although the syntax specification s those identifiers 
can be arbitrarily long, you may restrict the length to some reasonable Value.*/



// Lexical Analysis
/* Design a Lexical Analyzer */
/*
#include <string.h>
#include <ctype.h>
#include <stdio.h>

void check_keyword(char str[100]) {

    if(strcmp("int", str) == 0 ||
       strcmp("float", str) == 0 ||
       strcmp("for", str) == 0 ||
       strcmp("do", str) == 0 ||
       strcmp("while", str) == 0 ||
       strcmp("return", str) == 0 ||
       strcmp("main", str) == 0 ||
       strcmp("continue", str) == 0) {

        printf("\n%s is a keyword", str);
    }
    else {
        printf("\n%s is an identifier", str);
    }
}

int main() {

    FILE *input_file, *keywordId_file, *specialChar_file;

    int c, next;
    char str[100];

    int tokenvalue = 0, num[100];
    int i = 0, j = 0, k = 0, lineno = 1;

    printf("Enter the program:\n");

    input_file = fopen("input", "w");

    if(input_file == NULL) {
        printf("File cannot be created.");
        return 1;
    }

    while((c = getchar()) != EOF) {
        putc(c, input_file);
    }

    fclose(input_file);

    input_file = fopen("input", "r");
    keywordId_file = fopen("keywordId", "w");
    specialChar_file = fopen("specialChar", "w");

    if(input_file == NULL ||
       keywordId_file == NULL ||
       specialChar_file == NULL) {

        printf("File opening error.");
        return 1;
    }

    while((c = getc(input_file)) != EOF) {

        // Ignore comments
        if(c == '/') {

            next = getc(input_file);

            // Single-line comment
            if(next == '/') {

                while((c = getc(input_file)) != EOF && c != '\n');

                if(c == '\n')
                    lineno++;

            }

            // Multi-line comment
            else if(next == '*') {

                int previous = 0;

                while((c = getc(input_file)) != EOF) {

                    if(c == '\n')
                        lineno++;

                    if(previous == '*' && c == '/')
                        break;

                    previous = c;
                }
            }

            else {
                putc(c, specialChar_file);
                ungetc(next, input_file);
            }
        }

        // Recognize numbers
        else if(isdigit(c)) {

            tokenvalue = c - '0';
            c = getc(input_file);

            while(isdigit(c)) {

                tokenvalue = (10 * tokenvalue) + c - '0';
                c = getc(input_file);
            }

            num[i++] = tokenvalue;
            ungetc(c, input_file);
        }

        // Recognize keywords and identifiers
        else if(isalpha(c)) {

            k = 0;
            str[k++] = c;

            c = getc(input_file);

            while(isalnum(c) || c == '_' || c == '$') {

                if(k < 99)
                    str[k++] = c;

                c = getc(input_file);
            }

            str[k] = '\0';

            check_keyword(str);

            ungetc(c, input_file);
        }

        // Ignore spaces and tabs
        else if(c == ' ' || c == '\t') {
            continue;
        }

        // Count lines
        else if(c == '\n') {
            lineno++;
        }

        // Store special symbols and operators
        else {
            putc(c, specialChar_file);
        }
    }

    fclose(input_file);
    fclose(keywordId_file);
    fclose(specialChar_file);

    printf("\n\nNumber of Lines: %d", lineno);

    printf("\nDigits: ");

    for(j = 0; j < i; j++) {
        printf("%d ", num[j]);
    }

    printf("\n");

    printf("\nSpecial Symbols and Operators: ");

    specialChar_file = fopen("specialChar", "r");

    while((c = getc(specialChar_file)) != EOF) {
        printf("%c ", c);
    }

    fclose(specialChar_file);

    return 0;
}
*/

//■ Write a program to recognize identifiers.

/*
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(){
    char str[100];
    int i, valid=1;

    printf("Enter a string: ");
    fgets(str,sizeof(str), stdin);
    str[strcmp(str,"\n")]='\0';
    
    if(!isalpha((unsigned char)str[0]) && str[0]!='_'){
        valid=0;

    }

    for(i=1; str[i]!='\0'; i++){
        if(!isalnum((unsigned char)str[i]) && str[i!='_']){
            valid=0;
            break;
        }
    }

    if(valid){
        printf("%s is a valid indentifier.\n", str);
    }else{
        printf("%s is not a valid identifier.\n", str);
    }
    return 0;
}*/



// ■ Write a program to recognize constants

/*#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(){
    char str[100];
    int i=0, valid=0, dot=0;

    printf("enter a constant: ");
    fgets(str, sizeof(str), stdin);

    str[strcspn(str, "\n")]='\0';

    if(str[i]=='\0'){
        valid=0;
    }

    for(; str[i]!='\0'; i++){
        if(isdigit((unsigned char)str[i])){
            continue;
        }
        else if(str[i]=='.' && dot==0){
            dot=1;
        }
        else{
            valid=0;
            break;
        }
    }

    if(valid){
        printf("%s is valid\n", str);
    }else{
        printf("%s not valid", str);
    }
    return 0;
}*/

// Recognize keywords and identifiers

/*#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char str[100];
    int i, valid = 1;

    printf("Enter a word: ");
    fgets(str, sizeof(str), stdin);

    str[strcspn(str, "\n")] = '\0';

    if (!isalpha((unsigned char)str[0]) && str[0] != '_')
        valid = 0;

    for (i = 1; str[i] != '\0'; i++) {
        if (!isalnum((unsigned char)str[i]) && str[i] != '_') {
            valid = 0;
            break;
        }
    }

    if (!valid) {
        printf("Invalid identifier.\n");
    }
    else if (
        strcmp(str, "int") == 0 ||
        strcmp(str, "float") == 0 ||
        strcmp(str, "for") == 0 ||
        strcmp(str, "do") == 0 ||
        strcmp(str, "while") == 0 ||
        strcmp(str, "return") == 0 ||
        strcmp(str, "continue") == 0 ||
        strcmp(str, "main") == 0
    ) {
        printf("%s is a keyword.\n", str);
    }
    else {
        printf("%s is an identifier.\n", str);
    }

    return 0;
}*/


#include <stdio.h>
#include <string.h>

int main() {
    char str[500];
    int i, state = 0;

    /*
       state = 0 : Normal code
       state = 1 : Single-line comment
       state = 2 : Multi-line comment
       state = 3 : String literal
       state = 4 : Character literal
    */

    printf("Enter source code (Ctrl+D to finish):\n");

    while (fgets(str, sizeof(str), stdin) != NULL) {

        for (i = 0; str[i] != '\0'; i++) {

            if (state == 0) {

                if (str[i] == '/' && str[i+1] == '/') {
                    state = 1;
                    break;
                }

                else if (str[i] == '/' && str[i+1] == '*') {
                    state = 2;
                    i++;
                }

                else if (str[i] == '"') {
                    state = 3;
                    putchar(str[i]);
                }

                else if (str[i] == '\'') {
                    state = 4;
                    putchar(str[i]);
                }

                else {
                    putchar(str[i]);
                }
            }

            else if (state == 1) {
                break;
            }

            else if (state == 2) {

                if (str[i] == '*' && str[i+1] == '/') {
                    state = 0;
                    i++;
                }
            }

            else if (state == 3) {
                putchar(str[i]);

                if (str[i] == '\\' && str[i+1] != '\0') {
                    putchar(str[++i]);
                }
                else if (str[i] == '"') {
                    state = 0;
                }
            }

            else if (state == 4) {
                putchar(str[i]);

                if (str[i] == '\\' && str[i+1] != '\0') {
                    putchar(str[++i]);
                }
                else if (str[i] == '\'') {
                    state = 0;
                }
            }
        }

        if (state == 1) {
            state = 0;
            putchar('\n');
        }
        else if (state == 2) {
            putchar('\n');
        }
    }

    return 0;
}