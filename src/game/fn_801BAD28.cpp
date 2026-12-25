#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801BAD74(void*);
extern "C" void MemHeap__SetLowWaterTracking(char* h, int flag) {
    if (flag) F(unsigned, h, 0xc) = F(unsigned, h, 0xc) | 1;
    else F(unsigned, h, 0xc) = F(unsigned, h, 0xc) & ~1u;
    fn_801BAD74(h);
}
