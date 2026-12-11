#include <stdio.h>
#include <stdlib.h>
#include "dbg.h"
#include <ctype.h>

#define MAX_DATA 100

typedef enum EyeColor {
    BLUE_EYES, GREEN_EYES, BROWN_EYES,
    BLACK_EYES, OTHER_EYES
} EyeColor;

const char *EYE_COLOR_NAMES[] = {
    "Blue", "Green", "Brown", "Black", "Other"
};

typedef struct Person {
    int age;
    char first_name[MAX_DATA];
    char last_name[MAX_DATA];
    EyeColor eyes;
    float income;
} Person;

void rm_space(char *str){
    int read = 0;
    int write = 0;
    while (str[read]!='\0'){
        if(!isspace(str[read])){
            str[write] = str[read];
            write++;
        }
        read++;
    }
    str[write] = '\0';
}

int main(int argc, char *argv[])
{
    Person you = {.age = 0};
    int i = 0;
    char *in = NULL;

    printf("What's your First Name? ");
    in = fgets(you.first_name, MAX_DATA-1, stdin);
    rm_space(you.first_name);
    check(in != NULL, "Failed to read first name.");

    printf("What's your Last Name? ");
    in = fgets(you.last_name, MAX_DATA-1, stdin);
    rm_space(you.last_name);
    check(in != NULL, "Failed to read last name.");

    printf("How old are you? ");
    char age[5];
    fgets(age, 4, stdin);
    you.age = atoi(age);
    check(you.age > 0, "You have to enter a number.");

    printf("What color are your eyes:\n");
    for(i = 0; i <= OTHER_EYES; i++) {
        printf("%d) %s\n", i+1, EYE_COLOR_NAMES[i]);
    }
    printf("> ");

    char eye_label[3];
    //number + \n + \0
    fgets(eye_label, 3, stdin);
    int eyes = atoi(eye_label);
    check(eyes > 0, "You have to enter a number.");

    you.eyes = eyes - 1;
    check(you.eyes <= OTHER_EYES && you.eyes >= 0, "Do it right, that's not an option.");

    printf("How much do you make an hour? ");
    char income[9];
    fgets(income, 9, stdin);
    you.income = atof(income);
    check(you.income > 0, "Enter a floating point number.");

    printf("----- RESULTS -----\n");

    printf("First Name: %s\n", you.first_name);
    printf("Last Name: %s\n", you.last_name);
    printf("Age: %d\n", you.age);
    printf("Eyes: %s\n", EYE_COLOR_NAMES[you.eyes]);
    printf("Income: %f\n", you.income);

    return 0;
error:
    return -1;
}