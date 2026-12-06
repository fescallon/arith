#ifndef ARITHIO_H
#define ARITHIO_H

extern const char USAGE[];

extern const char HELP[];

int isnum(char *str);

char get_mode(int argc, char **argv);

long long_of_arg(const char *arg);

void print_resl(long l);

void print_resd(double d);

#define print_res(r) _Generic((r), long: print_resl, double: print_resd)(r)


#endif

