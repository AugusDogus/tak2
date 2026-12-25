#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_803D6F04[]; int MemFree(void*); void memset(void*, int, int); }
extern "C" void fn_8028BB48() {
    char* b = lbl_803D6F04;
    if (F(int, b, 0x0)) {
        if (F(void*, b, 0x4)) MemFree(F(void*, b, 0x4));
        memset(b, 0, 0x20);
    }
}
