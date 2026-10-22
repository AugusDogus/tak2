#include "port/types.h"
extern "C" {
int fn_80271FC4(int, int, int, int, int);
}
extern "C" int fn_802720B4(int pa3, int pa4, int pa5, int pa6, int pa7) { return fn_80271FC4(pa3, pa4, pa5, pa6, pa7); }
