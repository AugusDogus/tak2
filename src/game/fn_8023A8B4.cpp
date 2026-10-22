#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct X { char pad[0xc]; virtual ~X(); };
static inline int& IAt(char* b, int off) { return *(S32*)(b + off); }
struct O {
    char pad[0x30];
    GP(void) v30;
    char pad2[0x80 - 0x34];
    GP(char) p80;
    char pad3[0xa0 - 0x84];
    GP(void) pa0;
    char pad4[0xa8 - 0xa4];
    GP(X) pa8;
    char pad5[0x10c - 0xac];
    U32 p10c;
};
extern "C" {
extern char lbl_80381570[];
extern char lbl_803D5340[];
extern U32 lbl_8040576C;
void fn_80239838(void*, int);
void fn_802B0D28(int);
void fn_802A57D4(char*, int);
void fn_8023AD9C(O*);
void fn_8023E42C(O*);
void fn_801CA8D4(char*, unsigned, int, O*);
void fn_801BAC74(void*);
void __builtin_delete(void*);
}
extern "C" void fn_8023A8B4(O* o, int a) {
    o->v30 = lbl_80381570;
    if (o->pa0) fn_80239838(o->pa0, 3);
    fn_802B0D28(F(int, o->p80, 0x174));
    for (int i = 0; i <= 3; i++) {
        if (IAt(o->p80 + 0xf0, i * 4)) fn_802A57D4(o->p80, i);
    }
    fn_8023AD9C(o);
    fn_8023E42C(o);
    if (o->p10c && lbl_8040576C) fn_801CA8D4(lbl_803D5340, o->p10c | lbl_8040576C, 0, o);
    if (o->pa8) delete o->pa8;
    fn_801BAC74(o->p80);
    if (a & 1) __builtin_delete(o);
}
