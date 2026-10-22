#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void* memset(void*, int, unsigned int);

// Clear the flag store.
extern "C" void fn_80054A40(char* p) {
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    F(int, p, 0x8) = 0;
    memset(p + 0xc, 0, 0x5000);
}
