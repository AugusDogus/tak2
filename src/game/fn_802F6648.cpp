#include "port/types.h"
extern "C" {
int strlen(char* s);
void* Heap_NewArray(int n);
int strcpy(char* d, char* s);
int dblLoad(char* s, int a, int b);
void fn_802F69B8(void* o, int h, float f);
}
struct Sub { S32 a, b, c, d; };
struct O { S32 id; GP(char) name; S32 h; char pad[0x34]; Sub s; };
extern "C" O* fn_802F6648(O* o, int id, char* name, float f) {
    o->id = id;
    Sub* s = &o->s;
    s->b = 0;
    s->a = 0;
    s->d = 0;
    s->c = 1;
    o->name = (char*)Heap_NewArray(strlen(name) + 1);
    strcpy(o->name, name);
    int h = dblLoad(name, 0, 0);
    o->h = h;
    fn_802F69B8(o, h, f);
    s->c = 0;
    return o;
}
