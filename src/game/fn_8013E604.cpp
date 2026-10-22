#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8013E604(char* p) {
    char* s = p + 0x8;
    F(char*, s, 0x30) = p + 0x120;
    F(char*, s, 0xe4) = p + 0x110;
}
