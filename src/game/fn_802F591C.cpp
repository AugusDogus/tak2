#include "port/types.h"
struct Nd { S32 pad0; GP(Nd) next; virtual void v0(int a); virtual void v1(int a); };
struct L { GP(Nd) head; };
extern "C" void LevelObjectList__UpdateAll(L* l, int a) { for (Nd* n = l->head; n; n = n->next) n->v1(a); }
