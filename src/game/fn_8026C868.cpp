#include "port/types.h"
struct Obj { S32 f0; GP(char) name; };
struct N { GP(Obj) obj; GP(N) next; };
struct E { S32 f0; S32 mask; S32 f8; GP(N) list; };
struct G { char pad[8]; GP(E) e[32]; };
extern "C" {
extern S32 lbl_804057D0, lbl_804057D4;
extern GP(char) lbl_804057DC[1];
extern F32 lbl_804057D8;
extern S32 lbl_803A8BF8[];
int strcasecmp(const char*, const char*);
void SplinePath__DebugDraw(void*);
void fn_8026F1CC(void*, float);
}
extern "C" void fn_8026C868(G* g) {
    if (lbl_804057D0 || lbl_804057D4) {
        for (int i = 0; i < 32; i++) {
            if (g->e[i] && lbl_803A8BF8[i]) {
                for (N* n = g->e[i]->list; n; n = n->next) {
                    bool ok = true;
                    if (lbl_804057DC[0]) {
                        ok = false;
                        for (unsigned j = 0; j < sizeof(lbl_804057DC) / sizeof(lbl_804057DC[0]); j++) {
                            if (lbl_804057DC[j] && !strcasecmp(lbl_804057DC[j], n->obj->name)) {
                                ok = true;
                                break;
                            }
                        }
                    }
                    if (ok) {
                        if (lbl_804057D0) SplinePath__DebugDraw(n->obj);
                        if (lbl_804057D4) fn_8026F1CC(n->obj, lbl_804057D8);
                    }
                }
            }
        }
    }
}
