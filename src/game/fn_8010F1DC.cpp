#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80119C88(void*);
extern "C" int fn_8010F1DC(char* p) {
    void* x = F(void*, p, 0x330);
    if (x) return fn_80119C88(x);
    return 0;
}
