// ppcdiff-run: PPC_ARGS=a1=0x90000000,a2=0x5000000,a3=1,a4=2 PPC_POKE=0x80405F30=0x92000000,0x92000008=0,0x80405F34=0
// ppcdiff-run: PPC_ARGS=a1=0x90000000,a2=0x4000150,a3=1,a4=2 PPC_POKE=0x80405F30=0x92000000,0x92000008=0x92100000,0x80405F34=0x92200000,0x92200008=0
// ppcdiff-run: PPC_ARGS=a1=0x90000000,a2=0x4000080,a3=1,a4=2 PPC_POKE=0x80405F30=0x92000000,0x92000008=0,0x80405F34=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80405F30; extern char* lbl_80405F34; extern int lbl_80405F2C; extern int lbl_8040563C; extern int lbl_803A6AD4;
void fn_801BA518(void*, unsigned, unsigned); void fn_801BAD28(void*, int);
}
// Create a heap object over [base, base+size): takes a header from the free list, links it into
// the heap list, and registers the region in chunks of at most 64 MB.
extern "C" char* fn_801B9F00(unsigned base, unsigned size, int a, int b) {
    char* h = lbl_80405F30;
    if (!h) asm volatile (".long 1");
    unsigned p = base;
    unsigned rem = size;
    lbl_80405F30 = F(char*, h, 8);
    char* t = lbl_80405F34;
    if (t) {
        while (F(char*, t, 8)) t = F(char*, t, 8);
        F(char*, t, 8) = h;
    } else {
        lbl_80405F34 = h;
    }
    F(int, h, 0xc) = a;
    F(int, h, 8) = 0;
    F(int, h, 0x18) = b;
    F(unsigned, h, 0x10) = base;
    F(unsigned, h, 0x14) = size;
    if (rem) {
        do {
            unsigned chunk = rem;
            if (rem > 0x4000000) chunk = 0x4000000;
            fn_801BA518(h, p, chunk);
            rem -= chunk;
            if (rem == 0) break;
            p += chunk;
            p += 0x100;
            if (rem > 0xff) {
                rem -= 0x100;
                if (rem <= 0x3b) rem = 0;
            } else {
                rem = 0;
            }
        } while (rem != 0);
    }
    F(int, h, 0x20) = lbl_8040563C;
    F(int, h, 0x1c) = lbl_803A6AD4;
    if (!lbl_80405F2C) lbl_80405F2C = (int)h;
    fn_801BAD28(h, 0);
    return h;
}
