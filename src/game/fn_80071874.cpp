#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Track { char pad[8]; S32 size; char rest[0xa0 - 0xc]; };
struct Levels { S32 pad0; S32 cur; S32 prev; };
extern "C" {
extern Levels lbl_803C64B4;
extern GP(char) gActorMgr;
void fn_8023E3A4(char*);
void fn_80071000(char*);
int fn_80071190(char*, int);
void fn_80071290(char*, int);
int Compress__GetUnpackedSize(char*);
char* fn_801CF2D0(char*, char*);
void fn_800732C8(char*, int);
void fn_8007323C(char*);
}
// Restore the level-99 track from the card copy (decompress, apply), pausing the sound system around it.
extern "C" void fn_80071874(char* o)
{
    int one = 1;
    int zero = 0;
    fn_8023E3A4(gActorMgr + 0x14);
    Levels* l = &lbl_803C64B4;
    int c = l->cur;
    l->cur = 99;
    Track* tr = F(Track*, o, 0x30);
    fn_80071000(o);
    int t = fn_80071190(o, l->cur);
    F(int, o, 0x4c) = one;
    F(int, o, 0x50) = zero;
    tr += t;
    F(Track*, o, 0x20) = tr;
    fn_80071290(o, tr->size);
    Compress__GetUnpackedSize(F(char*, o, 0x1c) + F(int, F(char*, o, 0x20), 0x5c));
    F(char*, o, 0x18) = fn_801CF2D0(F(char*, o, 0x1c) + F(int, F(char*, o, 0x20), 0x5c), F(char*, o, 0x18));
    F(int, o, 0x14) = one;
    fn_800732C8(o, 0x10000000);
    fn_8007323C(o);
    F(int, o, 0x4c) = zero;
    fn_80071000(o);
    fn_8023E3A4(gActorMgr + 0x14);
    l->cur = c;
}
