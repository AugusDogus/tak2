#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80190D44(const char*, const char*);
// Binary search of the 0xc-byte sorted records at +0x1c (count at +0x10) by name at record +0.
extern "C" char* fn_801B8528(char* t, char* key) {
    int lo = 0;
    int hi = F(int, t, 0x10) - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        int off = mid * 0xc;
        int c = fn_80190D44(key, *(char**)(off + (unsigned)F(char*, t, 0x1c)));
        if (c == 0) return F(char*, t, 0x1c) + off;
        if (c < 0) hi = mid - 1;
        else if (c > 0) lo = mid + 1;
    }
    return 0;
}
