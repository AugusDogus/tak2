#include "port/types.h"
#include "math/vec.h"
struct Mtx44 {
    F32 m[4][4];
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
struct Inst { char pad[0x10]; Mtx44 mtx; };
struct O {
    char pad[0x25c]; S32 f25c; char pad260[0x380 - 0x260]; Vec3f p; F32 f38c, f390;
};
extern "C" {
extern char gAttrReader[];
extern char gDataPath[];
char* Attr_ReadString(char*, const char*, const char*);   // config lookup (primary key, fallback key)
float Attr_ReadFloat(char*, const char*, const char*);   // the same for a float
int strcasecmp(const char*, const char*);            // strcmp
int strcmp(const char*, const char*);
Vec3f* NamedPoint__FindByName(char*, char*, int);
Inst* fn_801CBA50(char*, char*, int, int);
}
extern "C" int fn_80204F30(O* o)
{
    o->f25c = 0;
    char* type = Attr_ReadString(gAttrReader, "target_type", "target_type");
    if (type && *type) {
        char* value = Attr_ReadString(gAttrReader, "target_name", "target_name");
        if (value && *value) {
            if (strcasecmp(type, "point") == 0) {
                Vec3f* v = NamedPoint__FindByName(gDataPath, value, 0);
                if (v) {
                    o->p = *v;
                    o->f25c = 1;
                } else if (strcmp(value, "bearhack") == 0) {
                    o->p.Set(-3.0f, -1.0f, 11.0f);
                    o->f25c = 1;
                }
            } else if (strcasecmp(type, "instance") == 0) {
                Inst* n = fn_801CBA50(gDataPath, value, 0, 0);
                if (n) {
                    o->p = n->mtx.Pos();
                    o->f25c = 1;
                }
            }
            o->f38c = Attr_ReadFloat(gAttrReader, "target_yvel", "target_yvel");
            o->f390 = Attr_ReadFloat(gAttrReader, "target_peak_height", "target_peak_height");
            if (o->f38c == 3.39e38f && o->f390 == 3.39e38f) o->f25c = 0;
        }
    }
}
