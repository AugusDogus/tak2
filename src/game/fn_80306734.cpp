// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=0x804060DC=0x92000000,0x92000000=0x92010000,0x92010004=3,0x92010000=0x92020000,a1+0=0x92100000,0x92100004=2,0x92100054=0,0x921000a4=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0xfffffffe PPC_POKE=0x804060DC=0x92000000,0x92000000=0x92010000,0x92010004=3,0x92010000=0x92020000,a1+0=0x92100000,0x92100004=1,0x92100054=2,0x921000a4=0 PPC_RET=fn_8030C594=0x1000
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=0x804060DC=0x92000000,0x92000000=0x92010000,0x92010004=3,0x92010000=0x92020000,a1+0=0x92100000,0x92100004=0,0x92100054=0,0x921000a4=0
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=0x804060DC=0x92000000,0x92000000=0x92010000,0x92010004=3,0x92010000=0x92020000,a1+0=0x92100000,0x92100004=1,0x92100054=1,0x921000a4=1 PPC_RET=fn_8030C594=0
#include "port/types.h"
#include "math/vec.h"
struct Emitter;
struct Ripple {
    char pad[0x9c];
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Ripple(int type, Vec3f* pos, float life, float angle, float angleVar, float turn, float turnVar, float in, float out,
           float size0, U32 owner, float size1, float size2, float alphaIn, float alphaOut, float alpha0, float alpha1, float alpha2) asm("fn_803040FC");
};
struct Ring {
    GP(GP(Emitter)) data;
    S32 count;
    GP(Emitter)& operator[](int k) { return data[k]; }
    int Wrap(int k) const
    {
        int n = count;
        while (k < 0) k += n;
        while (k >= n) k -= n;
        return k;
    }
    GP(Emitter)& At(int k)
    {
        k = Wrap(k);
        return (*this)[k];
    }
};
struct Renderer { GP(Ring) emitters; };
struct Layer {
    U16 pad0;
    U16 type;
    S32 count;
    F32 spread;
    F32 life;
    F32 in, out;            // fractions of life
    F32 size0, size1, size2;
    F32 alphaIn, alphaOut;  // fractions of life
    F32 alpha0, alpha1, alpha2;
    F32 speed;
    U32 owner;
    F32 angle, angleVar, turn, turnVar;
};
struct Config { Layer layers[3]; };
struct Burst { GP(Config) cfg; };
extern "C" {
extern GP(Renderer) lbl_804060DC;               // effect renderer
float fn_8020CA60(void);                 // random 0..1
void fn_802FFFB0(Emitter*, Ripple*);
int fn_8030C594(void);                   // rand
}
// Spawns the three layers of a burst effect at `pos` into emitter `idx` (taken modulo the renderer's emitter count):
// each ripple starts at pos + a random offset in x/z (within the layer's spread, random signs) + dir * speed.
extern "C" void fn_80306734(Burst* s, int idx, Vec3f* pos, Vec3f* dir)
{
    Emitter* emitter = lbl_804060DC->emitters->At(idx);
    for (int l = 0; l <= 2; l++) {
        if (s->cfg->layers[l].count == 0) continue;
        for (int i = 0; i < s->cfg->layers[l].count; i++) {
            float ox = fn_8020CA60();
            float oz = fn_8020CA60();
            ox -= 0.5f;
            oz -= 0.5f;
            ox *= s->cfg->layers[l].spread * 2.0f;
            oz *= s->cfg->layers[l].spread * 2.0f;
            if (fn_8030C594() & 0x1000) ox = -ox;
            if (fn_8030C594() & 0x1000) oz = -oz;
            dir->Length();
            Vec3f d = *dir * s->cfg->layers[l].speed;
            Vec3f at = *pos;
            const Vec3f& r = d;
            at.x = at.x + ox + r.x;
            at.z = at.z + oz + r.z;
            Ripple* p = new Ripple(s->cfg->layers[l].type, &at, s->cfg->layers[l].life,
                s->cfg->layers[l].angle, s->cfg->layers[l].angleVar, s->cfg->layers[l].turn, s->cfg->layers[l].turnVar, s->cfg->layers[l].in * s->cfg->layers[l].life,
                s->cfg->layers[l].out * s->cfg->layers[l].life, s->cfg->layers[l].size0, s->cfg->layers[l].owner, s->cfg->layers[l].size1, s->cfg->layers[l].size2,
                s->cfg->layers[l].alphaIn * s->cfg->layers[l].life, s->cfg->layers[l].alphaOut * s->cfg->layers[l].life, s->cfg->layers[l].alpha0, s->cfg->layers[l].alpha1, s->cfg->layers[l].alpha2);
            fn_802FFFB0(emitter, p);
        }
    }
}
