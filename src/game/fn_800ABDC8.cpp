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
#include "port/types.h"
struct Obj;
struct Trigger {
    char p0[0x538];
    U32 flags;
    char p53c[4];
    GP(GP(Obj)) users;                   // null-terminated
};
extern "C" {
void fn_800AAF14(Trigger* s, Obj* o);            // target gone
void fn_8020B464(Trigger*, int, int, Obj*);      // base message handler
}
static inline unsigned Id(int msg) { return (U16)msg; }
// Trigger message handler: with flags 0x20040 set, messages 0x23 / 0xe1 from an object remove it from the
// null-terminated user list (when the list has it first or holds more than one), and 0xe0 reports the
// object gone; the base handler always runs.
extern "C" void fn_800ABDC8(Trigger* o, int msg, int arg, Obj* sender)
{
    switch (Id(msg)) {
    case 0x23:
    case 0xe1:
        if ((o->flags & 0x20040) == 0x20040) {
            if (o->users && o->users[0] && (o->users[0] == sender || o->users[1])) {
                for (int i = 0; o->users[i]; i++) {
                    if (o->users[i] == sender) {
                        do {
                            o->users[i] = o->users[i + 1];
                            i++;
                        } while (o->users[i]);
                        break;
                    }
                }
            }
        }
        break;
    case 0xe0:
        if ((o->flags & 0x20040) == 0x20040)
            fn_800AAF14(o, sender);
        break;
    }
    fn_8020B464(o, msg, arg, sender);
}
