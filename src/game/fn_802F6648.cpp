#include "port/types.h"
extern "C" {
int fn_80190E70(char* s);
void* fn_801BB95C(int n);
void fn_80190DEC(char* d, char* s);
int fn_80273AA0(char* s, int a, int b);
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
    o->name = (char*)fn_801BB95C(fn_80190E70(name) + 1);
    fn_80190DEC(o->name, name);
    int h = fn_80273AA0(name, 0, 0);
    o->h = h;
    fn_802F69B8(o, h, f);
    s->c = 0;
    return o;
}
