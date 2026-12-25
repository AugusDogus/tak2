#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8034D344[];
extern const float lbl_8034D348[];
void BaseMenu_Transition(void*, float, int);
void fn_802CDA1C(void*, float, int);
}

// Cancelled: close the dialog and fade the page back in.
extern "C" void fn_80045588(char* w) {
    BaseMenu_Transition(w + 0x3b7b0, lbl_8034D344[0], 0);
    fn_802CDA1C(w + 0x17400, lbl_8034D348[0], 0);
}
