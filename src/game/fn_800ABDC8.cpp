// ppcdiff-run: --sane PPC_ARGS=a2=0x23,a4=0x92400000 PPC_POKE=a1+0x538=0x20040,a1+0x540=0x92000000,0x92000000=0x92100000,0x92000004=0x92400000,0x92000008=0x92200000,0x9200000c=0
// ppcdiff-run: --sane PPC_ARGS=a2=0xe1,a4=0x92400000 PPC_POKE=a1+0x538=0x20040,a1+0x540=0x92000000,0x92000000=0x92400000,0x92000004=0
// ppcdiff-run: --sane PPC_ARGS=a2=0xe1,a4=0x92400000 PPC_POKE=a1+0x538=0x20040,a1+0x540=0x92000000,0x92000000=0x92100000,0x92000004=0x92200000,0x92000008=0
// ppcdiff-run: --sane PPC_ARGS=a2=0x23,a4=0x92400000 PPC_POKE=a1+0x538=0x20040,a1+0x540=0x92000000,0x92000000=0x92100000,0x92000004=0
// ppcdiff-run: --sane PPC_ARGS=a2=0x23 PPC_POKE=a1+0x538=0x20040,a1+0x540=0
// ppcdiff-run: --sane PPC_ARGS=a2=0x23 PPC_POKE=a1+0x538=0
// ppcdiff-run: --sane PPC_ARGS=a2=0xe0 PPC_POKE=a1+0x538=0x20040
// ppcdiff-run: --sane PPC_ARGS=a2=0xe0 PPC_POKE=a1+0x538=0x40
// ppcdiff-run: --sane PPC_ARGS=a2=0x50
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=0x23,a4=0x92400000 PPC_POKE=a1+0x538=0x20040,a1+0x540=0x92000000,0x92000000=0x92100000,0x92000004=0x92400000,0x92000008=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_800AAF14(char* s, char* o);              // target gone
void fn_8020B464(char*, int, int, char*);        // base message handler
}
static inline unsigned Id(int msg) { return (U16)msg; }
// Equivalent (75.6%): the object-list scan is strength-reduced to a pointer walk here, the original keeps the index.
// Trigger message handler: with flags 0x20040 set (+0x538), messages 0x23 / 0xe1 from an object remove it from the
// null-terminated object list at +0x540 (when the list has it first or holds more than one), and 0xe0 reports the
// object gone; the base handler always runs.
extern "C" void fn_800ABDC8(char* o, S32 msg, S32 arg, char* sender)
{
    switch (Id(msg)) {
    case 0x23:
    case 0xe1:
        if ((F(U32, o, 0x538) & 0x20040) == 0x20040) {
            GP(char)* list = F(GP(GP(char)), o, 0x540);
            if (list != 0 && list[0] != 0 && (list[0] == sender || list[1] != 0)) {
                for (S32 i = 0; list[i] != 0; i++) {
                    if (list[i] == sender) {
                        S32 j = i;
                        do {
                            F(GP(GP(char)), o, 0x540)[j] = F(GP(GP(char)), o, 0x540)[j + 1];
                            j++;
                        } while (F(GP(GP(char)), o, 0x540)[j] != 0);
                        break;
                    }
                }
            }
        }
        break;
    case 0xe0:
        if ((F(U32, o, 0x538) & 0x20040) == 0x20040) fn_800AAF14(o, sender);
        break;
    }
    fn_8020B464(o, msg, arg, sender);
}
