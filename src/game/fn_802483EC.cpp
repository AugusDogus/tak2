#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0
struct It { char pad[0x2c]; GP(It) prev[2]; GP(It) next[2]; };
// Items linked into two lists at once.
struct List2 {
    GP(It) head[2];
    GP(It) tail[2];
    void Remove(It* it)
    {
        for (unsigned i = 0; i < 2; i++) {
            if (head[i] == it) head[i] = it->next[i];
            else it->prev[i]->next[i] = it->next[i];
            if (tail[i] == it) tail[i] = it->prev[i];
            else it->next[i]->prev[i] = it->prev[i];
            it->prev[i] = 0;
            it->next[i] = 0;
        }
    }
};
struct O { char pad[0x14]; List2 list; };
extern "C" void fn_802483EC(O* o, It* it) { o->list.Remove(it); }
