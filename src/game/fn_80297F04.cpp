// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct Block;
struct Vec2 {
    F32 x, y;
    void Set(float a, float b) { x = a; y = b; }
};
extern "C" {
char* fn_801BA0CC(unsigned, int);
void fn_801BADE8(void*);
}
struct Block {
    GP(Block) next;
    GP(Block) prev;
    GP(char) data;
    U32 size;
    U32 used;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Block(unsigned n)
    {
        data = fn_801BA0CC(n, 0x20);
        fn_801BADE8(data);
        size = n;
        used = 0;
    }
    char* Alloc(unsigned n)
    {
        if (size - used >= n) {
            char* p = data + used;
            used += n;
            return p;
        }
        return 0;
    }
};
struct BlockList {
    GP(Block) head;
    GP(Block) tail;
    S32 pad;
    S32 count;
    void AddHead(Block* c)
    {
        if (!head) {
            tail = c;
            head = c;
            c->next = 0;
            c->prev = 0;
        } else {
            c->next = head;
            c->prev = 0;
            head->prev = c;
            head = c;
        }
        count++;
    }
};
struct FrameHeap {
    BlockList l;
    char* Alloc(unsigned n)
    {
        Block* b = l.head;
        char* p = 0;
        while (b && !p) {
            p = b->Alloc(n);
            if (!p) b = b->next;
        }
        if (!p) {
            b = new Block(0x8000);
            fn_801BADE8(b);
            p = b->Alloc(n);
            l.AddHead(b);
        }
        return p;
    }
};
struct Quads {
    char pad[0x474];
    GP(char) pos;
    GP(Vec2) uv;
    GP(char) col;
};
extern "C" {
extern GP(FrameHeap) lbl_8040586C;
extern S32 lbl_80406024;
extern Vec2 lbl_803D578C[4];
extern Quads lbl_803D62B4;
void fn_80297EB0(void);
void fn_802B8E6C(int, int, int, void*);
void fn_802B8D7C(int);
void fn_802B8F4C(int, int, int, void*);
void fn_802B8EDC(int, int, int, void*);
}
extern "C" void fn_80297F04(S32* o)
{
    if (lbl_80406024 == 0) {
        Vec2* p = lbl_803D578C;
        lbl_80406024 = 1;
        p->Set(0.0f, 0.0f); p++;
        p->Set(1.0f, 0.0f); p++;
        p->Set(1.0f, 1.0f); p++;
        p->Set(0.0f, 1.0f);
    }
    fn_80297EB0();
    lbl_803D62B4.pos = lbl_8040586C->Alloc(0x2580);
    lbl_803D62B4.uv = lbl_803D578C;
    lbl_803D62B4.col = lbl_8040586C->Alloc(0x320);
    fn_802B8E6C(3, 1, 0, lbl_803D62B4.pos);
    fn_802B8D7C(0);
    fn_802B8F4C(2, 1, 0, lbl_803D62B4.uv);
    fn_802B8D7C(3);
    fn_802B8EDC(4, 0, 0, lbl_803D62B4.col);
    fn_802B8D7C(1);
    *o = 0;
}
