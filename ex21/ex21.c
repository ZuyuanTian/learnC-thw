#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>

void show(const char *type, intmax_t min, intmax_t max, size_t bits)
{
    printf("%s: min=%" PRIdMAX ", mxa=%" PRIdMAX ", bit =%zu\n",
           type, min, max, bits);
}

int main(void)
{
    show("int16_t", INT16_MIN, INT16_MAX,
         sizeof(int16_t) * CHAR_BIT);

    show("int_least16_t", INT_LEAST16_MIN, INT_LEAST16_MAX,
         sizeof(int_least16_t) * CHAR_BIT);

    show("int_fast16_t", INT_FAST16_MIN, INT_FAST16_MAX,
         sizeof(int_fast16_t) * CHAR_BIT);

    return 0;
}