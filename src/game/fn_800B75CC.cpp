#include "port/types.h"
extern "C" void fn_800B6A34(char*, int);
extern "C" void CEnemy_SetState(char*, int);
extern "C" int fn_800B75CC(char* p)
{
    switch (PORT_F(S32, p, 0x824)) {
    case 0: case 2: case 5: CEnemy_SetState(p, 0x1e); return 1;
    case 3: if (PORT_F(S32, p, 0x898) != 4) { fn_800B6A34(p, 0); CEnemy_SetState(p, 0x1e); } return 1;
    case 9: if (PORT_F(S32, p, 0x898) != 2) { fn_800B6A34(p, 0); CEnemy_SetState(p, 0x1e); } return 1;
    case 4: case 7: case 8: return 1; default: return 0;
    }
    return 1;
}
