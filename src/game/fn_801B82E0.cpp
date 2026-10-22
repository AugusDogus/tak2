// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_801B8390();
extern "C" char* fn_801B82E0(char* owner, char* src) {
    char* r = fn_801B8390();
    if (!r) return 0;
    F(int, r, 0x14) = 0;
    F(int, r, 0x4) = F(int, src, 0x8);
    if (F(int, owner, 0x20)) {
        int t = 0x22;
        if (F(int, owner, 0) & 2) t = 0x23;
        F(int, r, 0) = t;
        F(int, r, 0xc) = 0;
        F(int, r, 0x10) = F(int, src, 0x4);
    } else {
        int t = 0x12;
        if (F(int, owner, 0) & 2) t = 0x13;
        F(int, r, 0xc) = F(int, owner, 0x8);
        F(int, r, 0) = t;
        F(int, r, 0x10) = F(int, src, 0x4);
    }
    return r;
}
