#include "port/types.h"
extern "C" {
void fn_801C6074(void*, int);            // element dtor
void memmove(void*, const void*, int);
void memset(void*, int, int);
int fn_80190C20(const char*, const char*);   // compare names
}
struct Ring {
    GP(S32) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 b;
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    int Get(int i) const {
        int n = r->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return r->data[i];
    }
    S32* GetP(int i) const {
        int n = r->count;
        S32* d = r->data;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return d + i;
    }
    int Remove(int idx) {
        Ring* q = r;
        if (idx < 0) idx = q->count - 1;
        else if (idx >= q->count) return 0;
        S32* at = q->data + idx;
        int m = q->count - (idx + 1);
        if (m > 0) memmove(at, at + 1, m * 4);
        int c = q->count - 1;
        q->count = c;
        if (q->clear) memset(q->data + c, 0, 4);
        return 1;
    }
};
struct Mgr {
    S32 cur;
    S32 on;
    RingRef ring;                        // +8
    S32 sel;
    GP(char) line;
    S32 lineSize;
};
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92100000,0x9200000c=1,0x92000014=0x92400000,0x92000018=64,0x92100000=0x92200000,0x92100004=3,0x92100008=8,0x92100010=1,0x92200000=0x92300000,0x92300020=1,0x92200004=0x92300100,0x92300120=0,0x92200008=0x92300200,0x92300220=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92100000,0x9200000c=0,0x92000014=0x0,0x92000018=64,0x92100000=0x92200000,0x92100004=3,0x92100008=8,0x92100010=0,0x92200000=0x92300000,0x92300020=0,0x92200004=0x92300100,0x92300120=0,0x92200008=0x92300200,0x92300220=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92100000,0x9200000c=1,0x92000014=0x92400000,0x92000018=64,0x92100000=0x92200000,0x92100004=3,0x92100008=8,0x92100010=1,0x92200000=0x92300000,0x92300020=0,0x92200004=0x92300100,0x92300120=0,0x92200008=0x92300200,0x92300220=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92100000,0x9200000c=1,0x92000014=0x92400000,0x92000018=64,0x92100000=0x92200000,0x92100004=3,0x92100008=8,0x92100010=0,0x92200000=0x92300000,0x92300020=1,0x92200004=0x92300100,0x92300120=1,0x92200008=0x92300200,0x92300220=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92100000,0x9200000c=1,0x92000014=0x0,0x92000018=64,0x92100000=0x92200000,0x92100004=0,0x92100008=8,0x92100010=1
// ppcdiff-plain: off random ring counts never finish (step limit); the steered runs build the ring
// Delete every element without the keep flag (+0x20), then the line buffer.
extern "C" void fn_801C324C(Mgr* o)
{
    int i = 0;
    while (i < o->ring.r->count) {
        if (*(S32*)((char*)o->ring.Get(i) + 0x20)) {
            i++;
            continue;
        }
        RingRef* rr = &o->ring;
        if (rr->owns) {
            S32* p = rr->GetP(i);
            if (p && *p) fn_801C6074((void*)*p, 3);
        }
        rr->Remove(i);
    }
    if (o->line) delete[] o->line;
    o->lineSize = 0;
    o->line = 0;
}
