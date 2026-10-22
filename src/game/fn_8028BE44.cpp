#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_803D6F24[]; void fn_801BAC74(void*); void memset(void*, int, int); }
extern "C" void fn_8028BE44() {
    char* b = lbl_803D6F24;
    if (F(int, b, 0x0)) {
        if (F(void*, b, 0x4)) fn_801BAC74(F(void*, b, 0x4));
        memset(b, 0, 0x20);
    }
}
