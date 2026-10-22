#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern int lbl_803C64B4[];
extern char* lbl_80404EDC;              // HUD
void fn_802C7904(void);
}

// Pick the start level: 1 = first run (level 0x4a), 2 = level 0x4a again, 3 = other level.
extern "C" int fn_8003CA38(void) {
    fn_802C7904();
    int* s = lbl_803C64B4;
    if (s[1] == -1) {
        s[1] = 0x4a;
        return 1;
    }
    if (s[1] == 0x4a) {
        F(int, lbl_80404EDC, 0x138) = 1;
        return 2;
    }
    return 3;
}
