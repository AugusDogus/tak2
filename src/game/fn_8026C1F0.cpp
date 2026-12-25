#include "port/types.h"
struct Id { char pad[0x40]; S32 f40; char pad2[4]; char nm[1]; };
struct Lst { U16 n; S16 pad; GP(Id) ids[1]; };
struct Node { S32 a; S32 b; };
struct O { GP(void) head; };
extern "C" {
extern GP(void) lbl_804056A0;
extern S32 lbl_803A8BF8[];
extern S32 lbl_804057D8;
extern S32 lbl_804057D4;
extern S32 lbl_804057D0;
Node* fn_8026C160(O*, Id*);
void fn_8026C79C(Node*, Id*, void*);
void* fn_8026E740(void*, Id*, char*, int, int);
int fn_8018E650(char*, const char*, ...);
int fn_801C2EC4(void*, const char*, const char*, S32*, int, int, int);
int fn_801C2AE0(float, void*, const char*, const char*, S32*, int, int, int, int);
}
extern "C" void* __builtin_new(unsigned);
extern "C" int fn_8026C1F0(O* o, Lst* l)
{
    int ok = 1;
    if (!l)
        return 0;
    char buf[100];
    int i;
    for (i = 0; i < l->n; i++) {
        Id* id = l->ids[i];
        Node* n = fn_8026C160(o, id);
        if (n) {
            fn_8026C79C(n, id, o->head);
            if (n->b == (int)0x80000000)
                o->head = fn_8026E740(__builtin_new(0x78), id, id->nm, id->f40, 0);
        } else {
            fn_8018E650(buf, "No path group registered for %s\n", id);
            ok = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        fn_8018E650(buf, "Path%d", i);
        fn_801C2EC4(lbl_804056A0, "paths", buf, &lbl_803A8BF8[i], 0, -1, 0);
    }
    fn_801C2AE0(1.0f, lbl_804056A0, "paths", "arcLength", &lbl_804057D8, 0, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, "paths", "drawSplines", &lbl_804057D4, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, "paths", "drawSegments", &lbl_804057D0, 0, -1, 0);
    return ok;
}
