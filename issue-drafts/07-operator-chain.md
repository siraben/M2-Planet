# A flat chain of additions can exhaust the compiler stack

An expression with no nested parentheses can crash the compiler. A reduced stack limit keeps the input small:

```sh
make M2-Planet CC=gcc
python3 -c 'print("int main(void) { return " + " + ".join(["1"] * 10000) + "; }")' > chain.c
(ulimit -s 256; ./bin/M2-Planet --architecture amd64 -f chain.c -o chain.M1)
```

On x86-64 Linux with the default `-O0` build at f8333dc, the compiler segfaults with a 256 KiB stack. The same command succeeds with a 512 KiB stack. The exact threshold depends on the build.

`additive_expr_stub_b` calls itself for each `+`. A left-associative chain should not require a stack frame per operator.
