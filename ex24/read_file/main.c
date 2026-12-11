#include<stdio.h>
#include<stdlib.h>
#include "dbg.h"

char *read_file(FILE *file,int size, char *str){
    int i = 0;
    while(fscanf(file,"%c",str+i) > 0){ //EOF is nagative and NULL is 0
        i++;
    }
    str[i] = '\0';
    return str;
}

int main(int argc, char *argv[]){
    
    check(argc == 3, "Usage: ./ex24 file_path file_size(in unit of Byte)");
    int size = 0;
    size = atoi(argv[2]);
    check(size >= 0, "please enter the correct size as the 3rd argument");
   
    FILE *fp = fopen(argv[1], "r+");
    char *file_content = calloc(size,1);
    read_file(fp,size,file_content);
    printf("file content:\n%s\n", file_content);

    return 0;

error:
    return -1;

}