# Compound assignment loads the wrong width or signedness for narrow integers

```c
int main(void)
{
    unsigned char b = 255;
    b /= 3;
    return b != 85;
}
```

Expected exit `0`; actual exit `1`. `b` becomes `0` instead of `85`. On amd64 `movsx` reads `255` as `-1` before the division.

For a `short`, the load instead includes adjacent elements. This also exits `1` instead of `0`:

```c
int main(void)
{
    short a[4];
    a[0] = 12;
    a[1] = 1;
    a[2] = 0;
    a[3] = 0;
    a[0] /= 3;
    return a[0] != 4;
}
```

[`cc_core.c`](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L2240-L2262) distinguishes a byte from a full register, but not signed from unsigned bytes or shorts from full words. Both programs check the stored object, not the value returned by the assignment.

Reproduced on x86 and amd64 at f8333dc.
