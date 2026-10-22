#include "port/types.h"
struct Lst { U16 n; S16 pad; GP(char) ids[1]; };
struct Id { char pad[0x40]; S32 f40; char pad2[4]; char nm[1]; };
struct Node { S32 a; S32 b; };
struct O { GP(void) head; };
extern "C" {
extern GP(void) lbl_804056A0;
extern char lbl_80382BA4[];
extern char lbl_80382BC8[];
extern char lbl_80382BD0[];
extern char lbl_80382BD8[];
extern char lbl_80382BE4[];
extern char lbl_80382BF0[];
extern const F32 lbl_80382C00[];
extern S32 lbl_803A8BF8[];
extern S32 lbl_804057D8;
extern S32 lbl_804057D4;
extern S32 lbl_804057D0;
Node* fn_8026C160(O*, char*);
void fn_8026C79C(Node*, char*, void*);
void* fn_8026E740(void*, char*, char*, int, int);
int fn_8018E650(char*, const char*, ...);
void fn_801C2EC4(void*, char*, char*, S32*, int, int, int);
void fn_801C2AE0(float, void*, char*, char*, S32*, int, int, int, int);
}
extern "C" void* __builtin_new(unsigned);
extern "C" int fn_8026C1F0(O* o, Lst* l)
{
    if (!l)
        return 0;
    int ok = 1;
    char buf[0x80];
    int i = 0;
    GP(char)* p = l->ids;
    if (i < l->n) {
        do {
            char* id = *p;
            p++;
            Node* n = fn_8026C160(o, id);
            if (n) {
                fn_8026C79C(n, id, o->head);
                if (n->b == (int)0x80000000)
                    o->head = fn_8026E740(__builtin_new(0x78), id, id + 0x48, ((Id*)id)->f40, 0);
            } else {
                ok = 0;
                fn_8018E650(buf, lbl_80382BA4, id);
            }
            i++;
        } while (i < l->n);
    }
    int j = 0;
    S32* q = lbl_803A8BF8;
    do {
        fn_8018E650(buf, lbl_80382BC8, j);
        j++;
        fn_801C2EC4(lbl_804056A0, lbl_80382BD0, buf, q, 0, -1, 0);
        q++;
    } while (j <= 0x1f);
    fn_801C2AE0(lbl_80382C00[0], lbl_804056A0, lbl_80382BD0, lbl_80382BD8, &lbl_804057D8, 0, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, lbl_80382BD0, lbl_80382BE4, &lbl_804057D4, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, lbl_80382BD0, lbl_80382BF0, &lbl_804057D0, 0, -1, 0);
    return ok;
}
