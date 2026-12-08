# arith - repeated arithmetic operations

## Summary

`arith` is a simple CLI tool that takes an arbitrary number of arguments and
repeatedly applies an arithmetic operation on them. This is useful when working
with a many numbers you need to type in manually: with `arith`, you can type
the values without having to constantly type the operator in between.

```sh
$ arith 95 91 8 64
= 258
```

## Operations

### Addition

`arith [-s] x_1 ... x_n` returns $\sum_{i = 1}^n x_i$.

### Multiplication

`arith -p x_1 ... x_n` returns $\prod_{i = 1}^n x_i$.

### Arithmetic mean

`arith -m x_1 ... x_n` returns $\frac{1}{n} \sum_{i = 1}^n x_i$.

Currently, arith only supports integers as arguments.
