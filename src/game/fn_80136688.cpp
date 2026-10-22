#include "port/types.h"
extern "C" U32 lbl_80405BD8;
static inline bool Has(char* q) { bool r = true; if (!(PORT_F(U32, q, 0x10) & lbl_80405BD8)) r = false; return r; }
extern "C" char* fn_80136688(char* p, char* q) { if (!PORT_F(S32, p, 0x2824) && Has(q)) return p + 0x28f0; return PORT_F(GP(char), p, 0) + 0x190; }
