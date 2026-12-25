#include "port/types.h"
struct Effect { S32 kind; char p4[0x10]; S32 fade; char p18[4]; };
template <class T> struct Array { GP(T) data; S32 count; T& operator[](int i) { return data[i]; } int Count() const { return count; } };
struct Mgr { char pad[0x9c]; Array<Effect> list; };
extern "C" int fn_801078C8(Mgr*, int);
extern "C" int fn_80106E28(Mgr*, Effect*, float, float);
// Stops the effects of one kind (0xc: all), at once or fading over t.
extern "C" void fn_80106D1C(Mgr* p, int k, float t)
{
    int i = 0;
    if (t == 0.0f) {
        while (i < p->list.Count()) {
            Effect* e = &p->list[i];
            if (k == 0xc || e->kind == k) fn_801078C8(p, i);
            else i++;
        }
    } else {
        for (int j = p->list.count - 1; j >= 0; j--) {
            Effect* e = &p->list[j];
            if (k == 0xc || e->kind == k) {
                e->fade = 1;
                fn_80106E28(p, e, 0.0f, t);
            }
        }
    }
}
