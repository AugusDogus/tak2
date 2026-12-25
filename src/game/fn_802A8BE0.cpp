#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a3=2
struct Defs { char a[0x14]; U32 nvars; char b[0x38 - 0x18]; S32 v38; };
// A script thread: named variables (vars, vty) and a value stack (st, ty); cells are 4 bytes, float or int, with a type byte.
struct Thread {
    char a[8]; S8 n; char b[0x1c - 9]; GP(Defs) q; char d[8]; GP(F32) vars; GP(U8) vty; GP(F32) st; GP(U8) ty;
    float Pop() { return st[n--]; }
};
struct O { char a[0xf0]; GP(Thread) s[4]; };
extern "C" {
void fn_802ABD80(Thread*, int);
int fn_80190E70(char*);
void* fn_801BA0CC(int, int);
char* fn_80190DEC(char*, const char*);
}
extern "C" int fn_802A8BE0(O* o, int i, GP(S32)* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) (*pc)++;
    int slot = *(*pc)++;
    fn_802ABD80(s, slot);
    s->vars[slot] = s->Pop();
    if (s->vty[slot] == 5) {
        for (unsigned j = 0; j < s->q->nvars; j++) {
            if (j != slot && s->vty[j] == 5 && *(S32*)&s->vars[j] == *(S32*)&s->vars[slot]) {
                char* t = PORT_PTR(char, *(S32*)&s->vars[j]);
                char* buf = (char*)fn_801BA0CC(fn_80190E70(t) + 1, 8);
                fn_80190DEC(buf, t);
                int v = (int)PORT_ADDR(buf);
                s->vars[slot] = *(float*)&v;
                break;
            }
        }
    }
    return 0;
}
