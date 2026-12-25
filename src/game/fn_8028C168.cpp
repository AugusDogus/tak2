#include "port/types.h"
#include "game/vtab.h"
struct E { GP(E) next; S32 id; };
struct T { GP(E) head; };
extern "C" E* EventNameRegistry__FindById(T* t, int id)
{
    E* e = t->head;
    if (e) {
        if (e->id == id) return e;
        do {
            e = e->next;
            if (!e) break;
        } while (e->id != id);
    }
    return e;
}
