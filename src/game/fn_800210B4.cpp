#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/widget.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo lbl_80399440[];

}
#define DINKY(off) F(Widget*, F(char*, lbl_80404EDC, 0xdc), off)

// Script: show the dinky widgets +0xb0 and +0xbc.
extern "C" void fn_800210B4(void) {
    DINKY(0xb0)->Show();
    DINKY(0xb0)->Refresh();
    DINKY(0xbc)->Show();
    DINKY(0xbc)->Refresh();
}
