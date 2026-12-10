#include "ex.h"

static int special_value = 10;

int pass_value(int value){
    int new_value = value * 2;
    return new_value;
}

int pass_ref(int *ref){
    *ref = *ref * 2;
    return *ref;
}

int *acces_special(void){
    return &(special_value); 
}

int check_special(int *special_addr){
    return *special_addr;
}

