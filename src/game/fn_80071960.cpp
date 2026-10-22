#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Track { char d[0xa0]; };
struct Levels { S32 pad0; S32 cur; S32 prev; };
extern "C" {
extern Levels lbl_803C64B4;
void fn_80071000(char*);
int fn_80071190(char*, int);
void fn_800711AC(char*, int);
void fn_800711D0(char*, float);
int fn_80071088(char*);
void fn_80071290(char*, int);
void fn_800714AC(char*);
}
struct Globals { char pad0[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" Globals* lbl_80404F64;
// Build the save record for the current level's track (progress = player value 0x21c / 0x220).
extern "C" void fn_80071960(char* o)
{
    fn_80071000(o);
    Levels* l = &lbl_803C64B4;
    int t = fn_80071190(o, l->cur);
    if (t != -1) {
        F(Track*, o, 0x20) = &F(Track*, o, 0x30)[t];
        fn_800711AC(o, l->cur);
        char* p = lbl_80404F64->Get(0);
        fn_800711D0(o, F(float, p, 0x21c) / F(float, p, 0x220));
        F(int, o, 0x4c) = 1;
        fn_80071290(o, fn_80071088(o));
        fn_800714AC(o);
    }
    fn_80071000(o);
}
