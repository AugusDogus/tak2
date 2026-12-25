// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct Part { char b[48]; } Part;
typedef struct Mesh { S32 root; Part parts[32]; S32 count; } Mesh;
int TerrainMeshPart__Construct(Part *);
void fn_80235618(Part *, int, char *);

Mesh *TerrainMesh__Construct(Mesh *self, int root, S32 *sizes, char *data) {
    int i;
    Part *p;
    int n;
    self->root = root;
    p = self->parts;
    n = 31;
    do {
        TerrainMeshPart__Construct(p);
        p++;
    } while (n-- != 0);
    self->count = 0;
    for (i = 0; i < 32; i++) {
        if (sizes[i] != 0) {
            fn_80235618(&self->parts[self->count], 1 << i, data);
            data += sizes[i];
            self->count++;
        }
    }
    return self;
}
}
