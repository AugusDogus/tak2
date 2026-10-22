#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Empty growable pointer array (grow step 64); returns it.
extern "C" char* fn_80033030(char* a) {
    F(int, a, 0xc) = 0x40;
    F(int, a, 0x0) = 0;
    F(int, a, 0x4) = 0;
    F(int, a, 0x8) = 0;
    F(int, a, 0x10) = 0;
    F(int, a, 0x14) = 0;
    return a;
}
