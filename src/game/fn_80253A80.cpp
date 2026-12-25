#include "port/types.h"
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned, void* p) { return p; }
#endif
extern "C" { extern char lbl_803810E8[]; int fn_8023DE0C(void* p, void* o); int fn_802465F0(void* p); }
struct PoolNode { GP(PoolNode) next; };
// Free-list pool; the constructor can fill it with a first set of nodes (none here).
struct NodePool {
    GP(PoolNode) head;
    S32 n;
    GP(void) blocks;
    S32 used;
    NodePool(int perBlock, int initial = 0)
    {
        n = perBlock;
        head = 0;
        used = 0;
        blocks = 0;
        for (int i = 0; i < initial; i++) {
            PoolNode* p = new PoolNode;
            p->next = head;
            head = p;
        }
    }
};
struct Stage;
struct ObjList {
    S32 w[3];
    ObjList(Stage* s) { fn_8023DE0C(this, s); }
};
struct Garbage {
    S32 w[23];
    Garbage() { fn_802465F0(this); }
};
struct StageBase {
    GP(char) vt;
    StageBase() { vt = lbl_803810E8; }
};
struct Stage : StageBase {
    NodePool pool;
    ObjList l14, l20, l2c, l38, l44, l50, l5c, l68, l74;
    Garbage garbage;
    Stage() : pool(0x40), l14(this), l20(this), l2c(this), l38(this), l44(this), l50(this), l5c(this), l68(this), l74(this) {}
};
extern "C" void* CActorMgr_ctor(void* p) { return new (p) Stage; }
