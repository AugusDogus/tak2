#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80119BE8(void*, int);
extern "C" int fn_8010F1A8(char* p, int pa4) {
    void* x = F(void*, p, 0x330);
    if (x) return fn_80119BE8(x, pa4);
    return 0;
}
