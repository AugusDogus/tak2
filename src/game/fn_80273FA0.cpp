// ppcdiff-run: PPC_SEEDSTUB=1
struct Hdr { unsigned short type; unsigned short flags; int size; };
typedef int (*Filter)(Hdr*);
typedef void (*Handler)(char* data, Hdr* h, char** out, int* size);
struct HandlerEnt { Handler fn; unsigned short type; char pad[6]; };   // 0xc
struct Rec { unsigned short id, id2; char* base; int used; };
struct Loader {
    int flags;                           // +0x00
    char pad04[0x10];
    char* data;                          // +0x14 file buffer
    char* cur;                           // +0x18 read position
    char pad1c[0x24];
    int flags40;                         // +0x40
    int chunks;                          // +0x44
    char pad48[4];
    Hdr hdr;                             // +0x4c
    char pad54[0x38];
    HandlerEnt* handlers;                // +0x8c
    int nHandlers;                       // +0x90
    int failed;                          // +0x94
    Rec* first;                          // +0x98
    Rec* rec;                            // +0x9c
    int wa0;
    void (*once)(void);                  // +0xa4
};
struct Swap92 { char pad[0x10]; int n; float a, b; float v[1]; };
struct Tbl92 { unsigned short count; };
extern "C" {
extern Loader lbl_803D6DE0;
extern int lbl_80406070;
extern int lbl_804057E0;                 // loading
extern int lbl_803A693C[];               // load heap
extern char* lbl_80405788;
Rec* fn_80274B68(const char*, char*);    // new record
void fn_80272F08(Rec*, int);
int fn_80275474(void);                   // open/check file
int fn_80275938(int, int);
void fn_8029955C(void);
void fn_802756BC(char**);                // next chunk  // out a1=1
void fn_80275818(char*);
void fn_801BC144(int);
void fn_80196E34(void);
char* fn_80273A7C(Hdr*);
void fn_80272F38(Rec*, int, char*, int, int, char*, int);   // add entry
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
int fn_801BA014(int);                    // select heap, returns the previous one
char* fn_801BA0CC(int, int);             // aligned alloc
void* memcpy(void*, const void*, unsigned int);
void fn_80275A68(char*);
Swap92* fn_80275B34(Tbl92*, int);
char* fn_803443CC(char*, int, int);
void fn_8025BDA4(char*, char*, Hdr*, char**, int*);
void fn_802B78D4(const char*, char*, Hdr*, char**, int*);
void fn_80282280(char*, Hdr*, char**, int*);
void fn_80282384(char*, Hdr*, char**, int*);
void fn_802830C8(char*, Hdr*, char**, int*);
void fn_80277384(char*, Hdr*, char**, int*);
void fn_80283220(char*, Hdr*, char**, int*);
void fn_80283410(char*, Hdr*, char**, int*);
void fn_80283464(char*, Hdr*, char**, int*);
void fn_802834B8(char*, Hdr*, char**, int*);
void fn_8028350C(char*, Hdr*, char**, int*);
void fn_80283554(char*, Hdr*, char**, int*);
void fn_8028359C(char*, Hdr*, char**, int*);
void fn_802835E4(char*, Hdr*, char**, int*);
void fn_8028362C(char*, Hdr*, char**, int*);
void fn_8028364C(char*, Hdr*, char**, int*);
void fn_80283764(char*, Hdr*, char**, int*);
void fn_80283B10(char*, Hdr*, char**, int*);
void fn_802837EC(char*, Hdr*, char**, int*);
void fn_80283874(char*, Hdr*, char**, int*);
void fn_802B7E10(char*, Hdr*, char**, int*);
void fn_80281598(char*, Hdr*, char**, int*);
void fn_802824D8(char*, Hdr*, char**, int*);
void fn_80282544(char*, Hdr*, char**, int*);
void fn_80272530(char*, Hdr*, char**, int*);
void fn_802B81D8(char*, Hdr*, char**, int*);
void fn_80283B64(char*, Hdr*, char**, int*);
void fn_80283BB8(char*, Hdr*, char**, int*);
void fn_80283C0C(char*, Hdr*, char**, int*);
void fn_80283C60(char*, Hdr*, char**, int*);
void fn_802759C4(char*, Hdr*, char**, int*);
void fn_80283D98(char*, Hdr*, char**, int*);
void fn_80283DEC(char*, Hdr*, char**, int*);
void fn_80284080(char*, Hdr*, char**, int*);
void fn_80284100(char*, Hdr*, char**, int*);
void fn_802841AC(char*, Hdr*, char**, int*);
void fn_802774A4(char*, Hdr*, char**, int*);
}
static inline int Swap32(int v)
{
    union { int i; char b[4]; } a, r;
    a.i = v;
    r.b[0] = a.b[3]; r.b[1] = a.b[2]; r.b[2] = a.b[1]; r.b[3] = a.b[0];
    return r.i;
}
static inline float SwapF(float v)
{
    union { float f; char b[4]; } a, r;
    a.f = v;
    r.b[0] = a.b[3]; r.b[1] = a.b[2]; r.b[2] = a.b[1]; r.b[3] = a.b[0];
    return r.f;
}
// Load the chunk file name: every chunk goes to its handler (built-in or registered) and the
// results are recorded under the file's record; returns the record, 0 on failure.
// filter may veto chunks; *outFirst gets the first chunk result.
extern "C" Rec* fn_80273FA0(const char* name, int keep, Filter filter, char** outFirst)
{
    Loader* l = &lbl_803D6DE0;
    Rec* rec = fn_80274B68(name, l->data);
    l->first = rec;
    l->rec = rec;
    fn_80272F08(rec, 0xc);
    lbl_80406070 = 0;
    if (!fn_80275474()) {
        fn_80275938(1, keep);
        return 0;
    }
    int n = l->chunks;
    lbl_804057E0 = 1;
    char* first = 0;
    while (n--) {
        char* data;
        fn_8029955C();
        fn_802756BC(&data);
        char* out = 0;
        int size = 0;
        Hdr* h = &l->hdr;
        if (filter && !filter(h)) {
            h->type = 0x999;
            h->flags |= 1;
        }
        switch (h->type) {
        case 0x20: case 0x21: case 0x27: fn_80282280(data, h, &out, &size); break;
        case 0x22: case 0x23: case 0x28: fn_80282384(data, h, &out, &size); break;
        case 0x25: case 0x26: fn_80272530(data, h, &out, &size); break;
        case 0x60: fn_80277384(data, h, &out, &size); break;
        case 0x61: fn_80283220(data, h, &out, &size); break;
        case 0x62: fn_802830C8(data, h, &out, &size); break;
        case 0x63: fn_8028362C(data, h, &out, &size); break;
        case 0x64: fn_80283B10(data, h, &out, &size); break;
        case 0x65: fn_80283764(data, h, &out, &size); break;
        case 0x66: fn_8028364C(data, h, &out, &size); break;
        case 0x67: fn_802B81D8(data, h, &out, &size); break;
        case 0x68: fn_80284080(data, h, &out, &size); break;
        case 0x69: fn_80284100(data, h, &out, &size); break;
        case 0x6a: fn_802837EC(data, h, &out, &size); break;
        case 0x6c: fn_80283874(data, h, &out, &size); break;
        case 0x6b: case 0x300: case 0x301: case 0x999: break;
        case 0x82: case 0x86: fn_802B78D4(name, data, h, &out, &size); break;
        case 0x83: case 0x84: case 0x85: case 0x88: case 0x89: case 0x8a: case 0x8b:
            fn_802759C4(data, h, &out, &size); break;
        case 0x87: fn_802B7E10(data, h, &out, &size); break;
        case 0x90: fn_80283D98(data, h, &out, &size); break;
        case 0x91: fn_80283DEC(data, h, &out, &size); break;
        case 0x92: {
            fn_80275A68(data);
            Tbl92* t = (Tbl92*)data;
            for (int i = 0; i < t->count; i++) {
                Swap92* e = fn_80275B34(t, i);
                e->n = Swap32(e->n);
                e->a = SwapF(e->a);
                e->b = SwapF(e->b);
                float* v = e->v;
                for (int j = 0; j < e->n * 3 + 1; j++) {
                    v[0] = SwapF(v[0]);
                    v[1] = SwapF(v[1]);
                    v += 2;
                }
            }
            h->flags &= ~1;
            out = data;
            size = h->size;
            break;
        }
        case 0x100: fn_80281598(data, h, &out, &size); break;
        case 0x101: fn_802824D8(data, h, &out, &size); break;
        case 0x103: fn_80282544(data, h, &out, &size); break;
        case 0x200: fn_802841AC(data, h, &out, &size); break;
        case 0x201: fn_802834B8(data, h, &out, &size); break;
        case 0x202: h->flags |= 1; break;
        case 0x203: fn_80283410(data, h, &out, &size); break;
        case 0x205: fn_80283C60(data, h, &out, &size); break;
        case 0x206: fn_80283B64(data, h, &out, &size); break;
        case 0x207: fn_80283BB8(data, h, &out, &size); break;
        case 0x208: fn_80283C0C(data, h, &out, &size); break;
        case 0x209: fn_802774A4(data, h, &out, &size); h->flags |= 1; break;
        case 0x210: fn_80283464(data, h, &out, &size); break;
        case 0x280: case 0x281: case 0x282: case 0x283: case 0x403:
            h->flags &= ~1;
            out = data;
            size = h->size;
            break;
        case 0x302: fn_8025BDA4(lbl_80405788, data, h, &out, &size); break;
        case 0x400:
            out = fn_803443CC(data, h->size, 1);
            h->flags |= 1;
            break;
        case 0x402: case 0x404: case 0x500: {
            int s = OSDisableInterrupts();
            OSDisableScheduler();
            OSRestoreInterrupts(s);
            int old = fn_801BA014(lbl_803A693C[0]);
            char* p = fn_801BA0CC(h->size, 8);
            fn_801BA014(old);
            s = OSDisableInterrupts();
            OSEnableScheduler();
            OSRestoreInterrupts(s);
            if (!p) {
                h->flags &= ~1;
                out = data;
                size = h->size;
            } else {
                memcpy(p, data, h->size);
                h->flags |= 1;
                out = p;
                size = h->size;
            }
            break;
        }
        case 0x600: fn_8028350C(data, h, &out, &size); break;
        case 0x601: fn_80283554(data, h, &out, &size); break;
        case 0x608: fn_8028359C(data, h, &out, &size); break;
        case 0x610: fn_802835E4(data, h, &out, &size); break;
        case 0x998:
            rec = fn_80274B68(data, 0);
            l->rec = rec;
            fn_80272F08(rec, 0xc);
            if (l->flags & 4) h->flags &= ~1;
            break;
        default:
            for (int i = 0; i < l->nHandlers; i++) {
                if (l->handlers[i].type == h->type) {
                    l->handlers[i].fn(data, h, &out, &size);
                    break;
                }
            }
            break;
        }
        if (out) {
            int type = h->type;
            fn_80272F38(rec, 0xc, out, type, 0, fn_80273A7C(h), size);
            if (!first) first = out;
        }
        fn_80275818(out);
        if (l->once) {
            l->once();
            l->once = 0;
        }
        if (l->flags & 0x10) fn_801BC144(1);
    }
    fn_80196E34();
    lbl_804057E0 = 0;
    l->rec = 0;
    int done = 0;
    if ((l->flags40 & 1) || l->cur == l->data) done = 1;
    Rec* r = l->first;
    r->used = l->cur - r->base;
    if (done || keep) {
        r->used = 0;
        r->base = 0;
    }
    if (!fn_80275938(done, keep)) return 0;
    if (outFirst) *outFirst = first;
    return r;
}
