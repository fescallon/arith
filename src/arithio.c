#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <math.h>

const char USAGE[] =
    "usage: arith [-s | -m | -p] INT ...\n"
    "Type \"arith -h\" for more.\n";

const char HELP[] =
    "usage: arith [-s | -m | -p] INT ...\n"
    "       arith -h\n\n"
    "Options:\n"
    "-s     Sum (default if mode is not specified)\n"
    "-m     Arithmetic mean\n"
    "-p     Product\n"
    "-h     Display this help message\n";

static int isnum(char *str) {
    int len = strlen(str);
    if (!len) return 0;
    if (!(*str == '-' || isdigit(*str))) return 0;
    for (int i = 1; i < len; ++i) {
        if (!isdigit(str[i])) return 0;
    }
    return 1;
}

char get_mode(int argc, char **argv) {
    char *mode = argv[1];
    if (argc < 2 || isnum(mode)) return 'S';
    if (strlen(mode) != 2) return -1;
    return mode[1];
}

long long_of_arg(const char *arg) {
    char *endptr;

    errno = 0;
    long n = strtol(arg, &endptr, 10);

    if (arg[0] == '\0' || endptr[0] != '\0' || errno) {
        fprintf(stderr, "Could not convert argument \"%s\".\n", arg);
        if (!errno) errno = EINVAL;
        return 0;
    }
    errno = 0;
    return n;
}

void print_resl(long l) {
    printf("= %ld\n", l);
}

void print_resd(double d) {
    const double EPSILON = 1E-5;
    double intpart = (double) ((long) d);

    if (fabs(d - intpart) < EPSILON) {
        print_resl((long) d);
    } 
    else printf("= %.4g\n", d);
}

