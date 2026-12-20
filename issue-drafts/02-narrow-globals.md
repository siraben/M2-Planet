# Reads of signed globals and local statics use a full register

```c
signed char g;

int main(void)
{
    g = -1;
    return g != -1;
}
```

Expected exit `0`; actual exit `1`. On amd64 the store writes one byte, but the read uses `mov_rax,[rax]` and returns `255` instead of `-1`.

A block-scope `static` has the same problem. This also exits `1`:

```c
int main(void)
{
    static short s;
    s = -1234;
    return s != -1234;
}
```

[`cc_core.c`](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L1041-L1045) selects the declared load width for locals and arguments but not globals or statics. Neither example uses `++` or `--`.

Reproduced on x86 and amd64 at f8333dc.
