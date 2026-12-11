#include "ex.h"

static int special_value = 10;

int pass_value(int value, int new_value){
    value = new_value;
    return new_value;
}

int pass_ref(int *value, int *new_value){
    *value = *new_value;
    return *new_value;
}

int *access_special(void){
    return &(special_value); 
}

int check_special(void){
    return special_value;
}

