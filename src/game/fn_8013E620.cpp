#include "port/types.h"
extern "C" char lbl_8035BB80[];
extern "C" int fn_8011515C(char*, char*, int);
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" void fn_8013E620(char* p) { if (fn_8011515C(PORT_F(GP(char), p, 0), lbl_8035BB80, 0)) { fn_801187FC(PORT_F(GP(char), p, 0), 0xf100, 1, 1, 0, 1); fn_801150F4(PORT_F(GP(char), p, 0), lbl_8035BB80, 0, 0); } }
