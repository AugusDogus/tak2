#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct M44 { F32 m[4][4]; };
struct M33 {
    F32 m[9];
    void Set(const M44& s) {
        m[0] = s.m[0][0]; m[1] = s.m[0][1]; m[2] = s.m[0][2];
        m[3] = s.m[1][0]; m[4] = s.m[1][1]; m[5] = s.m[1][2];
        m[6] = s.m[2][0]; m[7] = s.m[2][1]; m[8] = s.m[2][2];
    }
};
struct Node { char pad[0xc0]; GP(Node) parent; };
struct E { GP(Node) p; M33 m; char pad[0x34 - 0x28]; };
struct O { S32 pad0; GP(char) name; S32 n; GP(E) arr; };
extern "C" {
extern GP(void) lbl_804056A0;
int fn_8018E650(char*, const char*, ...);
void fn_801C1B80(void*, ...);
void fn_802AE88C(Node*, M44*);
}
extern "C" int fn_8023E8F4(O* o, int idx, Node* p) {
    M44 m;
    if (idx <= 0 || idx >= o->n) return 0;
    if (!p) {
        char buf[0x100];
        fn_8018E650(buf, "Cannot find bone %d (of %d) in chain %s\n", idx, o->n - 1, (char*)o->name);
        fn_801C1B80(lbl_804056A0, buf);
        return 0;
    }
    o->arr[idx].p = p;
    fn_802AE88C(p, &m);
    o->arr[idx].m.Set(m);
    if (idx == 1) o->arr[0].p = o->arr[1].p->parent;
    return 1;
}
