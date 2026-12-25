#include "port/types.h"
extern "C" {
void ShowBoneWeapon(int, int);
}
extern "C" void ScriptThunk_ShowBoneWeapon(int a, int b, int c) { ShowBoneWeapon(c, b); }
