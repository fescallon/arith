# arith - repeated arithmetic operations

## Summary

arith is a simple CLI tool that takes an arbitrary number of arguments and repeatedly applies an arithmetic operation on them.

## Operations

### Addition

`arith x_1 ... x_n` returns $\sum_{i = 1}^n x_i$.

### Multiplication

`arith -p x_1 ... x_n` returns $\prod_{i = 1}^n x_i$.

### Arithmetic mean

`arith -m x_1 ... x_n` returns $\frac{1}{n} \sum_{i = 1}^n x_i$.

Currently, arith only supports integers as arguments.
