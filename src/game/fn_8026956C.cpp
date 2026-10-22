#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80269144(void*, void*);
extern "C" void fn_8026956C(char* p) {
    void* x;
    while ((x = F(void*, p, 0x48)) != 0) fn_80269144(p, x);
}
