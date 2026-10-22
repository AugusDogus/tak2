#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801544FC(char* p) {
    char* s = p + 0xc;
    F(char*, s, 0x30) = p + 0xf4;
    F(char*, s, 0xe4) = p + 0x104;
}
