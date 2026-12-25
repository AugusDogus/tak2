#include "port/types.h"
struct Key { U16 t; S16 v; };
struct Track { U16 n; U16 cur; GP(Key) k; F32 scale; };
extern "C" float fn_802ABF28(Track*, unsigned, int);
extern "C" float fn_802ABFF8(Track* o, unsigned t)
{
    if (!o->k) return o->scale;
    if (t >= o->k[o->n - 1].t) return (float)o->k[o->n - 1].v * o->scale;
    if (t <= o->k[0].t) return (float)o->k[0].v * o->scale;
    if (t >= o->k[o->cur].t) {
        for (int j = o->cur; j < o->n - 1; j++) {
            if (t == o->k[j].t) {
                o->cur = j;
                return (float)o->k[j].v * o->scale;
            }
            if (t == o->k[j + 1].t) {
                o->cur = j + 1;
                return (float)o->k[j + 1].v * o->scale;
            }
            if (t < o->k[j + 1].t) {
                o->cur = j;
                return fn_802ABF28(o, t, j);
            }
        }
        return (float)o->k[o->n - 1].v * o->scale;
    }
    for (int j = o->cur - 1; j >= 0; j--) {
        if (t == o->k[j].t) {
            o->cur = j;
            return (float)o->k[j].v * o->scale;
        }
        if (t == o->k[j + 1].t) {
            o->cur = j + 1;
            return (float)o->k[j + 1].v * o->scale;
        }
        if (t > o->k[j].t) {
            o->cur = j;
            return fn_802ABF28(o, t, j);
        }
    }
    return (float)o->k[0].v * o->scale;
}
