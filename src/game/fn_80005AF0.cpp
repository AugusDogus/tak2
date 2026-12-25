#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char* gWorld; void ts_PushInt(void*, void*, int); }
extern "C" void IsTakInABarrel(void* a, void* b) {
    int r = 0;
    int s = F(int, F(char*, gWorld, 0x3a0), 0x4);
    if (s == 2 || s == 0x26) r = 1;
    ts_PushInt(a, b, r);
}
