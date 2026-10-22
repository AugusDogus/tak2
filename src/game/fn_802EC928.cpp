#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802EC7A0(void*, void*);
extern "C" void fn_802EC928(char* p) {
    void* x;
    while ((x = F(void*, p, 0x44)) != 0) fn_802EC7A0(p, x);
}
