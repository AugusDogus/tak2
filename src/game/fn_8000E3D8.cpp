#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5D3C[];
struct List;
extern GP(List) lbl_80405778;              // object list (head at +0x14)

char* fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
int fn_80200778(void*, F32*, Vec3f*, F32*);   // trigger reference point
void fn_80200884(void*, Vec3f*);
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };
struct List {
    char pad[0x14];
    GP(ListNode) first;
    ListNode* First() { return first; }
    ListNode* Next(ListNode* n) { if (n) return n->next; return first; }
};

// Script: first trigger of type lbl_803C5D3C whose point is within range of object arg0 (or of
// the caller); if arg0 was given, the trigger is told the caller's position.
extern "C" void fn_8000E3D8(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f p = F(Vec3f, self, 0x34);
    if (o) p = F(Vec3f, o, 0x34);
    char* found = 0;
    ListNode* n = lbl_80405778->First();
    while (n) {
        char* t = n->obj;
        if ((F(unsigned, t, 0x0) & lbl_803C5D3C[0].mask) == lbl_803C5D3C[0].value) {
            float u, w;
            Vec3f q;
            if (fn_80200778(t, &u, &q, &w)) {
                Vec3f d = q - p;
                if ((d * d).Ref().Sum() < 0.0100000007f) {
                    if (o) fn_80200884(t, &F(Vec3f, self, 0x34));
                    found = t;
                    break;
                }
            }
        }
        n = lbl_80405778->Next(n);
    }
    fn_802AB564(a, b, (int)found);
}
// ppcdiff-run: PPC_POKE=0x80405778=0x92800000,0x92800014=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0,0x803C5D3C=0x1000,0x803C5D40=0xff00,0x92820000=0x2055,0x92821000=0x1055,a1+0xc8=0x92600000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40000000,0x92700038=0,0x9270003c=0 PPC_RET=fn_802AB650=0,fn_80200778=1 PPC_AFTER=fn_80200778:a3+0=0x3f800000;fn_80200778:a3+4=0;fn_80200778:a3+8=0
// ppcdiff-run: PPC_POKE=0x80405778=0x92800000,0x92800014=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0,0x803C5D3C=0x1000,0x803C5D40=0xff00,0x92820000=0x2055,0x92821000=0x1055,a1+0xc8=0x92600000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40000000,0x92700038=0,0x9270003c=0 PPC_RET=fn_802AB650=0x92700000,fn_80200778=1 PPC_AFTER=fn_80200778:a3+0=0x40000000;fn_80200778:a3+4=0;fn_80200778:a3+8=0
// ppcdiff-run: PPC_POKE=0x80405778=0x92800000,0x92800014=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0,0x803C5D3C=0x1000,0x803C5D40=0xff00,0x92820000=0x2055,0x92821000=0x1055,a1+0xc8=0x92600000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40000000,0x92700038=0,0x9270003c=0 PPC_RET=fn_802AB650=0x92700000,fn_80200778=1 PPC_AFTER=fn_80200778:a3+0=0x40800000;fn_80200778:a3+4=0;fn_80200778:a3+8=0
// ppcdiff-run: PPC_POKE=0x80405778=0x92800000,0x92800014=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0,0x803C5D3C=0x1000,0x803C5D40=0xff00,0x92820000=0x2055,0x92821000=0x1055,a1+0xc8=0x92600000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40000000,0x92700038=0,0x9270003c=0 PPC_RET=fn_802AB650=0,fn_80200778=0
// ppcdiff-run: PPC_POKE=0x80405778=0x92800000,0x92800014=0x92810000,0x92810000=0x92820000,0x92810014=0x92811000,0x92811000=0x92821000,0x92811014=0,0x803C5D3C=0x1000,0x803C5D40=0xff00,0x92820000=0x2055,0x92821000=0x1055,a1+0xc8=0x92600000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40000000,0x92700038=0,0x9270003c=0,0x92800014=0 PPC_RET=fn_802AB650=0
