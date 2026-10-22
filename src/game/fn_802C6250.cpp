#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
extern "C" { extern GP(char) lbl_80405918; void* memcpy(void*, const void*, ...); }
struct O { char pad[0x58]; S32 c58, c5c; char pad2[0x1c]; S32 c7c, c80, c84; GP(char) p88; S32 c8c, c90; };
extern "C" void fn_802C6250(O* o, int a) {
    if (o->c84 == 0) {
        if (a) {
            char* src = lbl_80405918 + (o->c58 + o->c58) + o->c5c * 0xa0;
            char* dst = o->p88;
            int i = 0;
            while (i < o->c90) {
                memcpy(dst, src, o->c8c);
                i++;
                src += 0xa0;
                dst += o->c8c;
            }
        }
        o->c7c = (int)o->p88;
        o->c80 = o->c8c;
        o->c84 = 1;
    }
}
