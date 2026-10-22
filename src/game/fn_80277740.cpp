// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D617C[];
extern const float lbl_8038333C[];
}
#define COLLECT(TYPE, CNT, SLOT) \
    for (unsigned i = 0; i < F(unsigned, lbl_803D617C, 0); i++) { \
        char* it = F(char**, lbl_803D617C, 0x14)[i]; \
        if (F(int, it, 0x4c) == (TYPE) && (F(unsigned, it, 0x70) & 1)) { \
            F(char*, o, (SLOT) + F(int, o, CNT) * 8) = it; \
            int n = F(int, o, CNT); \
            F(float, o, (SLOT) + 4 + n * 8) = lbl_8038333C[0]; \
            F(int, o, CNT) = n + 1; \
        } \
    }
extern "C" void fn_80277740(char* o, unsigned fl)
{
    F(int, o, 0x34) = 0;
    F(int, o, 0x50) = 0;
    F(int, o, 4) = 0;
    F(int, o, 0x18) = 0;
    int ok = 0;
    if (F(int, lbl_803D617C, 0x30))
        if (F(int, lbl_803D617C, 0x38))
            ok = 1;
    if (!ok)
        return;
    F(unsigned, o, 0x50) |= 8;
    if (fl & 2) {
        if (F(unsigned, lbl_803D617C, 8) <= 2) {
            COLLECT(5, 4, 8)
            F(unsigned, o, 0x50) |= 1;
        }
    } else
        F(unsigned, o, 0x50) |= 9;
    if (fl & 8) {
        if (F(unsigned, lbl_803D617C, 0x10) <= 3) {
            COLLECT(0, 0x18, 0x1c)
            F(unsigned, o, 0x50) |= 2;
        }
    } else
        F(unsigned, o, 0x50) |= 2;
    if (fl & 4) {
        if (F(unsigned, lbl_803D617C, 0xc) > 3)
            return;
        COLLECT(4, 0x34, 0x38)
    }
    F(unsigned, o, 0x50) |= 4;
}
