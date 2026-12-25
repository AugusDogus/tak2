#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Seek stream entry e: whence 0 = relative to position, 1 = relative to end, 2 = absolute.
extern "C" int FileStream__Seek(char* e, int off, int whence) {
    if (!e) return 0;
    switch (whence) {
    case 0: {
        int np = F(int, e, 0x14) + off;
        if (np > F(int, e, 0x4)) return 0;
        F(int, e, 0x14) = np;
        break;
    }
    case 1: {
        int np = F(int, e, 0x4) + off;
        if (np > F(int, e, 0x4)) return 0;
        if (np < 0) return 0;
        F(int, e, 0x14) = np;
        break;
    }
    case 2:
        if (off < 0) return 0;
        if (off > F(int, e, 0x4)) return 0;
        F(int, e, 0x14) = off;
        break;
    }
    return 1;
}
