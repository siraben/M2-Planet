# `a + 1` advances one byte for a global array of `int`

```c
int a[3] = { 4, 7, 10 };

int main(void)
{
    int* p = a;
    return (a + 1) != (p + 1);
}
```

Expected exit `0`: both expressions should point to `a[1]`. Actual exit `1`. The amd64 output scales the offset by 8 for `p + 1` but adds just 1 for `a + 1`.

The compiler loads the global array's storage address but does not carry the pointer-to-element type into the addition. Unlike #175, this requires no array of pointers.

Reproduced on x86 and amd64 at f8333dc.
