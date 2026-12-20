# An unsigned assignment destination changes the arithmetic in `~0 / 2`

```c
int main(void)
{
    unsigned n;
    n = ~0 / 2;
    return n != 0;
}
```

Expected exit `0`: `~0` is the signed `int` value `-1` on these targets, so division by `2` produces `0` before conversion to `unsigned`. Actual exit `1`. The amd64 output uses `div` rather than `idiv`.

[`cc_core.c`](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L1146-L1155) promotes the unary operand with the previously active type. Here that type comes from the assignment destination, which is not an operand of `~`.

Reproduced on x86 and amd64 at f8333dc.
