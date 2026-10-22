#include "port/types.h"
extern "C" char* fn_8012A2F0(char* p) { char* q = PORT_F(GP(char), p, 0x538); if (q) { if (PORT_F(S32, p, 0x53c)) return q + 0x194; if (PORT_F(S32, p, 0x540)) return q + 0x348; } return 0; }
