#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void* fn_801BA0CC(int, int);   // aligned alloc

// Allocate the 0x4b0-byte record buffer and set flags 0x300.
extern "C" void fn_80033C48(char* p) {
    F(int, p, 0x130) |= 0x300;
    F(void*, p, 0x214) = fn_801BA0CC(0x4b0, 8);
}
