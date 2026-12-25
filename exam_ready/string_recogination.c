/*Design a C program that can recognize a given string such as ’a’, ’a*b+’, and ’abb’. The
program can recognize the given string under the given regular expressions.*/

/*#include <stdio.h>
#include <string.h>

int main(){
    char s[100];
    int state=0, i=0, valid=0;

    printf("ENter a string:\n");
    fgets(s, sizeof(s), stdin);

    s[strcspn(s, "\n")]='\0';

    while(s[i]!='\0'){
        char c=s[i];

        switch(state){
            case 0:
                if(c=='a'){
                    state=1;
                }
                else if(c=='b'){
                    state=2;
                }
                else{
                    state=3;
                }
                break;

            case 1:
                if(c=='a'){
                    state=1;
                }
                else if(c=='b'){
                    state=2;
                }
                else{
                    state=3;
                }
                break;
            
            case 2:
                if(c=='b'){
                    state=2;
                }
                else{
                    state=3;
                }
                break;

            case 3:
                valid=0;
                break;

        }
        if(state==3){
            valid=0;
            break;
        }
        i++;
    }

    if(valid){
        if(strcmp(s, "abb")==0){
            printf("%s is accepted through abb\n",s);

        }
        else if(state==0 || state==1){
            printf("%s accepted through a*\n",s);
        }
        else if(state==2){
            printf("%s is accepted through a*b+\n",s);
        }
    }else{
        printf("%s not accepted\n");
    }
    return 0;

}*/

// Write a program to recognize string under rule „a+b*c+


/*#include <stdio.h>
#include <string.h>

int main(){
    char s[100];
    int i=0, len, valid=1;

    fgets(s, sizeof(s), stdin);
    s[strcspn(s, "\n")]=='\0';
    len=strlen(s);

    while(s[i]=='a'){
        i++;
    }

    if(s[i]!='b'){
        valid=0;
    }else{
        while(s[i]=='b'){
            i++;
        }
    }

    if(s[i]!='c'){
        valid=0;
    }else{
        while(s[i]=='c'){
            i++;
        }
    }

    if(i!=len){
        valid=0;
    }

    if(valid){
        printf("%s is accepted\n");
    }
    else{
        printf("not\n");
    }
}
*/
//  Write a program to recognize string under rule „a*b+c*


/*#include <stdio.h>
#include <string.h>

int main()
{
    char s[100];
    int i = 0;
    int len;
    int valid = 1;

    printf("Enter a string:\n");
    fgets(s, sizeof(s), stdin);

    s[strcspn(s, "\n")] = '\0';
    len = strlen(s);

    // Read zero or more a's
    while (s[i] == 'a')
        i++;

    // Read one or more b's
    if (s[i] != 'b')
        valid = 0;
    else
    {
        while (s[i] == 'b')
            i++;
    }

    // Read zero or more c's
    while (s[i] == 'c')
        i++;

    // Check whether the entire string was consumed
    if (i != len)
        valid = 0;

    if (valid)
        printf("%s is accepted\n", s);
    else
        printf("%s is not accepted\n", s);

    return 0;
}
*/