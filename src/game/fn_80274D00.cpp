#include "port/types.h"
struct Item { char pad[0x38]; GP(void) p38; };
struct Set { U16 count; U16 flags; };
extern "C" {
Item* dblGetItem(Set*, int);
void RenderInstance__ReleaseRuntimeData(Item*);
void TextureMgr__UnloadTextureSet(void*);
void fn_802B80C4(void*);
int Database__FreeObjectData(void*);
void Database__UnloadType(void*);
void Heap_Delete(void*);
void XmlFree(void*);
int MemFree(void*);
}
// Frees the data of resource t of the given kind.
extern "C" void fn_80274D00(Set* t, int kind)
{
    int i;
    Set* fr = 0;
    switch (kind) {
    case 0x60:
        for (i = 0; i < t->count; i++) RenderInstance__ReleaseRuntimeData(dblGetItem(t, i));
        break;
    case 0x82:
    case 0x86:
        TextureMgr__UnloadTextureSet(t);
        break;
    case 0x87:
        fn_802B80C4(t);
        break;
    case 0x20:
    case 0x21:
    case 0x27:
        Database__FreeObjectData(t);
        Database__UnloadType(t);
        break;
    case 0x22:
    case 0x23:
    case 0x28:
        for (i = 0; i < t->count; i++) {
            Item* c = dblGetItem(t, i);
            Database__FreeObjectData(c);
            Database__UnloadType(c);
        }
        break;
    case 0x25:
    case 0x26:
    case 0x100:
        Database__UnloadType(t);
        fr = t;
        break;
    case 0x69:
        for (i = 0; i < t->count; i++) {
            Item* c = dblGetItem(t, i);
            if (c->p38) {
                Heap_Delete(c->p38);
                c->p38 = 0;
            }
        }
        break;
    case 0x400:
        XmlFree(t);
        break;
    case 0x402:
    case 0x404:
    case 0x500:
        fr = t;
        break;
    case 0x64: case 0x65: case 0x66: case 0x67: case 0x68:
    case 0x6a:
    case 0x6c:
    case 0x83: case 0x84: case 0x85:
    case 0x88:
    case 0x8a: case 0x8b:
    case 0x90:
    case 0x92:
    case 0x103:
    case 0x200:
    case 0x202:
    case 0x205:
    case 0x210:
    case 0x280: case 0x281: case 0x282: case 0x283:
    case 0x300: case 0x301:
    case 0x600: case 0x601:
    case 0x608:
        break;
    }
    if (fr) MemFree(fr);
}
