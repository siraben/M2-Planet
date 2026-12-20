# Adding 1 to a pointer comparison scales the 1 as a pointer offset

```c
int main(void)
{
    int n;
    int* p = &n;
    int* q = p;
    return (p == q) + 1;
}
```

Expected exit `2` because `p == q` has type `int` and value `1`. Actual exit `5` on x86 and `9` on amd64.

The comparison produces `1`, but the next addition still treats it as an `int*`. On amd64 the generated code multiplies the literal `1` by 8 immediately after `sete` and `movzx`.

Reproduced on x86 and amd64 at f8333dc.
