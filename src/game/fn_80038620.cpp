#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80038374(char*, int, int, int);   // read next token of the given kind

// Read the blend mode (1: flag 4, 2: flag 8, 3: flag 0x4000000).
extern "C" int fn_80038620(char* p) {
    if (!fn_80038374(p, 0x22, -1, -1)) return 0;
    F(unsigned, p, 0x130) &= ~0x0400000c;
    switch (F(int, p, 0x1a0)) {
    case 0:
        break;
    case 1:
        F(unsigned, p, 0x130) |= 4;
        break;
    case 2:
        F(unsigned, p, 0x130) |= 8;
        break;
    case 3:
        F(unsigned, p, 0x130) |= 0x4000000;
        break;
    }
    return 1;
}
