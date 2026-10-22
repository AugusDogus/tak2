#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_80287308(void* p); }
extern "C" void fn_800B5F04(char* p) {
    if (F(void*, p, 0x8e4)) fn_80287308(F(void*, p, 0x8e4));
    F(void*, p, 0x8e4) = 0;
}
