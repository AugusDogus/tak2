#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_801BBA44(void* p); }
extern "C" void fn_802E7B50(char* p) {
    if (F(void*, p, 0x2c)) fn_801BBA44(F(void*, p, 0x2c));
    F(void*, p, 0x2c) = 0;
}
