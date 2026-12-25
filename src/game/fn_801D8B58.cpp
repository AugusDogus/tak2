#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void SceneMgr__ReattachInstance(char* p, int z);
}
// Resets the entry's data block and every element (0xb0 bytes each) of its element list (+0xa4).
extern "C" void Actor__MoveToWorldVisRegion(void* o, int ch)
{
    char* p = ts_PopActor(o, ch, 0);
    SceneMgr__ReattachInstance(PORT_F(char*, p, 0x80), 0);
    char* l = PORT_F(char*, p, 0xa4);
    if (l) {
        int i = 0;
        if (i < PORT_F(S32, l, 4)) {
        int off = 0;
        do {
            SceneMgr__ReattachInstance(PORT_F(char*, PORT_F(char*, p, 0xa4), 0xc) + off, 0);
            i++;
            off += 0xb0;
        } while (i < PORT_F(S32, PORT_F(char*, p, 0xa4), 4));
        }
    }
}
