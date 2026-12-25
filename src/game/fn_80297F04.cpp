#include "port/types.h"
struct Block;
struct Vec2 {
    F32 x, y;
    void Set(float a, float b) { x = a; y = b; }
};
extern "C" {
char* MemAlloc(unsigned, int);
void MemDebugStub(void*);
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
        data = MemAlloc(n, 0x20);
        MemDebugStub(data);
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
            MemDebugStub(b);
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
extern Quads gParticleSystem;
int ParticleMgr__FlushVertexBuffers(void);
void VertexStream__SetPositionArray(int, int, int, void*);
void VertexStream__Enable(int);
void VertexStream__SetTexCoordArray(int, int, int, void*);
void VertexStream__SetNormalArray(int, int, int, void*);
}
extern "C" int fn_80297F04(S32* o)
{
    if (lbl_80406024 == 0) {
        Vec2* p = lbl_803D578C;
        lbl_80406024 = 1;
        p->Set(0.0f, 0.0f); p++;
        p->Set(1.0f, 0.0f); p++;
        p->Set(1.0f, 1.0f); p++;
        p->Set(0.0f, 1.0f);
    }
    ParticleMgr__FlushVertexBuffers();
    gParticleSystem.pos = lbl_8040586C->Alloc(0x2580);
    gParticleSystem.uv = lbl_803D578C;
    gParticleSystem.col = lbl_8040586C->Alloc(0x320);
    VertexStream__SetPositionArray(3, 1, 0, gParticleSystem.pos);
    VertexStream__Enable(0);
    VertexStream__SetTexCoordArray(2, 1, 0, gParticleSystem.uv);
    VertexStream__Enable(3);
    VertexStream__SetNormalArray(4, 0, 0, gParticleSystem.col);
    VertexStream__Enable(1);
    *o = 0;
}
