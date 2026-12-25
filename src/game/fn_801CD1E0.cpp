#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "game/nodepool.h"
struct V3 { F32 x, y, z; };
extern "C" {
int SceneMgr__FindSceneByType(int z);
int fn_8029D254(int s);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
void fn_8029CDB4(int h, int z);
void fn_801CCA50(void* o);
void LoadIdleCallback();
void PartitionMgr__ServiceFileRead(void* o);
void PartitionMgr__LoadNextPartition(void* o, int z);
int PartitionMgr__IsBusy(void* o);
}
// As NpAddBlock but the value is passed by const reference (the original copies it to a stack temporary).
static inline int AddRef(Array<GP(char)>* a, char* const& v) {
    int n = a->count;
    if (n == a->cap) {
        int oldSize = n * 4;
        int newSize = (n + a->grow) * 4;
        GP(char)* nd = (GP(char)*)new char[newSize];
        if (!nd) return 0;
        if (a->data) {
            memcpy(nd, a->data, oldSize);
            if (a->data) delete a->data;
        }
        a->data = nd;
        a->cap = a->cap + a->grow;
        if (a->clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
    }
    GP(char)* d = a->data;
    GP(char)* at = d + n;
    int tail = a->count - n;
    if (tail) memmove(at + 1, at, tail * 4);
    d[n] = v;
    a->count++;
    return 1;
}
typedef GP(char) GPChar;   // a guest pointer cell (4 bytes on both sides)
// Array with explicit (capacity, grow) constructor.
struct Blocks {
    GP(GP(char)) data; S32 count; S32 cap; S32 grow; S32 clearOnFree; S32 f14;
    Blocks(int c, int g) {
        data = new GPChar[c];
        cap = c;
        grow = g;
        count = 0;
        clearOnFree = 0;
        f14 = 0;
    }
};
// Free-list pool of 0x20-byte nodes: {head, nodes per block, blocks, unused}.
struct Pool {
    GP(char) head; S32 count; GP(Blocks) blocks; S32 f;
    Pool(int cnt) {
        count = cnt;
        head = 0;
        f = 0;
        blocks = new Blocks(8, 4);
        char* blk = new char[0x200];
        if (blk && AddRef((Array<GP(char)>*)blocks, blk)) {
            char* first;
            char* last;
            char* n = blk;
            for (unsigned i = 0; i < 0x10; i++) {
                if (i == 0) first = n;
                if (i == 0xf) last = n;
                *(GP(char)*)n = n + 0x20;
                n += 0x20;
            }
            *(GP(char)*)last = head;
            head = first;
        }
    }
};
// Create the node pool of the item list (16 nodes per block), then run the setup loop: feed the n 3-float points of pts to the global at +0x2c4, then iterate the update steps until nothing is pending.
extern "C" void fn_801CD1E0(char* o, int n, F32* pts)
{
    Pool* p = new Pool(0x10);
    F(Pool*, o, 0x160) = p;
    int h = SceneMgr__FindSceneByType(0);
    if (fn_8029D254(h)) {
        V3* src = (V3*)pts;
        for (int i = 0; i < n; i++) {
            F(V3, h, 0x2c4) = src[i];
            fn_8029CDB4(h, 0);
        }
        fn_801CCA50(o);
        do {
            LoadIdleCallback();
            PartitionMgr__ServiceFileRead(o);
            PartitionMgr__LoadNextPartition(o, 0);
        } while (PartitionMgr__IsBusy(o));
    }
}
