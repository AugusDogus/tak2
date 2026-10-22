extern "C" {
extern char* lbl_804055E0; extern int lbl_804055E4; extern char* lbl_804055E8; extern int lbl_804055EC;
extern int lbl_804055F0, lbl_804055F4;
void fn_801B83D8(void*); void fn_801B7FC8(void*); void fn_801BAC74(void*);
}
extern "C" void fn_801B7B54() {
    if (lbl_804055E8) {
        for (int i = 0; i < lbl_804055EC; i++) fn_801B83D8(lbl_804055E8 + i * 0x18);
        fn_801BAC74(lbl_804055E8);
        lbl_804055E8 = 0;
    }
    lbl_804055EC = 0;
    lbl_804055F0 = 0;
    if (lbl_804055E0) {
        for (int i = 0; i < lbl_804055E4; i++) fn_801B7FC8(lbl_804055E0 + i * 0x28);
        fn_801BAC74(lbl_804055E0);
        lbl_804055E0 = 0;
    }
    lbl_804055E4 = 0;
    lbl_804055F4 = 2;
}
