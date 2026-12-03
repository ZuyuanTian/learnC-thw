#include <stdio.h>

void print_info(int *ages, char **names, int num){
    for(int i = 0; i < num; i++){
        printf("%s is %d years old.\n", names[i], ages[i]);
    }
}
int main(int argc, char *argv[])
{
    // create two arrays we care about
    int ages[] = {23, 43, 12, 89, 2};
    char *names[] = {
        "Alan", "Frank",
        "Mary", "John", "Lisa"
    };

    // safely get the size of ages
    int count = sizeof(ages) / sizeof(int);
    int i = 0;
    
    //use function to print 
    printf("function output\n");

    print_info(ages, names, count);
    
    printf("---\n");
    // use while loop to print 
    printf("print with while loop.\n");

    while(i < count){
        printf("%s is %d years old (print with while loop).\n", 
                *(names+i), *(ages+i));
        i++;
    }
    printf("---\n");
    // first way using indexing
    for(i = count - 1; i >= 0; i--) {
        printf("%s has %d years alive.\n",
                *(names+i), *(ages+i));
    }

    printf("---\n");

    // setup the pointers to the start of the arrays
    int *cur_age = ages;
    char **cur_name = names;
    //cur_age = (void*)*names;

    // second way using pointers
    for(i = 0; i < count; i++) {
        printf("%s(at address %p)is %d(at address %p) years old.\n",
                cur_name[i], cur_name+i, cur_age[i], cur_age+i);
    }

    printf("---\n");

    // third way, pointers are just arrays
    for(i = 0; i < count; i++) {
        printf("%s is %d years old again.\n",
                cur_name[i], cur_age[i]);
    }

    printf("---\n");

    // fourth way with pointers in a stupid complex way
    for(cur_name = names, cur_age = ages;
            (cur_age - ages) < count;
            cur_name++, cur_age++)
    {
        printf("%s lived %d years so far.\n",
                *cur_name, *cur_age);
    }

    return 0;
}
