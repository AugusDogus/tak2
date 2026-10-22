#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=0xdb,0x926201fc=0xdb
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=1 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=0xe1,0x926201fc=0xe1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=2 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=0xd9,0x926201fc=0xd9
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=3 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=0xc3,0x926201fc=0xc3
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=0xdb,0x926201fc=0xdb,0x92600034=0,0x92620034=0x47000000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=5,0x926201fc=5 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802AB650=9
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80405778;              // object lists (+0x2c active, +0x20 hidden)
extern char lbl_803D5340[];             // message dispatcher
extern TypeId lbl_803C5D4C[];
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);
void fn_801CA81C(void*, int, int, void*, void*);
void fn_80252418(char*);                // hide (moves to the hidden list)
void fn_802523D0(char*);                // show (moves to the active list)
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script (object, kind, range2): hide every type 5D4C object of the given kind (state 0xdb,
// 0xe1, 0xd9, 0xc3) farther than sqrt(range2) from the object, and show hidden ones within it.
// Hiding/showing moves the node between lists, so iteration resumes from the previous node.
extern "C" void fn_800278C0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int kind = fn_802AB650(a, b);
    float r2 = fn_802AB6B8(a, b);
    int st;
    switch (kind) {
    case 0: st = 0xdb; break;
    case 1: st = 0xe1; break;
    case 2: st = 0xd9; break;
    case 3: st = 0xc3; break;
    default: return;
    }
    Vec3f c = F(Vec3f, o, 0x34);
    ListNode* prev = 0;
    ListNode* it = F(ListNode*, lbl_80405778, 0x2c);
    while (it) {
        char* t = it->obj;
        if ((F(unsigned, t, 0) & lbl_803C5D4C[0].mask) == lbl_803C5D4C[0].value && F(int, t, 0x1fc) == st) {
            Vec3f d;
            d = F(Vec3f, t, 0x34) - c;
            if ((d * d).Ref().Sum() > r2) {
                fn_801CA81C(lbl_803D5340, 0x2014f, 0, 0, t);
                fn_80252418(t);
                it = prev;
            }
        }
        prev = it;
        char* L = lbl_80405778;
        if (it) it = it->next;
        else it = F(ListNode*, L, 0x2c);
    }
    prev = 0;
    it = F(ListNode*, lbl_80405778, 0x20);
    while (it) {
        char* t = it->obj;
        if ((F(unsigned, t, 0) & lbl_803C5D4C[0].mask) == lbl_803C5D4C[0].value && F(int, t, 0x1fc) == st) {
            Vec3f d;
            d = F(Vec3f, t, 0x34) - c;
            float s2 = (d * d).Ref().Sum();
            if (s2 < r2) {
                fn_801CA81C(lbl_803D5340, 0x2014f, 1, 0, t);
                fn_802523D0(t);
                it = prev;
            }
        }
        prev = it;
        char* L = lbl_80405778;
        if (it) it = it->next;
        else it = F(ListNode*, L, 0x20);
    }
}
