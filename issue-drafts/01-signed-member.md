# `p->c` zero-extends a signed character that `s.c` sign-extends

Two ways of reading the same member produce different values.

```c
struct foo { signed char c; };

int main(void)
{
    struct foo f;
    struct foo* p = &f;
    f.c = -3;
    if(f.c != -3) return 1;
    if(p->c != -3) return 2;
    return 0;
}
```

Expected exit `0`. The program exits `2`: `f.c` is `-3`, but `p->c` is `253`.

On amd64 the first load uses `movsx` and the second uses `movzx`. In [`cc_core.c`](https://github.com/oriansj/M2-Planet/blob/f8333dcfd5155b60e51199fdb53f7f08ea2f72d2/cc_core.c#L1233-L1254), `postfix_expr_arrow` takes signedness from the member layout record rather than the declared type.

Reproduced on x86 and amd64 at f8333dc.
