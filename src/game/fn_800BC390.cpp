#include "port/types.h"
extern "C" void fn_800DA868(char*, int, int, int);
extern "C" void CEnemy_SetState(char*, int);
extern "C" void fn_800BC390(char* p) { char* q = PORT_F(GP(char), p, 0xa7c); if (q) fn_800DA868(q, 2, 3, 1); CEnemy_SetState(p, 7); }
