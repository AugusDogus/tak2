#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x10]; VS4(a) virtual int F(); };
struct Rec { F32 v[5]; };
struct Own { GP(V) v; char pad[0x28]; GP(Rec) rec; };
extern "C" void fn_800E9C4C(Own* p, int a, int b, F32* v) { int i = p->v->F(); if (i < 0) return; p->rec[i].v[0] = v[0]; p->rec[i].v[1] = v[1]; p->rec[i].v[2] = v[2]; p->rec[i].v[3] = v[3]; p->rec[i].v[4] = v[4]; }
