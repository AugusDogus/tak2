#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382210[];
void fn_8025DBEC(void* o);
void StreamQueue__Destroy(void* o, int flags);
}
// Destructor: restores the table, runs the cleanup, frees the buffer (+0xb4) and the base.
extern "C" void MusicStreamQueue__Destroy(char* o, int flags)
{
    PORT_F(char*, o, 0xb0) = lbl_80382210;
    fn_8025DBEC(o);
    char* b = PORT_F(char*, o, 0xb4);
    if (b) delete b;
    StreamQueue__Destroy(o, flags);
}
