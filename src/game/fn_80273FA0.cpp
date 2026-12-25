#include "port/types.h"
struct Hdr { U16 type; U16 flags; S32 size; };
typedef int (*Filter)(Hdr*);
typedef int (*Handler)(char* data, Hdr* h, GP(char)* out, S32* size);
struct HandlerEnt { GFN(int, fn, (char*, Hdr*, GP(char)*, S32*)); U16 type; char pad[6]; };   // 0xc
struct Rec { U16 id, id2; GP(char) base; S32 used; };
struct Loader {
    S32 flags;                           // +0x00
    char pad04[0x10];
    GP(char) data;                       // +0x14 file buffer
    GP(char) cur;                        // +0x18 read position
    char pad1c[0x24];
    S32 fileFlags;                       // +0x40
    S32 chunks;                          // +0x44
    char pad48[4];
    Hdr hdr;                             // +0x4c current chunk
    char pad54[0x38];
    GP(HandlerEnt) handlers;             // +0x8c
    S32 nHandlers;                       // +0x90
    S32 failed;                          // +0x94
    GP(Rec) first;                       // +0x98
    GP(Rec) rec;                         // +0x9c
    S32 wa0;
    GFN(void, once, (void));             // +0xa4
};
struct Curve { char pad[0x10]; S32 n; F32 a, b; F32 v[1]; };
struct CurveTable { U16 count, flags; };
extern "C" {
extern Loader lbl_803D6DE0;
extern S32 lbl_80406070;
extern S32 lbl_804057E0;                 // loading
extern S32 gVirtualPool[];               // load heap
extern GP(char) gSound;
Rec* Database__CreateHandle(const char*, char*);    // new record
int fn_80272F08(Rec*, int);
int fn_80275474(void);                   // open/check file
int Database__FinishLoadBuffer(int, int);
void LoadIdleCallback(void);
int Database__ReadObjectHeader(GP(char)*);              // next chunk  // out a1=1
void fn_80275818(char*);
void fn_801BC144(int);
void PPCSync(void);
char* Database__GetObjectName(Hdr*);
int Database__RegisterRecord(Rec*, int, char*, int, int, char*, int);   // add entry
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
int MemPool_SetCurrent(int);                    // select heap, returns the previous one
char* MemAlloc(int, int);             // aligned alloc
void* Memcpy(void*, const void*, unsigned int) asm("memcpy");   // not expanded inline
void fn_80275A68(char*);
Curve* dblGetItem(CurveTable*, int);
char* XmlParse(char*, int, int);
int fn_8025BDA4(char*, char*, Hdr*, GP(char)*, S32*);
int fn_802B78D4(const char*, char*, Hdr*, GP(char)*, S32*);
int fn_80282280(char*, Hdr*, GP(char)*, S32*);
int fn_80282384(char*, Hdr*, GP(char)*, S32*);
int Database__LoadChunk98(char*, Hdr*, GP(char)*, S32*);
int Database__LoadChunk96(char*, Hdr*, GP(char)*, S32*);
int Database__LoadChunk97(char*, Hdr*, GP(char)*, S32*);
int fn_80283410(char*, Hdr*, GP(char)*, S32*);
int fn_80283464(char*, Hdr*, GP(char)*, S32*);
int fn_802834B8(char*, Hdr*, GP(char)*, S32*);
int fn_8028350C(char*, Hdr*, GP(char)*, S32*);
int fn_80283554(char*, Hdr*, GP(char)*, S32*);
int fn_8028359C(char*, Hdr*, GP(char)*, S32*);
int fn_802835E4(char*, Hdr*, GP(char)*, S32*);
int fn_8028362C(char*, Hdr*, GP(char)*, S32*);
int Database__LoadChunk102(char*, Hdr*, GP(char)*, S32*);
int fn_80283764(char*, Hdr*, GP(char)*, S32*);
int fn_80283B10(char*, Hdr*, GP(char)*, S32*);
int fn_802837EC(char*, Hdr*, GP(char)*, S32*);
int fn_80283874(char*, Hdr*, GP(char)*, S32*);
int TextureMgr__RegisterTextureSet(char*, Hdr*, GP(char)*, S32*);
int fn_80281598(char*, Hdr*, GP(char)*, S32*);
int Database__LoadChunk257(char*, Hdr*, GP(char)*, S32*);
int Database__LoadChunk259(char*, Hdr*, GP(char)*, S32*);
int fn_80272530(char*, Hdr*, GP(char)*, S32*);
int Database__LoadChunk103(char*, Hdr*, GP(char)*, S32*);
int fn_80283B64(char*, Hdr*, GP(char)*, S32*);
int fn_80283BB8(char*, Hdr*, GP(char)*, S32*);
int fn_80283C0C(char*, Hdr*, GP(char)*, S32*);
int fn_80283C60(char*, Hdr*, GP(char)*, S32*);
int fn_802759C4(char*, Hdr*, GP(char)*, S32*);
int fn_80283D98(char*, Hdr*, GP(char)*, S32*);
int fn_80283DEC(char*, Hdr*, GP(char)*, S32*);
int SceneTree__LoadChunk(char*, Hdr*, GP(char)*, S32*);
int PartitionVolume__LoadChunk(char*, Hdr*, GP(char)*, S32*);
int fn_802841AC(char*, Hdr*, GP(char)*, S32*);
int fn_802774A4(char*, Hdr*, GP(char)*, S32*);
}
static inline U32 Swap32(U32 v)
{
    U32 r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
static inline float SwapF(float v)
{
    F32 r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
static inline void Swap(S32& x) { x = Swap32(x); }
static inline void Swap(F32& x) { x = SwapF(x); }
// The chunk stays in the file buffer.
#define KEEP_IN_PLACE() \
    out = data; \
    size = lbl_803D6DE0.hdr.size; \
    lbl_803D6DE0.hdr.flags &= ~1;
// Load the chunk file name: every chunk goes to its handler (built-in or registered) and the
// results are recorded under the file's record; returns the record, 0 on failure.
// filter may veto chunks; *outFirst gets the first chunk result.
extern "C" Rec* fn_80273FA0(const char* name, int keep, Filter filter, GP(char)* outFirst)
{
    Rec* rec = Database__CreateHandle(name, lbl_803D6DE0.data);
    lbl_803D6DE0.first = rec;
    lbl_803D6DE0.rec = rec;
    fn_80272F08(rec, 0xc);
    lbl_80406070 = 0;
    if (!fn_80275474()) {
        Database__FinishLoadBuffer(1, keep);
        return 0;
    }
    int n = lbl_803D6DE0.chunks;
    lbl_804057E0 = 1;
    char* first = 0;
    while (n--) {
        GP(char) data;
        GP(char) out;
        S32 size;
        LoadIdleCallback();
        Database__ReadObjectHeader(&data);
        out = 0;
        size = 0;
        if (filter && !filter(&lbl_803D6DE0.hdr)) {
            lbl_803D6DE0.hdr.type = 0x999;
            lbl_803D6DE0.hdr.flags |= 1;
        }
        switch (lbl_803D6DE0.hdr.type) {
        case 0x20: case 0x21: case 0x27:
            fn_80282280(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x22: case 0x23: case 0x28:
            fn_80282384(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x62:
            Database__LoadChunk98(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x60:
            Database__LoadChunk96(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x61:
            Database__LoadChunk97(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x203:
            fn_80283410(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x210:
            fn_80283464(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x201:
            fn_802834B8(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x600:
            fn_8028350C(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x601:
            fn_80283554(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x608:
            fn_8028359C(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x610:
            fn_802835E4(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x63:
            fn_8028362C(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x66:
            Database__LoadChunk102(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x65:
            fn_80283764(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x64:
            fn_80283B10(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x6a:
            fn_802837EC(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x6c:
            fn_80283874(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x82: case 0x86:
            fn_802B78D4(name, data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x87:
            TextureMgr__RegisterTextureSet(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x100:
            fn_80281598(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x101:
            Database__LoadChunk257(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x103:
            Database__LoadChunk259(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x25: case 0x26:
            fn_80272530(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x67:
            Database__LoadChunk103(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x206:
            fn_80283B64(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x207:
            fn_80283BB8(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x208:
            fn_80283C0C(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x205:
            fn_80283C60(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x83: case 0x84: case 0x85: case 0x88: case 0x89: case 0x8a: case 0x8b:
            fn_802759C4(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x90:
            fn_80283D98(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x91:
            fn_80283DEC(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x68:
            SceneTree__LoadChunk(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x69:
            PartitionVolume__LoadChunk(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x200:
            fn_802841AC(data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x202:
            lbl_803D6DE0.hdr.flags |= 1;
            break;
        case 0x209:
            fn_802774A4(data, &lbl_803D6DE0.hdr, &out, &size);
            lbl_803D6DE0.hdr.flags |= 1;
            break;
        case 0x280: case 0x281: case 0x282: case 0x283:
            KEEP_IN_PLACE()
            break;
        case 0x403:
            KEEP_IN_PLACE()
            break;
        case 0x402: case 0x404: case 0x500: {
            int s = OSDisableInterrupts();
            OSDisableScheduler();
            OSRestoreInterrupts(s);
            int old = MemPool_SetCurrent(gVirtualPool[0]);
            char* p = MemAlloc(lbl_803D6DE0.hdr.size, 8);
            MemPool_SetCurrent(old);
            s = OSDisableInterrupts();
            OSEnableScheduler();
            OSRestoreInterrupts(s);
            if (!p) {
                KEEP_IN_PLACE()
            } else {
                Memcpy(p, data, lbl_803D6DE0.hdr.size);
                lbl_803D6DE0.hdr.flags |= 1;
                out = p;
                size = lbl_803D6DE0.hdr.size;
            }
            break;
        }
        case 0x92: {
            fn_80275A68(data);
            CurveTable* t = (CurveTable*)data;
            for (int i = 0; i < t->count; i++) {
                Curve* e = dblGetItem(t, i);
                Swap(e->n);
                Swap(e->a);
                Swap(e->b);
                F32* v = e->v;
                for (int j = 0; j < e->n * 3 + 1; j++) {
                    Swap(v[0]);
                    Swap(v[1]);
                    v += 2;
                }
            }
            KEEP_IN_PLACE()
            break;
        }
        case 0x400:
            out = XmlParse(data, lbl_803D6DE0.hdr.size, 1);
            lbl_803D6DE0.hdr.flags |= 1;
            break;
        case 0x998:
            rec = Database__CreateHandle(data, 0);
            lbl_803D6DE0.rec = rec;
            fn_80272F08(rec, 0xc);
            if (lbl_803D6DE0.flags & 4) lbl_803D6DE0.hdr.flags &= ~1;
            break;
        case 0x302:
            fn_8025BDA4(gSound, data, &lbl_803D6DE0.hdr, &out, &size);
            break;
        case 0x6b: case 0x300: case 0x301: case 0x999:
            break;
        default:
            for (int i = 0; i < lbl_803D6DE0.nHandlers; i++) {
                if (lbl_803D6DE0.handlers[i].type == lbl_803D6DE0.hdr.type) {
                    lbl_803D6DE0.handlers[i].fn(data, &lbl_803D6DE0.hdr, &out, &size);
                    break;
                }
            }
            break;
        }
        if (out) {
            Database__RegisterRecord(rec, 0xc, out, lbl_803D6DE0.hdr.type, 0, Database__GetObjectName(&lbl_803D6DE0.hdr), size);
            if (!first) first = out;
        }
        fn_80275818(out);
        if (lbl_803D6DE0.once) {
            lbl_803D6DE0.once();
            lbl_803D6DE0.once = 0;
        }
        if (lbl_803D6DE0.flags & 0x10) fn_801BC144(1);
    }
    PPCSync();
    lbl_804057E0 = 0;
    lbl_803D6DE0.rec = 0;
    int done = 0;
    if ((lbl_803D6DE0.fileFlags & 1) || lbl_803D6DE0.cur == lbl_803D6DE0.data) done = 1;
    rec = lbl_803D6DE0.first;
    rec->used = lbl_803D6DE0.cur - rec->base;
    if (done || keep) {
        rec->base = 0;
        rec->used = 0;
    }
    if (!Database__FinishLoadBuffer(done, keep)) return 0;
    if (outFirst) *outFirst = first;
    return rec;
}
