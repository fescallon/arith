#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

#include "arithio.h"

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

long add_args(size_t argc, char **argv, unsigned start) {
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

long mul_args(size_t argc, char **argv, unsigned start) {
    return perform_op(argc, argv, start, mul, mul_overflows, 1);
}

