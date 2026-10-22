#include "port/types.h"
// ppcdiff: vfill=1 vstk=1
// ppcdiff-run: --sane PPC_RET=fn_8020EA44=1
// ppcdiff-run: --sane PPC_RET=fn_8020EA44=0
// ppcdiff-run: --sane PPC_RET=fn_8020EA44=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "game/vtab.h"
extern "C" {
int fn_8020EA44(F32* m, F32* inv);       // in a1=16 out a2=16   4x4 inverse
}
struct Probe { char pad[4]; VS1(a) virtual void Get(GP(char)* out); };
// Record the player's position in the local frame of the object reported by its +0x3dc probe (rotation +0x20,
// translation +0x24): the frame is built as a 4x4 matrix, inverted when possible, and the player position taken
// through it into s+0xf8.
extern "C" void fn_80128FF4(char* s)
{
    PORT_TEMP0(GP(char), node);
    PORT_TEMP0(F32, m[16]);
    PORT_TEMP0(F32, inv[16]);
    node = 0;
    F(GP(Probe), F(GP(char), s, 0), 0x3dc)->Get(&node);
    char* n = node;
    F32* r = F(GP(F32), n, 0x20);
    F32* t = F(GP(F32), n, 0x24);
    for (int i = 0; i < 3; i++) {
        m[i * 4 + 0] = r[i * 3 + 0];
        m[i * 4 + 1] = r[i * 3 + 1];
        m[i * 4 + 2] = r[i * 3 + 2];
        m[i * 4 + 3] = 0.0f;
    }
    m[12] = t[0]; m[13] = t[1]; m[14] = t[2]; m[15] = 1.0f;
    if (fn_8020EA44(m, inv) != 0)
        for (int k = 0; k < 16; k++) m[k] = inv[k];
    char* pl = F(GP(char), s, 0);
    float px = F(F32, pl, 0x34), py = F(F32, pl, 0x38), pz = F(F32, pl, 0x3c);
    float x = pz * m[8] + (px * m[0] + py * m[4]) + m[12];
    float z = pz * m[10] + (px * m[2] + py * m[6]) + m[14];
    float y = pz * m[9] + (px * m[1] + py * m[5]) + m[13];
    F(F32, s, 0xf8) = x;
    F(F32, s, 0x100) = z;
    F(F32, s, 0xfc) = y;
}
