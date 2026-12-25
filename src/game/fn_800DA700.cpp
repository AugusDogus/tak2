#include "port/types.h"
struct Ob; struct Def { char p0[0x20]; char name[1]; };
struct Info { char p0[0x94]; GP(Def) def; };
struct Ob { char p0[0x80]; GP(Info) info; };
struct Ent { GP(char) id; char p4[0x14]; };
struct Arr { GP(Ent) data; S32 count; int Count() { return count; } Ent& operator[](int i) { return data[i]; } };
struct Lst { S32 f0; Arr a; };
extern "C" Ob* fn_800D3B3C(char*);
extern "C" int fn_80190D44(char*, char*);
extern "C" int fn_800DA700(Lst* p, char* self, char* name) {
  for (int i = 0; i < p->a.Count(); i++) {
    Ob* o = fn_800D3B3C(p->a[i].id);
    if (p->a[i].id != self && o && !fn_80190D44(o->info->def->name, name)) return 1;
  }
  return 0;
}
