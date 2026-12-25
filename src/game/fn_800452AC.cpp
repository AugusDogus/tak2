#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8034D318[];
extern const float lbl_8034D31C[];
void BaseMenu_Transition(void*, float, int);
void fn_802CDA1C(void*, float, int);
}

// Cancelled: close the dialog and fade the page back in.
extern "C" void fn_800452AC(char* w) {
    BaseMenu_Transition(w + 0x3b7b0, lbl_8034D318[0], 0);
    fn_802CDA1C(w + 0x17400, lbl_8034D31C[0], 0);
}
