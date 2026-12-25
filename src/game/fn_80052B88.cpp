#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80373448[];             // vtable
extern char* gGame;              // HUD
extern int lbl_80405760;
extern char lbl_8034EFD4[], lbl_8034EFF0[], lbl_8034F008[], lbl_8034F028[], lbl_8034F040[],
    lbl_8034F05C[], lbl_8034F074[], lbl_8034F090[], lbl_8034F0AC[], lbl_8034F0C8[],
    lbl_8034F0E0[], lbl_8034F0F8[];
int GameApp__Construct(void*);
int fn_800549D0(void*);
int fn_80055420(void*);
int fn_800557E0(void*);
void DebugPrintf(const char*, ...);     // debug print
}

// HUD constructor: members, structure size report, defaults; registers itself as the HUD.
extern "C" char* CGameMgr_ctor(char* h) {
    GameApp__Construct(h);
    F(char*, h, 0xa8) = lbl_80373448;
    fn_800549D0(h + 0x15c);
    fn_80055420(h + 0x516c);
    fn_800557E0(h + 0x549c);
    DebugPrintf(lbl_8034EFD4, 0x1cc);
    DebugPrintf(lbl_8034EFF0, 0x128);
    DebugPrintf(lbl_8034F008, 0x190);
    DebugPrintf(lbl_8034F028, 0x40c);
    DebugPrintf(lbl_8034F040, 0x4ec);
    DebugPrintf(lbl_8034F05C, 0x5cc);
    DebugPrintf(lbl_8034F074, 0x7c8);
    DebugPrintf(lbl_8034F090, 0x548);
    DebugPrintf(lbl_8034F0AC, 0x484);
    DebugPrintf(lbl_8034F0C8, 0x648);
    DebugPrintf(lbl_8034F0E0, 0x45c);
    DebugPrintf(lbl_8034F0F8, 0x7b8);
    F(int, h, 0x110) = 0;
    gGame = h;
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
