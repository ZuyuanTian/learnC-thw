#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>    //PRIdMAX
#include <limits.h>      //Char bits


// intmax_t: ensure the number can be contained
// PRIdMAX: ensure the max number can be print in the correct format
void print_info(const char *type, intmax_t min, intmax_t max, size_t bits)
{
    printf("%s: min=%" PRIdMAX ", mxa=%" PRIdMAX ", bit =%zu\n",
           type, min, max, bits);
}

int main(void)
{
    print_info("int16_t", INT16_MIN, INT16_MAX,
         sizeof(int16_t) * CHAR_BIT);

    print_info("int_least16_t", INT_LEAST16_MIN, INT_LEAST16_MAX,
         sizeof(int_least16_t) * CHAR_BIT);

    print_info("int_fast16_t", INT_FAST16_MIN, INT_FAST16_MAX,
         sizeof(int_fast16_t) * CHAR_BIT);

    return 0;
}