#include "port/types.h"
extern "C" void fn_8009FC10(char* p, int f) { char* a = (*(GP(char)*)(p + 0)); if (a) PORT_F(S32, a, 4) = PORT_F(S32, p, 4); char* b = PORT_F(GP(char), p, 4); if (b) PORT_F(S32, b, 0) = PORT_F(S32, p, 0); char* n = PORT_F(GP(char), p, 8); while (n) { char* x = n; char* t1 = PORT_F(GP(char), n, 8); delete x; n = t1;  } if (f & 1) delete p; }
