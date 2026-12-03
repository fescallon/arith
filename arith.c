#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <getopt.h>
#include <unistd.h>
#include <math.h>
#include <ctype.h>

const char *const USAGE =
    "usage: arith [-mode] INT ...\n"
    "Type \"arith -h\" for more.\n";

const char *const HELP =
    "usage: arith [-s | -m | -p] INT ...\n"
    "       arith -h\n\n"
    "Options:\n"
    "-s     Sum (default if mode is not specified)\n"
    "-m     Arithmetic mean\n"
    "-p     Product\n"
    "-h     Display this help message\n";

int isnum(char *str) {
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


long perform_op(int argc, char **argv, unsigned start, void (*op)(long*, long), 
                int (*of_detect)(long, long), long init) {
    if (start >= argc) return 0;
    long res = init;
    for (int i = start; i < argc; ++i) {

        long n = long_of_arg(argv[i]);
        if (errno) return 0;

        int of = of_detect(res, n);
        if (of == 1) {
            fprintf(stderr, "Long int overflow\n");
            exit(1);
        }
        if (of == -1) {
            fprintf(stderr, "Long int underflow\n");
            exit(1);
        }
        op(&res, n);

    }
    return res;

}


int sign(long x) {
    return x < 0 ? -1 : 1;
}

void add(long *a, long b) {
     *a += b;
}

int sum_overflows(long res, long n) {
    if (sign(res) != sign(n)) return 0;
    if (res > 0 && n > LONG_MAX - res) return 1;
    if (res < 0 && n < LONG_MIN - res) return -1;
    return 0;
}

long add_args(int argc, char **argv, unsigned start) {
    return perform_op(argc, argv, start, add, sum_overflows, 0);
}

void mul(long *a, long b) {
     *a *= b;
}


int mul_overflows(long res, long n) {
    int of_type = sign(res) == sign(n) ? 1 : -1;
    res = labs(res);
    n = labs(n);

    return n > LONG_MAX / res ? of_type : 0;

}

long mul_args(int argc, char **argv, unsigned start) {
    return perform_op(argc, argv, start, mul, mul_overflows, 1);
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
    else printf("= %.4f\n", d);
}


void mean(long sum, long cnt) {
    print_resd(sum / (cnt - 2.));
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("%s", USAGE);
        return 1;
    }
    long res = 0;
    char mode;
    switch(mode = get_mode(argc, argv)) {
        case 'm':
            mean(add_args(argc, argv, 2), argc);
            return 0;

        // S: implicit s mode 
        case 'S':
        case 's':
            res = mode == 'S' ? add_args(argc, argv, 1) :
                                add_args(argc, argv, 2);
            break;

        case 'p':
            res = mul_args(argc, argv, 2);
            break;

        case 'h':
            printf("%s", HELP);
            return 0;

        default:
            printf("%s", USAGE);
            return 1;
    }

    print_resl(res);

    return 0;
}

