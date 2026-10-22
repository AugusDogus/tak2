#include "port/types.h"
extern "C" void fn_8011F434(char* p) { char* b = p + 8;
PORT_F(GP(char), b, 0x30) = p + 0xf4; PORT_F(GP(char), b, 0x3c) = p + 0x114; PORT_F(GP(char), b, 0x48) = p + 0x104; PORT_F(GP(char), p, 8) = p + 0x124; PORT_F(GP(char), b, 0x18) = p + 0x134; PORT_F(GP(char), b, 0xe4) = p + 0x164;
}
