# A `case` after `default` is parsed as an ordinary identifier

```c
int main(void)
{
    switch(2)
    {
        default: return 1;
        case 2: return 0;
    }
    return 2;
}
```

Expected exit `0`. Compilation fails with `case is not a defined symbol`. `default` need not be the last label.

[`cc_core.c`](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L2613-L2629) parses the rest of the body as ordinary statements after `default`. A related symptom: changing `case 2:` to a second `default:` is accepted and emits a goto label named `default` instead of diagnosing the duplicate.

Reproduced on x86 and amd64 at f8333dc.
