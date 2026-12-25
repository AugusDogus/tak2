// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=1,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=2,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=3,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=4,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=5,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=6,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=7,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=8,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=9,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=3,0x80404EDC=0x92620000,0x926200f4=10,a1+0=0x92630000,0x92630080=0x92640000
#include "port/types.h"
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
    // *this = scale(k) * *this
    void PreScale(float k)
    {
        PORT_TEMP0(M4, s);
        s.SetScale(k, k, k);
        Mul(s, *this);
    }
};

struct Model {
    char p0[0x10];
    M4 mtx;
};
struct Player {
    char p0[0x80];
    GP(Model) model;
};
struct Ride {
    GP(Player) player;
};
struct Level {
    S32 f0;
    S32 id;
};
struct Game {
    char p0[0x3a0];
    GP(Level) level;
};
struct Hud {
    char p0[0xf4];
    S32 item;
};
extern "C" {
extern GP(Game) lbl_80404F64;            // game globals
extern GP(Hud) lbl_80404EDC;             // HUD / session
}
// In level 0x29 the carried item's model (owner at s+0 -> model +0x80, matrix at +0x10) is scaled by a factor that
// depends on the selected item (HUD +0xf4): the model matrix is pre-multiplied by a uniform scale matrix.
extern "C" void fn_80165690(Ride* s)
{
    if (lbl_80404F64->level->id != 0x29) return;
    switch (lbl_80404EDC->item) {
    case 3:
        s->player->model->mtx.PreScale(0.8f);
        break;
    case 2:
        s->player->model->mtx.PreScale(1.2f);
        break;
    case 4:
        s->player->model->mtx.PreScale(1.1f);
        break;
    case 5:
        s->player->model->mtx.PreScale(1.1f);
        break;
    case 6:
        s->player->model->mtx.PreScale(1.1f);
        break;
    case 7:
        s->player->model->mtx.PreScale(0.6f);
        break;
    case 8:
        s->player->model->mtx.PreScale(0.8f);
        break;
    }
}
