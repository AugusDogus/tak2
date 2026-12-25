#include "port/types.h"
extern "C" {
int BaseMenu__AddItem(int, int);
}
extern "C" void fn_802CBCA0(int pa3, int pa4) { BaseMenu__AddItem(pa3, pa4); }
