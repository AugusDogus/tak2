// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void * fn_801BBF5C(int, int, int, int, int, int, int);
char * fn_80190DEC(char*, const char*);
void fn_80273CE4(void);
}
// Creates the worker thread running fn_80273CE4 and fills its record (name, callbacks and arguments); returns 1.
extern "C" int fn_80273C58(char *arg0, int arg1, int arg2, int arg3, int arg4, int arg5) {
    char *temp_r30;
    temp_r30 = *(GP(char)*) fn_801BBF5C((int) &fn_80273CE4, 0, 0x10AD10AD, 0xFF, 0x1000, 0x400, 1);
    fn_80190DEC(temp_r30, arg0);
    PORT_F(S32, temp_r30, 0x100) = arg1;
    PORT_F(S32, temp_r30, 0x104) = arg2;
    PORT_F(S32, temp_r30, 0x10C) = arg3;
    PORT_F(S32, temp_r30, 0x108) = arg4;
    PORT_F(S32, temp_r30, 0x110) = arg5;
    return 1;
}
