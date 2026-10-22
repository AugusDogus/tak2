#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8034BBA0[];      // 3.39e38 (never)
int fn_8003A6E0(char*, int);            // read next token
int fn_80038530(char*);
}

// Skip to the next command time (kind 7 or 8) and read it; at the end of input the next time
// is never.
extern "C" void fn_800385A8(char* p) {
    int pos;
    for (;;) {
        pos = F(int, p, 0x20);
        if (!fn_8003A6E0(p, 1)) {
            F(float, p, 0x114) = lbl_8034BBA0[0];
            return;
        }
        if (F(int, p, 0x198) == 7) break;
        if (F(int, p, 0x198) == 8) break;
    }
    F(int, p, 0x20) = pos;
    fn_80038530(p);
}
