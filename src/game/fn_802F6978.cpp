#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802F68A8(void*, void*);
extern "C" void fn_802F6978(char* p) {
    void* x;
    while ((x = F(void*, p, 0x40)) != 0) fn_802F68A8(p, x);
}
