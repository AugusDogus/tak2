#include "port/types.h"
extern "C" {
int fn_802FDF04(int, int, int);
}
extern "C" int fn_802FBA54(int pa3, int pa4, int pa5) { return fn_802FDF04(pa3, pa4, pa5); }
