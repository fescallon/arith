#include <stdlib.h>
#include <stdio.h>

#include "arithio.h"
#include "longmath.h"


int main(int argc, char **argv) {
    if (argc < 2) {
        fputs(USAGE, stderr);
        return 1;
    }

    size_t count = (size_t)argc;

    long res = 0;
    char mode;
    switch(mode = get_mode(count, argv)) {
        case 'm':
            print_res((double)(add_args(count, argv, 2) / (argc - 2.)));
            return 0;

        // S: implicit s mode 
        case 'S':
        case 's':
            res = mode == 'S' ? add_args(count, argv, 1) :
                                add_args(count, argv, 2);
            break;

        case 'p':
            res = mul_args(count, argv, 2);
            break;

        case 'h':
            printf("%s", HELP);
            return 0;

        default:
            fputs(USAGE, stderr);
            return 1;
    }

    print_res(res);

    return 0;
}

