#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct Mtx44 {
    F32 m[4][4];
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
extern "C" {
extern char lbl_803C5544[];            // the player object
extern char lbl_8034BA98[];            // "tak"
extern F32 lbl_8034BA9C[];           // 1.0
int fn_80038374(char*, int, int, int); // read next token of the given kind
int fn_80190C20(const char*, const char*);   // strcmp
int fn_80038620(char*);
void fn_8020EB48(Mtx44*, Vec3f*);      // matrix -> Euler angles
void fn_800386BC(char*, Vec3f*);      // set rotation from angles
int fn_80038530(char*);
}

// Command type 3: name the target object ("tak" is the player), take its transform.
extern "C" int fn_80034C68(char* p) {
    if (!fn_80038374(p, 0xd, -1, -1)) return 0;
    F(char*, p, 0x2c) = 0;
    if (!fn_80190C20(p + 0x1a8, lbl_8034BA98)) F(char*, p, 0x2c) = lbl_803C5544;
    if (!F(char*, p, 0x2c)) return 0;
    if (!fn_80038620(p)) return 0;
    Vec3f v = ((Mtx44*)(F(char*, p, 0x2c) + 0x10))->Pos();
    F(Vec3f, p, 0x68) = v;
    fn_8020EB48((Mtx44*)(F(char*, p, 0x2c) + 0x10), &v);
    fn_800386BC(p, &v);
    Vec3f* scale = &F(Vec3f, p, 0x84);
    float one = lbl_8034BA9C[0];
    scale->x = one;
    scale->y = one;
    scale->z = one;
    return fn_80038530(p);
}
