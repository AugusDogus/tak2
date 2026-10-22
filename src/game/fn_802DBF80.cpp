#include "port/types.h"
extern "C" {
float fn_802D8A90(char*);
}
extern "C" float fn_802DBF80(char* p) { return fn_802D8A90(p + 0x2b74); }
