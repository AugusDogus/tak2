// The editor side of the surface records: tables of cells with row and column names, kept in "var/<name>.var" files. The
// same functions for three types of cells: tyre friction, tyre spray and the movement of the avatar.
#include "game/functions.h"
#include "game/collision.h"
#include "game/surface_pairs.h"
#include "game/vehicle.h"
#include "game/wheel_surfaces.h"

#ifdef WHOLE_UNIT
#include "game/inline/record_table.h"       // the vtables of the records make the copies of the members
#else
#include "game/record_table.h"

typedef RecordTable<WheelSurface> WheelFrictionGrid;
typedef RecordTable<WheelParticleCell> WheelSprayGrid;
typedef RecordTable<AvatarSurface> AvatarSurfaceGrid;

extern "C" {
extern char lbl_80366570[];         // vtable of WheelFrictionGrid
extern char lbl_80366438[];         // vtable of WheelSprayGrid
extern char lbl_8036AE08[];         // vtable of AvatarSurfaceGrid
// The directory of the files, one for each type.
const char* gWheelSprayDirectory = "var/";
const char* gWheelFrictionDirectory = "var/";
const char* gAvatarSurfaceDirectory = "var/";
}

static inline const char* Directory(WheelSprayGrid*) { return gWheelSprayDirectory; }
static inline const char* Directory(WheelFrictionGrid*) { return gWheelFrictionDirectory; }
static inline const char* Directory(AvatarSurfaceGrid*) { return gAvatarSurfaceDirectory; }

static inline void SetPath(WheelSprayGrid* self, char* name) { WheelParticleGrid__SetPath(self, name); }
static inline void SetPath(WheelFrictionGrid* self, char* name) { WheelSurfaceGrid__SetPath(self, name); }
static inline void SetPath(AvatarSurfaceGrid* self, char* name) { AvatarSurfaceGrid__SetPath(self, name); }

static inline void AppendName(WheelSprayGrid* self, const char* name, GP(GP(char))* names, S32* count)
{
    WheelParticleGrid__AppendName(self, name, names, count);
}
static inline void AppendName(WheelFrictionGrid* self, const char* name, GP(GP(char))* names, S32* count)
{
    WheelSurfaceGrid__AppendName(self, name, names, count);
}
static inline void AppendName(AvatarSurfaceGrid* self, const char* name, GP(GP(char))* names, S32* count)
{
    AvatarSurfaceGrid__AppendName(self, name, names, count);
}

extern "C" {
// Constructors, destructors, slots 11 and 10 (Refresh)
WheelFrictionGrid* WheelSurfaceGrid__ctor(WheelFrictionGrid* self) { return Construct(self, lbl_80366570); }
void WheelSurfaceGrid__dtor(WheelFrictionGrid* self, int flags) { Destroy(self, flags, lbl_80366570); }
void WheelSurfaceGrid__OnChanged(WheelFrictionGrid* self) {}
void WheelSurfaceGrid__Refresh(WheelFrictionGrid* self) { RefreshTable(self); }

WheelSprayGrid* WheelParticleGrid__ctor(WheelSprayGrid* self) { return Construct(self, lbl_80366438); }
void WheelParticleGrid__dtor(WheelSprayGrid* self, int flags) { Destroy(self, flags, lbl_80366438); }
void WheelParticleGrid__OnChanged(WheelSprayGrid* self) {}
void WheelParticleGrid__Refresh(WheelSprayGrid* self) { RefreshTable(self); }

AvatarSurfaceGrid* AvatarSurfaceGrid__ctor(AvatarSurfaceGrid* self) { return Construct(self, lbl_8036AE08); }
void AvatarSurfaceGrid__dtor(AvatarSurfaceGrid* self, int flags) { Destroy(self, flags, lbl_8036AE08); }

// Tyre spray
void WheelParticleGrid__SetPath(WheelSprayGrid* self, char* name) { MakePath(self, name); }
int WheelParticleGrid__Read(WheelSprayGrid* self, void* file, void* cell, int size) { return File__Read((File*)file, cell, size); }
int WheelParticleGrid__Load(WheelSprayGrid* self, char* name) { return LoadTable(self, name); }
int WheelParticleGrid__Apply(WheelSprayGrid* self, RecordEdit<WheelParticleCell>* edit) { return ApplyEdit(self, edit); }
int WheelParticleGrid__Save(WheelSprayGrid* self, char* name) { return SaveTable(self, name); }
void WheelParticleGrid__AppendName(WheelSprayGrid* self, const char* name, GP(GP(char))* names, S32* count) { AppendTo(name, names, count); }
int WheelParticleGrid__AddName(WheelSprayGrid* self, const char* name, int isRow) { return AddRowOrColumn(self, name, isRow); }

// Tyre friction
void WheelSurfaceGrid__SetPath(WheelFrictionGrid* self, char* name) { MakePath(self, name); }
int WheelSurfaceGrid__Read(WheelFrictionGrid* self, void* file, void* cell, int size) { return File__Read((File*)file, cell, size); }
int WheelSurfaceGrid__Load(WheelFrictionGrid* self, char* name) { return LoadTable(self, name); }
int WheelSurfaceGrid__Apply(WheelFrictionGrid* self, RecordEdit<WheelSurface>* edit) { return ApplyEdit(self, edit); }
int WheelSurfaceGrid__Save(WheelFrictionGrid* self, char* name) { return SaveTable(self, name); }
void WheelSurfaceGrid__AppendName(WheelFrictionGrid* self, const char* name, GP(GP(char))* names, S32* count) { AppendTo(name, names, count); }
int WheelSurfaceGrid__AddName(WheelFrictionGrid* self, const char* name, int isRow) { return AddRowOrColumn(self, name, isRow); }

// Movement of the avatar
void AvatarSurfaceGrid__SetPath(AvatarSurfaceGrid* self, char* name) { MakePath(self, name); }
void AvatarSurfaceGrid__OnChanged(AvatarSurfaceGrid* self) {}
void AvatarSurfaceGrid__Refresh(AvatarSurfaceGrid* self) { RefreshTable(self); }
int AvatarSurfaceGrid__Read(AvatarSurfaceGrid* self, void* file, void* cell, int size) { return File__Read((File*)file, cell, size); }
int AvatarSurfaceGrid__Load(AvatarSurfaceGrid* self, char* name) { return LoadTable(self, name); }
int AvatarSurfaceGrid__Apply(AvatarSurfaceGrid* self, RecordEdit<AvatarSurface>* edit) { return ApplyEdit(self, edit); }
int AvatarSurfaceGrid__Save(AvatarSurfaceGrid* self, char* name) { return SaveTable(self, name); }
void AvatarSurfaceGrid__AppendName(AvatarSurfaceGrid* self, const char* name, GP(GP(char))* names, S32* count) { AppendTo(name, names, count); }
int AvatarSurfaceGrid__AddName(AvatarSurfaceGrid* self, const char* name, int isRow) { return AddRowOrColumn(self, name, isRow); }
}
#endif
