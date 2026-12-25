#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* gGame;          // HUD

// Set field +0x48 of the HUD panel at +0x54a4.
extern "C" void fn_80044BAC(void*, int v) {
    F(int, F(char*, gGame, 0x54a4), 0x48) = v;
}
