#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802C497C(void*);
extern "C" int fn_80266594(char* p) {
    void* x = F(void*, p, 0x17c);
    if (x) return fn_802C497C(x);
    return 0x1;
}
