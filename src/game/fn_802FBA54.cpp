#include "port/types.h"
extern "C" {
int Water__ExecutePoolScript(int, int, int);
}
extern "C" int fn_802FBA54(int pa3, int pa4, int pa5) { return Water__ExecutePoolScript(pa3, pa4, pa5); }
