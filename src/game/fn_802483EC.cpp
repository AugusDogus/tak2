#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0
struct It { char pad[0x2c]; GP(It) prev[2]; GP(It) next[2]; };
struct O { char pad[0x14]; GP(It) head[2]; GP(It) tail[2]; };
extern "C" void fn_802483EC(O* o, It* it) {
    unsigned i = 0;
    do {
        if (o->head[i] == it) o->head[i] = it->next[i];
        else it->prev[i]->next[i] = it->next[i];
        if (o->tail[i] == it) o->tail[i] = it->prev[i];
        else it->next[i]->prev[i] = it->prev[i];
        it->prev[i] = 0;
        it->next[i] = 0;
        i++;
    } while (i <= 1);
}
