# Pointer assignment expressions lose their pointer type

```c
int main(void)
{
    int a[2];
    int* p;
    return ((p = a) + 1) != (a + 1);
}
```

Expected exit `0`: both expressions should produce `&a[1]`. Actual exit `1`. On amd64 only the right-hand addition scales the offset by `sizeof(int)`.

[`cc_core.c`](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L2220-L2231) unconditionally sets `current_target` to `integer` after the store. The assignment expression should have the type of its left operand. This uses a local array, not a global one.

Reproduced on x86 and amd64 at f8333dc.
