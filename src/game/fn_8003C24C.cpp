#define F(T, p, off) (*(T*)((char*)(p) + (off)))

// Music cue finished: clear the waiting flag (0x8000).
extern "C" void fn_8003C24C(char* p, int) {
    F(unsigned, p, 0x4c) &= ~0x8000;
}
