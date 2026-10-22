#include "port/types.h"
// ppcdiff-sweep: poke=0x925001fc PPC_RET=fn_802AB650=1 PPC_POKE=a1+0xc8=0x92500000,0x92500080=0x92510000,0x92510174=0x92520000,0x92520000=2,0x9252000c=0x92530000,0x92530008=0,0x92530024=0x800078E4,a1+0x174=0x92540000,0x92540004=0x92550000,0x92550008=0x92560000,0x92560084=0x800078E4,0x92510104=0
// ppcdiff-run: PPC_RET=fn_802AB650=0 PPC_POKE=a1+0xc8=0x92500000,0x92500080=0x92510000,0x92510174=0x92520000,0x92520000=2,0x9252000c=0x92530000,0x92530008=0,0x92530024=0x800078E4,a1+0x174=0x92540000,0x92540004=0x92550000,0x92550008=0x92560000,0x92560084=0x800078E4,0x92510104=0x800000,0x925001fc=0x28 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=a1+0xc8=0x92500000,0x92500080=0x92510000,0x92510174=0x92520000,0x92520000=2,0x9252000c=0x92530000,0x92530008=0,0x92530024=0x800078E4,a1+0x174=0x92540000,0x92540004=0x92550000,0x92550008=0x92560000,0x92560084=0x800078E4,0x92510104=0x800000
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=a1+0xc8=0x92500000,0x92500080=0x92510000,0x92510174=0x92520000,0x92520000=2,0x9252000c=0x92530000,0x92530008=0,0x92530024=0x800078E4,a1+0x174=0x92540000,0x92540004=0x92550000,0x92550008=0x92560000,0x92560084=0x800078E4,0x92510104=0,0x925001fc=0x1f,0x92560084=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern int lbl_80404D48, lbl_80404D54, lbl_80404D58, lbl_80404D64, lbl_80404D68;
extern int lbl_80404D74, lbl_80404D78, lbl_80404D84, lbl_80404D88, lbl_80404D94;
extern F32 lbl_803458C8[];
int fn_802AB650(void*, void*);
void fn_800078E4(void*);
void fn_802ABA48(void*, int, int, int);
void fn_802ABA90(void*, int, int, float);
}
typedef void (*Callback)(void*);
struct CbEntry { S32 state; S32 f4; Callback fn; char pad[0x1c - 0xc]; };
struct CbList { U32 count; S32 f4, f8; GP(CbEntry) entries; };

static inline CbEntry* FindCb(CbList* l, Callback fn) {
    CbEntry* e = 0;
    unsigned i = 0;
    if (i < l->count) {
        CbEntry* arr = l->entries;
        if (arr[0].fn == fn) {
            e = arr;
        } else {
            for (i = 1; i < l->count; i++) {
                if (arr[i].fn == fn) {
                    e = &arr[i];
                    break;
                }
            }
        }
    }
    return e;
}

// Script: enable/disable the actor's fn_800078E4 update (flag 0x800000 at +0x80->+0x104).
extern "C" void fn_8000770C(char* a, void* b) {
    int on = fn_802AB650(a, b) != 0;
    char* self = F(char*, a, 0xc8);
    char* m = F(char*, self, 0x80);
    if (((F(unsigned, m, 0x104) >> 23) & 1) == on) return;
    F(unsigned, m, 0x104) ^= 0x800000;
    CbEntry* e = FindCb(F(CbList*, F(char*, self, 0x80), 0x174), fn_800078E4);
    e->state = on ? 0 : 3;
    char* cur = F(char*, F(char*, F(char*, a, 0x174), 0x4), 0x8);
    if (F(Callback, cur, 0x84) == e->fn) F(int, cur, 0xa8) = e->state;
    int h1 = -1, h2 = -1, n = 0;
    switch (F(int, self, 0x1fc)) {
    case 0x1e: n = 2; h1 = lbl_80404D48; break;
    case 0x28: n = 4; h1 = lbl_80404D54; h2 = lbl_80404D58; break;
    case 0x1a: n = 4; h1 = lbl_80404D64; h2 = lbl_80404D68; break;
    case 0x14: n = 4; h1 = lbl_80404D74; h2 = lbl_80404D78; break;
    case 0x15: n = 4; h1 = lbl_80404D84; h2 = lbl_80404D88; break;
    case 0x1f: h1 = lbl_80404D94; n = 8; break;
    }
    fn_802ABA48(F(void*, self, 0x80), 3, h1, n);
    if (h2 != -1) fn_802ABA90(F(void*, self, 0x80), 3, h2, lbl_803458C8[0]);
}
