#include <stdio.h>
#include "ex.h"

int main(int argc,char *argv[]){
    int value, new_value;
    value = 10;
    new_value = 99;

    int target1 = pass_value(value, new_value);
    printf("the value:%d should be changed to new_value:%d.\n now the pass_value() give the value of %d.\n", value, target1, value);
    int target2 = pass_ref(&value,&new_value);
    printf("the value:%d should be changed to new_value:%d.\n now the pass_ref() give the value of %d.\n", value, target2, value);

    int *special_value;
    special_value = access_special();
    printf("special value is originally: %d, with address %p.\n", *special_value, (void *)special_value);
    *special_value = new_value;
    printf("now the special value is: %d, with address %p.\n", check_special(), (void *)access_special());

    

    return 0;
}