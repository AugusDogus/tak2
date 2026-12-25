// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct ChainVt { char pad[8]; S16 delAdj; char pad1[2]; GFN(void, del, (char*, int)); char pad2[0x20]; S16 hasAdj; char pad3[2]; GFN(int, has, (char*, char*)); };
struct Bone { char pad[0xb0]; char name[0x40]; };
struct BoneTable { U16 count; char pad[2]; GP(Bone) bones; };
struct Skeleton { char pad[0xc]; GP(BoneTable) table; };
struct BoneChain { GP(BoneChain) child; char pad[0x34 - 4]; GP(ChainVt) vt; char pad2[0x17c - 0x38]; GP(BoneChain) next; char pad3[0xc]; };
struct BoneChainSet { GP(BoneChain) first; char pad[8]; };
char* strncpy(char*, const char*, unsigned int);
void* Heap_New(unsigned int);
BoneChain* fn_8023A170(void*);
int fn_8023A238(BoneChain*, Skeleton*, char*);
void BoneChainSet__Destroy(BoneChainSet*, int);
int DynamicBoneChain__LinkIfSameRoot(BoneChain*, BoneChain*);
BoneChainSet* fn_80239820(void*);
unsigned char fn_8023A764(BoneChain*);
void BoneChainSet__RegisterSkeletonCallback(BoneChainSet*, Skeleton*, int);
}
static inline int Has(BoneChain* c, char* name) { return c->vt->has((char*)c + c->vt->hasAdj, name); }
static inline void Delete(BoneChain* c) { if (c) c->vt->del((char*)c + c->vt->delAdj, 3); }
static inline void Delete(BoneChainSet* s) { if (s) BoneChainSet__Destroy(s, 3); }
static inline void SetNext(BoneChain* c, BoneChain* next) { c->next = next; }
static inline void Insert(BoneChainSet* s, BoneChain* c)
{
    unsigned root = fn_8023A764(c);
    if (root < fn_8023A764(s->first)) {
        c->next = s->first;
        s->first = c;
    } else {
        BoneChain* p = s->first;
        BoneChain* q;
        while ((q = p->next) != 0 && root >= fn_8023A764(q))
            p = q;
        c->next = q;
        p->next = c;
    }
}
extern "C" BoneChainSet* BoneChainSet__CreateFromModel(Skeleton* skel)
{
    char name[16];
    BoneChainSet* set = 0;
    BoneTable* table = skel->table;
    if (table == 0) return 0;
    Bone* bone = table->bones;
    if (bone == 0) return 0;
    for (int i = 0; i < table->count; i++, bone++) {
        for (int j = 0; j < 16; j++) {
            if ((unsigned char)bone->name[j] == '!') {
                strncpy(name, bone->name, j);
                name[j] = 0;
                if (set == 0 || !Has(set->first, name)) {
                    BoneChain* c = fn_8023A170(Heap_New(sizeof(BoneChain)));
                    if (c == 0 || !fn_8023A238(c, skel, name)) {
                        Delete(c);
                        Delete(set);
                        return 0;
                    }
                    BoneChain* same = 0;
                    if (set != 0) {
                        same = set->first;
                        while (same != 0) {
                            if (DynamicBoneChain__LinkIfSameRoot(same, c)) break;
                            same = same->next;
                        }
                    }
                    if (same == 0) {
                        if (set == 0) {
                            set = fn_80239820(Heap_New(sizeof(BoneChainSet)));
                            if (set == 0) {
                                Delete(c);
                                return 0;
                            }
                            set->first = c;
                            SetNext(c, 0);
                        } else {
                            Insert(set, c);
                        }
                    }
                }
                break;
            }
        }
    }
    if (set != 0) {
        int mask = 0;
        for (BoneChain* c = set->first; c != 0; c = c->next) {
            for (BoneChain* k = c->child; k != 0; k = k->child)
                k->next = c->next;
            mask |= 1 << fn_8023A764(c);
        }
        BoneChainSet__RegisterSkeletonCallback(set, skel, mask);
    }
    return set;
}
