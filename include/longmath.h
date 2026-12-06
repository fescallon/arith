#ifndef LONGMATH_H
#define LONGMATH_H

#include <stdlib.h>

long perform_op(size_t argc, char **argv, unsigned start, void (*op)(long*, long), 
                int (*of_detect)(long, long), long init);

int sign(long x);

void add(long *a, long b); 

int sum_overflows(long res, long n);

long add_args(size_t argc, char **argv, unsigned start);

void mul(long *a, long b);

int mul_overflows(long res, long n);

long mul_args(size_t argc, char **argv, unsigned start);

#endif

