#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_801D5FBC(void*, void*, int);
extern "C" void fn_801DB174(void* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(unsigned, o, 0x108) = (F(unsigned, o, 0x108) & 0xffffff) | 0x20000000;
}
