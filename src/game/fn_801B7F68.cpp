#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void* FileStream__GetUnderlyingHandle(char* e);
extern "C" void* FileStream__GetUnderlyingHandle(char* e) {
    void* r;
    switch (F(int, e, 0)) {
    case 0x13: r = FileStream__GetUnderlyingHandle(F(char*, e, 0xc)); break;
    case 0x11: case 0x12: r = F(void*, e, 0xc); break;
    case 0x21: case 0x22: case 0x23: r = 0; break;
    default: r = 0; break;
    }
    return r;
}
