#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80038530(char*);

// Command type 6: inherit flag 0x8000000 from the definition, then finish.
extern "C" int fn_80035808(char* p) {
    if (F(unsigned, F(char*, p, 0x8), 0x4c) & 0x8000000) F(unsigned, p, 0x130) |= 0x8000000;
    return fn_80038530(p);
}
