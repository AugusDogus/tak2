#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BF8F8(char*);
void fn_801B9010(void*, int);            // file seek
}
// Stream seek (0: from the current position, 1: from the end, otherwise absolute).
extern "C" int fn_801BF954(char* s, int off, int whence)
{
    fn_801BF8F8(s);
    switch (whence) {
    case 0: {
        int p = F(int, s, 0x10) + off;
        if (p > F(int, s, 0xc)) return 0;
        F(int, s, 0x10) = p;
        break;
    }
    case 1: {
        int p = F(int, s, 0xc) + off;
        if (p > F(int, s, 0xc) || p < 0) return 0;
        F(int, s, 0x10) = p;
        break;
    }
    case 2:
    default:
        if (off < 0 || off > F(int, s, 0xc)) return 0;
        F(int, s, 0x10) = off;
        break;
    }
    if (!F(void*, s, 0)) fn_801B9010(F(void*, s, 0x14), F(int, s, 0x10));
    return 1;
}
