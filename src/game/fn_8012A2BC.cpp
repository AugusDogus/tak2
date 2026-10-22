#include "port/types.h"
extern "C" int fn_8012A2BC(char* p) { char* q = PORT_F(GP(char), p, 0x538); if (q) { if (PORT_F(S32, p, 0x53c)) return PORT_F(S32, q, 0x80); if (PORT_F(S32, p, 0x540)) return PORT_F(S32, q, 0x80); } return 0; }
