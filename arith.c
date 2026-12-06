#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <getopt.h>
#include <unistd.h>
#include <math.h>
#include <ctype.h>

static const char USAGE[] =
    "usage: arith [-s | -m | -p] INT ...\n"
    "Type \"arith -h\" for more.\n";

static const char HELP[] =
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

static char get_mode(int argc, char **argv) {
    char *mode = argv[1];
    if (argc < 2 || isnum(mode)) return 'S';
    if (strlen(mode) != 2) return -1;
    return mode[1];
}

static long long_of_arg(const char *arg) {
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


static long perform_op(size_t argc, char **argv, unsigned start, void (*op)(long*, long), 
                int (*of_detect)(long, long), long init) {
    if (start >= argc) return 0;
    long res = init;
    for (unsigned i = start; i < argc; ++i) {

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


static int sign(long x) {
    return x < 0 ? -1 : 1;
}

static void add(long *a, long b) {
     *a += b;
}

static int sum_overflows(long res, long n) {
    if (sign(res) != sign(n)) return 0;
    if (res > 0 && n > LONG_MAX - res) return 1;
    if (res < 0 && n < LONG_MIN - res) return -1;
    return 0;
}

static long add_args(size_t argc, char **argv, unsigned start) {
    return perform_op(argc, argv, start, add, sum_overflows, 0);
}

static void mul(long *a, long b) {
     *a *= b;
}


static int mul_overflows(long res, long n) {
    int of_type = sign(res) == sign(n) ? 1 : -1;
    res = labs(res);
    n = labs(n);

    return n > LONG_MAX / res ? of_type : 0;

}

static long mul_args(size_t argc, char **argv, unsigned start) {
    return perform_op(argc, argv, start, mul, mul_overflows, 1);
}

static void print_resl(long l) {
    printf("= %ld\n", l);
}

static void print_resd(double d) {
    const double EPSILON = 1E-5;
    double intpart = (double) ((long) d);

    if (fabs(d - intpart) < EPSILON) {
        print_resl((long) d);
    } 
    else printf("= %.4g\n", d);
}


#define print_res(r) _Generic((r), long: print_resl, double: print_resd)(r)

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

