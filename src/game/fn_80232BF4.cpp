// ppcdiff-run: PPC_FEWVALS=2
extern "C" void fn_80232BF4(struct H*, unsigned);static inline unsigned short S16(unsigned short v) { return (unsigned short)((v >> 8) | (v << 8)); }
static inline unsigned S32(unsigned v) { return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24); }
struct H { unsigned short flags; unsigned short n; unsigned arr[1]; };
extern "C" void fn_80232BF4(H* h, unsigned base)
{
    unsigned out[8];
    unsigned short n = S16(h->n);
    unsigned short fl = S16(h->flags);
    h->n = n;
    h->flags = fl;
    for (int i = 0; i < n; i++)
        h->arr[i] = S32(h->arr[i]) + base;
    unsigned f = h->flags;
    int cnt = 0;
    for (int i = 0; i < 8; i++) {
        if (f & 1)
            cnt++;
        f >>= 1;
    }
    unsigned* p2 = h->arr + h->n;
    for (int i = 0; i < cnt; i++)
        p2[i] = S32(p2[i]) + base;
    unsigned* src = h->arr + h->n;
    unsigned fl2 = h->flags;
    for (int i = 0; i < 8; i++) {
        unsigned v = 0;
        if (fl2 & 1)
            v = *src++;
        out[i] = v;
        fl2 >>= 1;
    }
    unsigned* q = out;
    do {
        H* c = (H*)*q;
        q++;
        if (c)
            fn_80232BF4(c, base);
    } while (q <= out + 7);
}
