#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* lbl_80404E9C;          // list of memory card screens

// A task ended: forget it in every screen.
extern "C" void fn_800467F0(int task) {
    for (char* s = lbl_80404E9C; s; s = F(char*, s, 0x46654))
        if (F(int, s, 0x4665c) == task) F(int, s, 0x4665c) = 0;
}
