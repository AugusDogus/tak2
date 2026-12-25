#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_801B93A0(int); int MemFree(void*); }
extern "C" void FileStream__CloseSlot(char* e) {
    switch (F(int, e, 0)) {
    case 0: return;
    case 0x11: fn_801B93A0(F(int, e, 0xc)); break;
    case 0x12: case 0x13: break;
    case 0x21: MemFree(F(void*, e, 0x10)); break;
    }
    F(int, e, 0) = 0;
}
