#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* lbl_80404EDC;          // HUD

// Field +0x48 of the HUD panel at +0x54a4.
extern "C" int fn_80044BBC(void) {
    return F(int, F(char*, lbl_80404EDC, 0x54a4), 0x48);
}
