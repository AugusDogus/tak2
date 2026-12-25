#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80354C38[];
extern char lbl_80354C48[];
char* ParticleEmitter_Create(char*, char*, char*, int, int, int, int, int, int);
int Emitter__SetScale(char*, int, float);
int fn_80294D88(char*, float);
}
// Emit: zipline smoke burst once (when +0xcc is set), otherwise keep a steam wisp effect alive (owns its literal).
extern "C" int fn_80082594(char* o, float t)
{
    if (F(int, o, 0xcc)) {
        if (F(float, o, 0xac) == 0.0f) {
            F(float, o, 0xac) = t;
            char* e = ParticleEmitter_Create(lbl_80354C38, o + 0xc, 0, 0, 0, 0, 1, 0, -1);
            Emitter__SetScale(e, 0x14, F(float, o, 0xa4));
            if (e) fn_80294D88(e, t);
            F(float, o, 0xa8) = 0.0f;
            F(float, o, 0xb0) = 0.0f;
        }
    } else if (!F(char*, o, 0xc4)) {
        F(char*, o, 0xc4) = ParticleEmitter_Create(lbl_80354C48, o + 0xc, o + 0x18, 0, 0, 0, 0, 0, -1);
        if (F(char*, o, 0xc4)) Emitter__SetScale(F(char*, o, 0xc4), 10, F(float, o, 0xa4));
    }
}
