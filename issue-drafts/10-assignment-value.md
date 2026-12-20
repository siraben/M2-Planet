# A narrow assignment returns the value before conversion

```c
int main(void)
{
    unsigned char b;
    int n = 256;
    int result = (b = n);
    if(b != 0) return 1;
    if(result != 0) return 2;
    return 0;
}
```

Expected exit `0`; actual exit `2`. The byte correctly stores `0`, but the assignment expression yields `256`. The value of the expression should be the value after conversion to the destination type.

The same distinction matters for compound assignment. This stores `255` but yields `-1`, so it also exits `2`:

```c
int main(void)
{
    unsigned char b = 0;
    int result = (b -= 1);
    if(b != 255) return 1;
    if(result != 255) return 2;
    return 0;
}
```

Reproduced on x86 and amd64 at f8333dc.
