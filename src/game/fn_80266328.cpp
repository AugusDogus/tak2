// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void Heap_DeleteArray(void*);
void fn_80264DBC(char*);
void fn_802C46E0(void*, int);
}
struct Emitter;
struct VT { char pad[8]; S16 adj; S16 idx; GFN(void, dtor, (void*, int)); };
struct Emitter { char pad[0x28]; GP(VT) vt; char pad2[0x34]; GP(Emitter) prev; GP(Emitter) next; };
struct List {
    GP(Emitter) head; GP(Emitter) tail; S32 owns; S32 count;
    void Remove(Emitter* e) {
        if (head == e) head = e->next; else e->prev->next = e->next;
        if (tail == e) tail = e->prev; else e->next->prev = e->prev;
        if (owns != 0) {
            if (e != 0) e->vt->dtor((char*)e + e->vt->adj, 3);
        } else {
            e->prev = 0;
            e->next = 0;
        }
        count = count - 1;
    }
};
struct Slot { char b[0x1C]; };
struct Player {
    char pad[0xB0]; GP(void) task; char pad1[4]; GP(void) buf; S32 bufSize; S32 mC0; F32 mC4; char pad2[8];
    char mixer[0xAC]; GP(void) loadTask; S32 loading; Slot slots[4]; List list;
};
extern "C" {
void SfxEnvPlayer__FreeSourceLists(Player*, Slot*);
void SfxEnvPlayer__ApplyEnvironment(Player*, int, float);
void SfxEnvPlayer__ClearEmitters(Player* o) {
    if (o->loadTask != 0) fn_802C46E0(o->loadTask, 3);
    char* mixer = o->mixer;
    o->loadTask = 0; o->loading = 0;
    for (int i = 0; i < 4; i++) SfxEnvPlayer__FreeSourceLists(o, &o->slots[i]);
    for (Emitter* e = o->list.head; e != 0; e = o->list.head) o->list.Remove(e);
    if (o->task != 0) fn_802C46E0(o->task, 3);
    o->task = 0;
    if (o->buf != 0) Heap_DeleteArray(o->buf);
    o->buf = 0; o->bufSize = 0;
    SfxEnvPlayer__ApplyEnvironment(o, o->mC0, o->mC4);
    fn_80264DBC(mixer);
}
}
