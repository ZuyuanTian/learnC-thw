#include<stdarg.h>
#include<stdlib.h>
#include<stdio.h>
#include"dbg.h"

#define MAX_BUF_STR 100
#define MAX_BUF_DIG 20

char *number_to_s(int number, char *str){
    if(number < 0 ){
        number = -1 * number;
        *str = '-';
        str++;
    }
    int dig = number % 10;
    number = number/10;
    if(number != 0)
        str = number_to_s(number, str);
    *str = (char)(dig + '0');
    str++;
    *str = '\0';
    return str;
    
}

int my_prtf(char *fmt, ...){
    va_list ap;
    va_start(ap,fmt);
    
    int rc;

    int i = 0;
    char c;
    while((c = fmt[i]) != '\0'){
        if(c == '%')
            switch (fmt[++i])
            {
            case 'd':
                int number = va_arg(ap,int);
                char *a_number = calloc(MAX_BUF_DIG,1);
                number_to_s(number, a_number);
                rc = fputs(a_number, stdout);
                check(rc > 0, "Faile to read integer");
                free(a_number);
                break;
            case 'c':
                char ch = (char)va_arg(ap, int);
                rc = fputc(ch, stdout);
                check(rc > 0, "Fail to read char");
                break;
            case 's':
                char *str = va_arg(ap, char *);
                rc = fputs(str, stdout);
                check(rc > 0, "Fail to read string");
                break;
            default:
                sentinel("only support integer\\char\\string");
            }
        else
            fputc(fmt[i],stdout);
    i++;
    }
    return 0;

error:
    return -1;
}

int main(){
    char *str = "this is a string";
    int number = -12345;
    char c = 'C'; 
    my_prtf("a string: %s\na number: %d\na char: %c\n", str, number, c);
    
    return 0;
}