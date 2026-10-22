#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80039578(char*, int);   // set blend mode

// Start blending out every camera command.
extern "C" void fn_8003BAA0(char* p) {
    for (char* c = F(char*, p, 0x5c); c; c = F(char*, c, 0x4))
        if (F(int, c, 0x18) == 4) fn_80039578(c, 2);
}
