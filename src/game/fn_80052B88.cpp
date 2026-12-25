#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80373448[];             // vtable
extern char* lbl_80404EDC;              // HUD
extern int lbl_80405760;
extern char lbl_8034EFD4[], lbl_8034EFF0[], lbl_8034F008[], lbl_8034F028[], lbl_8034F040[],
    lbl_8034F05C[], lbl_8034F074[], lbl_8034F090[], lbl_8034F0AC[], lbl_8034F0C8[],
    lbl_8034F0E0[], lbl_8034F0F8[];
void fn_801AB7C4(void*);
void fn_800549D0(void*);
void fn_80055420(void*);
void fn_800557E0(void*);
void fn_801B77D8(const char*, ...);     // debug print
}

// HUD constructor: members, structure size report, defaults; registers itself as the HUD.
extern "C" char* fn_80052B88(char* h) {
    fn_801AB7C4(h);
    F(char*, h, 0xa8) = lbl_80373448;
    fn_800549D0(h + 0x15c);
    fn_80055420(h + 0x516c);
    fn_800557E0(h + 0x549c);
    fn_801B77D8(lbl_8034EFD4, 0x1cc);
    fn_801B77D8(lbl_8034EFF0, 0x128);
    fn_801B77D8(lbl_8034F008, 0x190);
    fn_801B77D8(lbl_8034F028, 0x40c);
    fn_801B77D8(lbl_8034F040, 0x4ec);
    fn_801B77D8(lbl_8034F05C, 0x5cc);
    fn_801B77D8(lbl_8034F074, 0x7c8);
    fn_801B77D8(lbl_8034F090, 0x548);
    fn_801B77D8(lbl_8034F0AC, 0x484);
    fn_801B77D8(lbl_8034F0C8, 0x648);
    fn_801B77D8(lbl_8034F0E0, 0x45c);
    fn_801B77D8(lbl_8034F0F8, 0x7b8);
    F(int, h, 0x110) = 0;
    lbl_80404EDC = h;
    F(int, h, 0x158) = -1;
    F(int, h, 0x154) = 0;
    F(int, h, 0xb4) = 0;
    F(int, h, 0xb8) = 0;
    F(int, h, 0xbc) = 0;
    F(int, h, 0x100) = 0;
    F(int, h, 0x150) = 0;
    F(int, h, 0x104) = 1;
    lbl_80405760 = 1;
    return h;
}
