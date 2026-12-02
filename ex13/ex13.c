#include <stdio.h>

int main(int argc, char *argv[])
{
    if(argc == 1) {
        printf("ERROR: You need at least one argument.\n");
        // this is how you abort a program
        return 1;
    }

    for(int n_words = 1; n_words < argc; n_words++) {
        char letter;
        int i;
        for(i = 0; argv[n_words][i] != '\0'; i++){
            if(argv[n_words][i] >= 'A' && argv[n_words][i] <= 'Z')
                argv[n_words][i] += 32;
        }
        for(i = 0, letter = argv[n_words][i]; letter != '\0'; i++, letter = argv[n_words][i]) {
            switch(letter) {
                case 'a':
                    printf("%d: 'A'\n", i);
                    break;

                case 'e':
                    printf("%d: 'E'\n", i);
                    break;

                case 'i':
                    printf("%d: 'I'\n", i);
                    break;

                case 'o':
                    printf("%d: 'O'\n", i);
                    break;

                case 'u':
                    printf("%d: 'U'\n", i);
                    break;

                case 'y':
                    if(i > 2) {
                        // it's only sometimes Y
                        printf("%d: 'Y'\n", i);
                    }
                    break;
                    

                default:
                    printf("%d: %c is not a vowel\n", i, letter);
            }
        }
        
    }

    return 0;
}
