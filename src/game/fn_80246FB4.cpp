#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/vtab.h"
extern "C" {
extern U32 lbl_80405BF0, lbl_80405BD0;
extern F32 lbl_803808C8[], lbl_803808CC[], lbl_803808D0[];   // 0.5, +eps, -eps
void fn_80246E04(char* o);
void fn_8023E5B8(char* n, char* out, int);
int fn_80247A38(char* o, char* n, void* l2, void* l3);
char* fn_80248240(char* o, void* l3);
char* fn_802474DC(char* o);
char* fn_80248378(char* o);
void fn_802484A4(char* o, void* l3, char* t);
void fn_802479DC(char* o);
}

// Intrusive list header used by the group builder (nodes link at +0x44 next / +0x48 prev).
struct NList {
    GP(char) head;
    GP(char) tail;
};
extern "C" char* fn_80259990(NList*);        // first node
extern "C" int fn_80259998(NList*);          // empty?

static inline void NListRemove(NList* l, char* m) {
    if (l->head == m) l->head = F(char*, m, 0x44);
    else F(char*, F(char*, m, 0x48), 0x44) = F(char*, m, 0x44);
    if (l->tail == m) l->tail = F(char*, m, 0x48);
    else F(char*, F(char*, m, 0x44), 0x48) = F(char*, m, 0x48);
    F(int, m, 0x44) = 0;
    F(int, m, 0x48) = 0;
}

// Body with vptr at +0x30; slot 42 = Update(dt).
struct Body {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS2(f) virtual void Update(float dt);
};

// World step for the broad phase: update every node's body, sort the two sweep lists (x, z) by
// centre (bubble sort, epsilon compare), classify nodes into groups (+0x3c), then build and resolve
// the groups through fn_80247A38 / the solver helpers and release the temporary lists.
extern "C" void fn_80246FB4(char* o, float dt) {
    fn_80246E04(o);
    for (char* n = F(char*, o, 0x14); n; n = F(char*, n, 0x34)) F(Body*, n, 0)->Update(dt);
    const F32* ph = lbl_803808C8;
    const F32* pe = lbl_803808CC;
    const F32* pn = lbl_803808D0;
    for (unsigned k = 0; k < 2; k++) {
        int sorted;
        do {
            sorted = 1;
            GP(char)* hd = (GP(char)*)(o + 0x14);
            char* n = hd[k];
            if (n) {
                GP(char)* nl = (GP(char)*)(n + 0x34);
                if (nl[k]) {
                    do {
                        char* nx = nl[k];
                        char* a = F(char*, n, 0);
                        char* b = F(char*, nx, 0);
                        F32* pa = (F32*)(a + 0x174);
                        F32* pb = (F32*)(b + 0x174);
                        float d;
                        if (k == 0)
                            d = (pa[0] + pa[2]) * *ph - (pb[0] + pb[2]) * *ph;
                        else
                            d = (pa[1] + pa[3]) * *ph - (pb[1] + pb[3]) * *ph;
                        int cmp;
                        if (d > *pe) cmp = 1;
                        else if (d < *pn) cmp = -1;
                        else cmp = 0;
                        if (cmp > 0) {
                            GP(char)* npl = (GP(char)*)(n + 0x2c);
                            GP(char)* nxpl = (GP(char)*)(nx + 0x2c);
                            char* pv = npl[k];
                            nxpl[k] = pv;
                            if (pv) ((GP(char)*)(pv + 0x34))[k] = nx;
                            else hd[k] = nx;
                            GP(char)* nxl = (GP(char)*)(nx + 0x34);
                            char* nn = nxl[k];
                            nl[k] = nn;
                            if (nn) ((GP(char)*)(nn + 0x2c))[k] = n;
                            else ((GP(char)*)(o + 0x1c))[k] = n;
                            nxl[k] = n;
                            npl[k] = nx;
                            sorted = 0;
                        } else {
                            n = nx;
                            nl = (GP(char)*)(n + 0x34);
                        }
                    } while (n && nl[k]);
                }
            }
        } while (!sorted);
    }
    NList l2;
    l2.head = 0;
    l2.tail = 0;
    for (char* n = F(char*, o, 0x14); n; n = F(char*, n, 0x34)) {
        char* body = F(char*, n, 0);
        int skip = 0;
        if ((F(unsigned, body, 0x14) & lbl_80405BF0) != 0) skip = 1;
        else if ((F(unsigned, body, 0x18) & lbl_80405BF0) != 0) skip = 1;
        char* s = F(char*, n, 0x1c);
        int idle = 0;
        if (s == 0) idle = F(int, n, 0x28) == 0;
        if (!skip && idle) {
            F(int, n, 0x3c) = skip;
            if (F(int, n, 0x40)) {
                int soft = (F(unsigned, F(char*, n, 0), 0x10) & lbl_80405BD0) != 0;
                if (soft) fn_8023E5B8(n, o + 0x30, 0);
                else fn_8023E5B8(n, o + 0x24, 0);
                F(int, n, 0x40) = 0;
            }
        } else {
            int v;
            if (s == 0) {
                if (fn_80259998(&l2) != 0) {
                    l2.tail = n;
                    l2.head = n;
                    F(char*, n, 0x48) = s;
                    F(char*, n, 0x44) = s;
                } else {
                    F(int, n, 0x44) = 0;
                    F(char*, n, 0x48) = l2.tail;
                    F(char*, l2.tail, 0x44) = n;
                    l2.tail = n;
                }
                v = 2;
            } else {
                v = 1;
            }
            F(int, n, 0x3c) = v;
        }
    }
    while (l2.head) {
        char* n = l2.head;
        NList l3;
        l3.head = 0;
        l3.tail = 0;
        if (fn_80247A38(o, n, &l2, &l3) == 0) {
            if (F(int, n, 0x40)) {
                int soft = (F(unsigned, F(char*, n, 0), 0x10) & lbl_80405BD0) != 0;
                if (soft) fn_8023E5B8(n, o + 0x30, 0);
                else fn_8023E5B8(n, o + 0x24, 0);
                F(int, n, 0x40) = 0;
            }
        } else {
            char* t = fn_80248240(o, &l3);
            if (!t) {
                t = fn_802474DC(o);
                if (!t) t = fn_80248378(o);
            }
            fn_802484A4(o, &l3, t);
        }
        fn_802479DC(o);
        while (fn_80259990(&l3)) {
            char* m = fn_80259990(&l3);
            if (m) NListRemove(&l3, m);
        }
    }
    while (fn_80259990(&l2)) {
        char* m = fn_80259990(&l2);
        if (m) NListRemove(&l2, m);
    }
}
