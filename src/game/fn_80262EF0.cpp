#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void AISetStreamVolLeft(int v);
void AISetStreamVolRight(int v);
void AISetStreamPlayState(int v);
}
// Mutes and stops the stream; returns 1.
extern "C" int fn_80262EF0(void)
{
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    return 1;
}
