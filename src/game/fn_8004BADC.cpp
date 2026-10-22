#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80405788;
void fn_8025BCDC(void*, int);
void fn_802D2FB0(void*, int, int, int, int);   // set page frame
}

// Toggle the option at +0x1a1bc and update its two icons.
extern "C" void fn_8004BADC(char* w) {
    if ((F(int, w, 0x1a1bc) ^= 1) != 0) {
        fn_8025BCDC(lbl_80405788, 1);
        fn_802D2FB0(w + 0x157b4, 0x26, 0, 1, 1);
        fn_802D2FB0(w + 0x15950, 0x29, 0, 1, 1);
    } else {
        fn_8025BCDC(lbl_80405788, 0);
        fn_802D2FB0(w + 0x157b4, 0x27, 0, 1, 1);
        fn_802D2FB0(w + 0x15950, 0x28, 0, 1, 1);
    }
}
