#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <getopt.h>
#include <unistd.h>
#include <math.h>
#include <ctype.h>

char *const USAGE = "Usage: arith [-MODE] x1 x2 x3 ... xn for integers xi. Type \"arith -h\" for more.\n";
char *const HELP = "Usage: arith [-MODE] x1 x2 x3 ... xn for integers xi.\n"
                    "Modes\n"
                    "-s/(empty): sum\n"
                    "-m: arithmetic mean\n"
                    "-p: product\n";

int isnumber(char *str) {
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
    if (argc < 2 || isnumber(mode)) return 'S';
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


void print_mean(long sum, long cnt) {
    double mean = sum / (cnt - 2.);
    const double EPSILON = 1E-5;
    double mean_intpart = (double) ((long) mean);
    if (fabs(mean - mean_intpart) < EPSILON)
        printf("= %ld\n", (long) mean);
    else printf("= %.3f\n", mean);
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
            res = add_args(argc, argv, 2);
            print_mean(res, argc);
            break;

        // capital S: mode implicit
        case 'S':
        case 's':
            res = mode == 'S' ? add_args(argc, argv, 1) :
                                add_args(argc, argv, 2);
            printf("= %ld\n", res);
            break;
        case 'p':
            res = mul_args(argc, argv, 2);
            printf("= %ld\n", res);
            break;
        case 'h':
            printf("%s", HELP);
            break;

        default:
            printf("%s", USAGE);
            return 1;
    }
    return 0;
}

