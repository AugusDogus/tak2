#include "port/types.h"
struct Named { char p0[0x30]; char name[1]; };
struct Model {
    U16 f0, flags;
    char p4[0x78 - 4];
    GP(Named) names;                     // one entry, or with flag 4 a list of entries
    Named* First() { return PORT_F(GP(Named), names, 0); }
};
struct Obj {
    char p0[0x80];
    GP(Model) model;
    char p84[0x40c - 0x84];
    GP(char) entry;
};
extern "C" char* Plant__AcquireReference(Obj*, const char*, int);
extern "C" void fn_8009D3D8(Obj*);
// Finds the table entry (+0x40c) by the name of the object's model (the first one of a model list) when it is not
// known yet, then runs fn_8009D3D8.
extern "C" void fn_8009DC48(Obj* o)
{
    if (!o->entry) {
        if (o->model->flags & 4) {
            if (o->model->First()->name && o->model->First()->name[0])
                o->entry = Plant__AcquireReference(o, o->model->First()->name, 0);
        } else {
            if (o->model->names->name && o->model->names->name[0])
                o->entry = Plant__AcquireReference(o, o->model->names->name, 0);
        }
        if (!o->entry)
            return;
    }
    fn_8009D3D8(o);
}
