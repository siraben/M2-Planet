# An unsigned shift count changes a signed right shift into a logical shift

```c
int main(void)
{
    int n = -8;
    unsigned count = 1;
    return (n >> count) != (n >> 1);
}
```

Expected exit `0`; actual exit `1`. On amd64 the first shift uses `shr` and the second uses `sar`. `n >>= count` also uses the logical shift.

This does not depend on choosing a particular result for right-shifting a negative integer. The two counts have the same value, and the promoted **left** operand determines the result type. Changing just the count's signedness should not change the instruction.

Reproduced on x86 and amd64 at f8333dc.
