#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404EDC;              // HUD
extern char* lbl_80404F64;              // game globals
extern const float lbl_8034D354[];
void fn_802CDD90(void*, float, int);
void fn_80070D2C(void*, int);
}

static inline void Done(char* g) {
    F(int, F(char*, lbl_80404EDC, 0x54a4), 0x5c) = 0;
    fn_80070D2C(g, 1);
}

// Close the page, clear the HUD panel flag +0x5c and return to the game menu.
extern "C" void fn_80045630(char* w) {
    fn_802CDD90(w + 0x17400, lbl_8034D354[0], 0);
    Done(lbl_80404F64);
}
