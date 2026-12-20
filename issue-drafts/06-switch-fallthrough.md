# Falling off the last case can loop forever in a switch without `default`

```c
int main(void)
{
    switch(1)
    {
        case 1: ;
    }
    return 0;
}
```

Expected exit `0`. The program compiles but never exits. Run the resulting binary under `timeout 2` to reproduce safely.

The case label is immediately followed by the dispatch table. The comparison succeeds again and jumps straight back to the case. [`cc_core.c`](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L2628-L2636) only emits the jump past the table when a `default` is present.

Related to #130, but this is a runtime loop, not a parse error.

Reproduced on x86 and amd64 at f8333dc.
