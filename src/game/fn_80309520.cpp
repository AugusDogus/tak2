// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: PPC_POKE=0x8040611C=0
// ppcdiff-run: --sane PPC_POKE=0x8040611C=1,0x80406118=1,0x80406114=0x92000000,0x92000000=0x92100000,0x92000004=3,0x92000010=1,0x92100000=0x92200000,0x92100004=0x92300000,0x92100008=0x92400000 PPC_RETSEQ=fn_80309CCC=1/0/1
// ppcdiff-run: --sane PPC_POKE=0x8040611C=1,0x80406118=1,0x80406114=0x92000000,0x92000000=0x92100000,0x92000004=3,0x92000010=0,0x92100000=0x92200000,0x92100004=0,0x92100008=0x92400000 PPC_RETSEQ=fn_80309CCC=0/0/0
// ppcdiff-run: --sane PPC_POKE=0x8040611C=1,0x80406118=0,0x80406114=0x92000000,0x92000000=0x92100000,0x92000004=3,0x92000010=1,0x92100000=0x92200000,0x92100004=0x92300000,0x92100008=0x92400000 PPC_RETSEQ=fn_80309CCC=0/1/0
// ppcdiff-run: --sane PPC_POKE=0x8040611C=1,0x80406118=0,0x80406114=0x92000000,0x92000000=0x92100000,0x92000004=0
// ppcdiff-run: --sane PPC_POKE=0x8040611C=1,0x80406118=1,0x80406114=0x92000000,0x92000000=0x92100000,0x92000004=3,0x92000010=1,0x92100000=0x92200000,0x92100004=0x92300000,0x92100008=0x92400000,0x92400010=0x92000000 PPC_RETSEQ=fn_80309CCC=0/0/1 PPC_AFTER=fn_80309CCC#1:a1+0x10>+4=1
// ppcdiff-plain: off the global effect list is random memory; the runs build it
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern F32 lbl_803D5278;                 // frame time
struct Fx { virtual void Destroy(S32 how); };
struct Ring {
    GP(GP(Fx)) data; S32 count; S32 cap; S32 pad; S32 clear;
    GP(Fx)& operator[](S32 idx) { S32 cnt = count; while (idx < 0) idx += cnt; while (idx >= cnt) idx -= cnt; return data[idx]; }
};
struct FxList { GP(Ring) list; S32 owns; S32 active; };
extern FxList lbl_80406114;              // live terrain effects
int fn_80309CCC(Fx*, void*, float);      // update one effect; 0 when it has ended
void* memmove(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
}
// Updates every live terrain effect (newest first) with the frame time; an effect that reports its end is
// destroyed (when the list owns its entries) and removed from the list.
extern "C" void fn_80309520(void* ctx)
{
    if (lbl_80406114.active == 0) return;
    float dt = lbl_803D5278;
    for (S32 i = lbl_80406114.list->count - 1; i >= 0; i--) {
        if (fn_80309CCC((*lbl_80406114.list)[i], ctx, dt) != 0) continue;
        if (lbl_80406114.owns != 0) {
            GP(Fx)* p = &(*lbl_80406114.list)[i];
            if (p != 0 && *p != 0) (*p)->Destroy(3);
        }
        Ring* l = lbl_80406114.list;
        S32 idx = i;
        if (idx < 0) idx = l->count - 1;
        else if (idx >= l->count) continue;
        GP(Fx)* dst = l->data + idx;
        S32 n = l->count - (idx + 1);
        if (n > 0) memmove(dst, dst + 1, (unsigned)(n * 4));
        l->count = l->count - 1;
        if (l->clear != 0) memset(l->data + l->count, 0, 4);
    }
}
