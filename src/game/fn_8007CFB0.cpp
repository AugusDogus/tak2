#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Fx { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void Release(int); };
extern "C" {
char* fn_80099BA8(void*, int, Vec3f*);
void fn_8009A874(char*, int);
void fn_801E2328(Fx*);
void fn_8007FA3C(char*);
}
// Burst: release the attached effect, or spawn the definition's burst effect at pos; then remove this object.
extern "C" void fn_8007CFB0(char* o, Vec3f* pos)
{
    if (F(int, o, 0x44c)) return;
    Fx* att = F(Fx*, o, 0x3c4);
    if (!att) {
        Vec3f p = *pos;
        fn_8009A874(fn_80099BA8(::operator new(0x648), F(int, F(char*, o, 0x80), 0x94) + 0x20, &p), 0);
    } else {
        fn_801E2328(att);
        fn_8009A874((char*)att, 0);
        att->Release(0);
    }
    F(Fx*, o, 0x3c4) = 0;
    fn_8007FA3C(o);
}
