extern "C" { extern int lbl_803D4174[]; extern char lbl_80405F24; }
extern "C" void Debug__InitializeMessageBuffer(char c, int flag) {
    int v = 0;
    if (flag) v = -1;
    int* p = lbl_803D4174;
    for (int i = 0; i < 0x140; i++) *p++ = v;
    lbl_80405F24 = c;
}
