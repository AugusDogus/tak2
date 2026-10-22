#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_801B93A0(int); void fn_801BAC74(void*); }
extern "C" void fn_801B83D8(char* e) {
    switch (F(int, e, 0)) {
    case 0: return;
    case 0x11: fn_801B93A0(F(int, e, 0xc)); break;
    case 0x12: case 0x13: break;
    case 0x21: fn_801BAC74(F(void*, e, 0x10)); break;
    }
    F(int, e, 0) = 0;
}
