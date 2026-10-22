#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_801BAC74(void*); void fn_801B85B4(void*); }
extern "C" void fn_801B7FC8(char* e) {
    if (e) {
        int n = F(int, e, 0x20);
        if (n == 0) {
            if (F(void*, e, 0x1c)) { fn_801BAC74(F(void*, e, 0x1c)); F(int, e, 0x1c) = n; }
        } else {
            if (F(void*, e, 0x24)) fn_801BAC74(F(void*, e, 0x24));
            F(int, e, 0x24) = 0;
            F(int, e, 0x20) = 0;
            F(int, e, 0x1c) = 0;
        }
        fn_801B85B4(e);
    }
}
