#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/widget.h"
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo gLevels[];

extern char lbl_80346C5C[], lbl_80346C7C[], lbl_80346CA0[], lbl_80346CC8[], lbl_80346CE0[], lbl_80346D00[];
extern char lbl_80346D34[], lbl_80346D5C[], lbl_80346D84[], lbl_80346DAC[];
void fn_8005EF08(void*, const char*);
}

// Script (id): show dinky-game help text id.
extern "C" void DinkyTemple__ShowSelectionDescription(char* a, void* b) {
    switch (ts_PopInt(a, b)) {
    case 0:
    default: fn_8005EF08(F(void*, gWorld, 0x388c), lbl_80346C5C); break;
    case 1: fn_8005EF08(F(void*, gWorld, 0x388c), lbl_80346C7C); break;
    case 2: fn_8005EF08(F(void*, gWorld, 0x388c), lbl_80346CA0); break;
    case 3: fn_8005EF08(F(void*, gWorld, 0x388c), lbl_80346CC8); break;
    case 4:
        if (F(int, F(char*, gGame, 0xdc), 0x84)) fn_8005EF08(F(void*, gWorld, 0x388c), lbl_80346CE0);
        else fn_8005EF08(F(void*, gWorld, 0x388c), lbl_80346D00);
        break;
    case 5: fn_8005EF08(F(void*, gWorld, 0x388c), lbl_80346D34); break;
    case 6: fn_8005EF08(F(void*, gWorld, 0x388c), lbl_80346D5C); break;
    case 7: fn_8005EF08(F(void*, gWorld, 0x388c), lbl_80346D84); break;
    case 8: fn_8005EF08(F(void*, gWorld, 0x388c), lbl_80346DAC); break;
    }
}
