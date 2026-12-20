# Equality, bitwise and logical operators are grouped at the wrong precedence

```c
int main(void)
{
    return 0 == 1 < 2;
}
```

Expected `0 == (1 < 2)`, which is `0`. The program exits `1`, as if written `(0 == 1) < 2`.

The same issue affects these independent expressions:

| Expression | Expected | Actual |
| --- | --- | --- |
| `1 \| 1 ^ 1` | 1 | 0 |
| `1 \|\| 0 && 0` | 1 | 0 |

[`cc_core.c`](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L1722-L1852) groups equality with relational operators, and all bitwise and logical operators together. This is distinct from #143: no side effects or short-circuit evaluation are needed to reproduce it.

Reproduced on x86 and amd64 at f8333dc.
