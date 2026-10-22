#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_80038374(char*, int, int, int);  // read next token of the given kind
int fn_800FF848(void*, const char*);
}

// Read a camera target name and (camera commands only) look it up; 1 if found.
extern "C" int fn_8003A02C(char* p) {
    if (!fn_80038374(p, 0xc, -1, -1)) return 0;
    int r = 0;
    if (F(int, p, 0x18) == 4) r = fn_800FF848(F(void*, p, 0x30), p + 0x1a8);
    if (!r) return 0;
    return 1;
}
