#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* lbl_80404EDC;          // HUD

// Set field +0x48 of the HUD panel at +0x54a4.
extern "C" void fn_80044BAC(void*, int v) {
    F(int, F(char*, lbl_80404EDC, 0x54a4), 0x48) = v;
}
