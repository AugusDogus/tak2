#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(struct ObjLists) lbl_80405778;              // object lists (+0x2c active, +0x20 hidden)
extern TypeId lbl_803C5D1C[], lbl_803C5E5C[];

extern F32 lbl_803478D0[];
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

struct ObjLists {
    char pad[0x20];
    GP(ListNode) hidden;
    char pad2[8];
    GP(ListNode) active;
    ListNode* NextActive(ListNode* n) { if (n) return n->next; return active; }
    ListNode* NextHidden(ListNode* n) { if (n) return n->next; return hidden; }
};

// Nearest type 5D1C object (other than self) whose state is in states[0..n) to pos, searching
// the active list and then the hidden list.
extern "C" char* fn_8002F2A4(S32* states, int n, Vec3f* pos, char* self) {
    float best = lbl_803478D0[0];
    char* res = 0;
    int first = 1;
    ListNode* it = lbl_80405778->active;
    if (it) do {
        char* o = it->obj;
        if (first) {
            it = lbl_80405778->NextActive(it);
            if (!it) {
                it = lbl_80405778->hidden;
                first = 0;
            }
        } else {
            it = lbl_80405778->NextHidden(it);
        }
        if (o != self && (F(unsigned, o, 0) & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].value) {
            int st = F(int, o, 0x1fc);
            int i;
            for (i = 0; i < n && st != states[i]; i++) {}
            if (i != n) {
                Vec3f d = *pos - F(Vec3f, o, 0x34);
                float dd = (d * d).Ref().Sum();
                if (dd < best) {
                    best = dd;
                    res = o;
                }
            }
        }
    } while (it);
    return res;
}
// ppcdiff-run: PPC_POKE=0x80405778=0x92600000,0x9260002c=0x92610000,0x92610000=0x92620000,0x92610014=0x92611000,0x92611000=0x92621000,0x92611014=0,0x92600020=0x92612000,0x92612000=0x92622000,0x92612014=0,0x803C5D1C=0x1000,0x803C5D20=0xff00,0x803C5E5C=0x2000,0x803C5E60=0xff00,0x92620000=0x1055,0x92621000=0x1055,0x92622000=0x1055,0x926201fc=5,0x926211fc=6,0x926221fc=5,0x92630000=5,0x92630004=6 PPC_ARGS=a1=0x92630000,a2=2,a4=0x92620000
// ppcdiff-run: PPC_POKE=0x80405778=0x92600000,0x9260002c=0x92610000,0x92610000=0x92620000,0x92610014=0x92611000,0x92611000=0x92621000,0x92611014=0,0x92600020=0x92612000,0x92612000=0x92622000,0x92612014=0,0x803C5D1C=0x1000,0x803C5D20=0xff00,0x803C5E5C=0x2000,0x803C5E60=0xff00,0x92620000=0x1055,0x92621000=0x1055,0x92622000=0x1055,0x926201fc=5,0x926211fc=6,0x926221fc=5,0x92630000=5,0x92630004=6,0x92621000=0x2055 PPC_ARGS=a1=0x92630000,a2=1,a4=0x92650000
// ppcdiff-run: PPC_POKE=0x80405778=0x92600000,0x9260002c=0x92610000,0x92610000=0x92620000,0x92610014=0x92611000,0x92611000=0x92621000,0x92611014=0,0x92600020=0x92612000,0x92612000=0x92622000,0x92612014=0,0x803C5D1C=0x1000,0x803C5D20=0xff00,0x803C5E5C=0x2000,0x803C5E60=0xff00,0x92620000=0x1055,0x92621000=0x1055,0x92622000=0x1055,0x926201fc=5,0x926211fc=6,0x926221fc=5,0x92630000=5,0x92630004=6,0x9260002c=0 PPC_ARGS=a1=0x92630000,a2=1
// ppcdiff-run: PPC_POKE=0x80405778=0x92600000,0x9260002c=0x92610000,0x92610000=0x92620000,0x92610014=0x92611000,0x92611000=0x92621000,0x92611014=0,0x92600020=0x92612000,0x92612000=0x92622000,0x92612014=0,0x803C5D1C=0x1000,0x803C5D20=0xff00,0x803C5E5C=0x2000,0x803C5E60=0xff00,0x92620000=0x1055,0x92621000=0x1055,0x92622000=0x1055,0x926201fc=5,0x926211fc=6,0x926221fc=5,0x92630000=5,0x92630004=6,0x92610014=0 PPC_ARGS=a1=0x92630000,a2=0
