# `continue` inside a switch loses the enclosing loop

```c
int main(void)
{
    int i;
    for(i = 0; i < 2; i = i + 1)
    {
        switch(i)
        {
            case 0: continue;
            default: break;
        }
        return i != 1;
    }
    return 2;
}
```

Expected: skip the first iteration, then return `0` when `i` is `1`. Instead compilation stops at `continue` with `Not inside of a loop`.

Entering a switch should change the `break` target but preserve the enclosing loop's `continue` target. [`cc_core.c`](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L2560) clears it.

Reproduced on x86 and amd64 at f8333dc.
