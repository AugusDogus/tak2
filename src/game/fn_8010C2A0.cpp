#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_80287308(void* p); }
extern "C" void fn_8010C2A0(char* p) {
    if (F(void*, p, 0x6104)) fn_80287308(F(void*, p, 0x6104));
    F(void*, p, 0x6104) = 0;
}
