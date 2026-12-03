#include <stdio.h>

int main(int argc, char *argv[])
{
    int i = 0;
     
    // go through each string in argv
    // why am I skipping argv[0]?
    for(i = 0; i < argc; i++, argv++) {
        printf("arg %d: %s\n", i, *(argv));
    }
    

    // let's make our own array of strings
    char *states[] = {
        "California", "Oregon",
        NULL, "Texas"
    };
    int num_states = sizeof(states)/sizeof(char*);

    for(i = 0; i < num_states; i++) {
        printf("state %d: %s\n", i, states[i]);
        if(states[i] == NULL)
            break;
    }

    argv[2] = states[3];
    states[1] = argv[0];

    printf("state1=arg0:%s\n",states[1]);
    printf("arg2=states3:%s\n",argv[2]);
 
    return 0;
}
