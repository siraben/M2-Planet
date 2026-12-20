# Pointer arithmetic drops the scale factor for enum constants and `sizeof`

```c
enum { ONE = 1 };
int main(void)
{
    int a[2];
    int* p = a;
    return (p + ONE) != (p + 1);
}
```

Expected exit `0`; actual exit `1`. On amd64 `p + ONE` adds one byte while `p + 1` adds eight.

The same thing happens with `sizeof` versus a temporary holding its value:

```c
int main(void)
{
    int a[10];
    int* p = a;
    int step = sizeof(int);
    return (p + sizeof(int)) != (p + step);
}
```

This also exits `1` instead of `0`. The [constant](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L994) and [sizeof](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L1931) paths emit the number without resetting the expression type left by `p`.

Reproduced on x86 and amd64 at f8333dc.
