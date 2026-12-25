// The settings of the avatar from its variable file: size of the body, gravity, juju costs. Also the helpers with which the
// modes add settings of their own to the file.
#define OWNS_80119BE8
#include "game/functions.h"
#include "game/avatar.h"
#include "game/collision.h"
#include "game/variables.h"

extern template struct EventFunctor<AvatarTuning>;

// Method that the header does not have.
struct AvatarTuningMethods : AvatarTuning {
    void UpdateCollision() asm("UpdateCollision_8011D3C0");
};

extern "C" {
extern S32 lbl_8040511C;                    // number of AvatarTuning, they share the tables
extern GP(SurfaceTable) lbl_80406414;       // tables\AvaSurf.tbd, avatar surfaces against those of the level
extern GP(SurfaceRecord) lbl_80406418;      // its properties
extern GP(SurfaceRecord) lbl_8040513C;      // the same

void AvatarConfig__RegisterFloatSetting(AvatarTuning* self, F32* target, const char* name, float value, float min, float max, int notify);
void AvatarConfig__RegisterStringSetting(AvatarTuning* self, char* target, const char* name, const char* value, int size, int notify);

int AddFloat(CConsole* console, const char* context, const char* name, F32* target, int, int, int changeEvent, EventHandler* listener,
    float value, float min, float max) asm("VarRealUnit__CreateWithUnit");
int AddInt(CConsole* console, const char* context, const char* name, S32* target, int, int, int changeEvent, EventHandler* listener)
    asm("VarInt__CreateSigned");
int AddString(CConsole* console, const char* context, const char* name, char* target, int size, int, int changeEvent,
    EventHandler* listener) asm("VarString__Create");
int AddVector(CConsole* console, const char* context, const char* name, Vec3f* target, int, int, int changeEvent, EventHandler* listener,
    float x, float y, float z, float minX, float minY, float minZ, float maxX, float maxY) asm("VarVector__Create");
}

// Sent when the console changes a setting with `notify`.
enum { kSettingChanged = EVENT_TO_AVATARS | 0x10 };

AvatarTuning::AvatarTuning()
{
    fileName = 0;
    avatar = 0;
    if (!lbl_8040511C) {
        gAvatarSurfaceTypes = (SurfaceTypeTable*)NameList__Construct(operator new(sizeof(SurfaceTypeTable)));
        NameList__Load((char*)gAvatarSurfaceTypes, "tables\\AvaType.tbl");
        lbl_80406414 = (SurfaceTable*)AvatarSurfaceTable__ctor(operator new(sizeof(SurfaceTable)));
        AvatarSurfaceTable__SetTypes((char*)lbl_80406414, (int*)gAvatarSurfaceTypes, (int*)gSurfaces);
        lbl_8040513C = lbl_80406418 = (SurfaceRecord*)AvatarSurfaceRecord__ctor(operator new(0x30));
        TableSet__AddRecord((char*)lbl_80406414, (char*)lbl_80406418);
        TableSet__Load(lbl_80406414, "tables\\AvaSurf.tbd");
        fn_8014A70C((char*)lbl_80406418);
    }
    lbl_8040511C++;
}

AvatarTuning::~AvatarTuning()
{
    if (fileName) {
        delete[] fileName;
        fileName = 0;
    }
    if (lbl_8040511C == 1) {
        if (gAvatarSurfaceTypes) NameList__Destroy((char*)gAvatarSurfaceTypes, 3);
        delete lbl_80406414;
        delete lbl_80406418;
    }
    if (--lbl_8040511C < 0) lbl_8040511C = 0;
}

extern "C" {
// Names the variable file, in a directory if one is given, and registers all settings with their default, minimum and maximum.
// The scripts of the avatar can call UpdateCollision after that.
void AvatarTuning__Register(AvatarTuning* self, const char* name, const char* directory, CAvatar* avatar)
{
    char path[128];
    self->UseCollision = 0;
    if (name && *name) {
        self->fileName = new char[strlen(name) + 1];
        strcpy(self->fileName, name);
        if (directory && *directory) {
            strcpy(path, directory);
            strcat(path, "\\");
            strcat(path, self->fileName);
        } else {
            strcpy(path, self->fileName);
        }
        CmdCon__RemoveContext(gConsole, self->fileName);
        CmdCon__SetContextScriptPath(gConsole, self->fileName, path);
        VarToggle__Create(gConsole, self->fileName, "UseCollision", &self->UseCollision, -1, 0);
    }
    AvatarConfig__RegisterFloatSetting(self, &self->minCollision.halfWidth, "MinCollisionHalfWidth", 0.1f, 0.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->minCollision.front, "MinCollisionFront", 0.1f, 0.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->minCollision.back, "MinCollisionBack", -0.1f, -2.0f, 0.0f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->minCollision.top, "MinCollisionTop", 0.75f, 0.5f, 2.5f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->minCollision.bottom, "MinCollisionBottom", 0.25f, -1.5f, 0.5f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->collision.halfWidth, "CollisionHalfWidth", 0.25f, 0.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->collision.front, "CollisionFront", 0.25f, 0.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->collision.back, "CollisionBack", -0.25f, -2.0f, 0.0f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->collision.top, "CollisionTop", 1.0f, 0.5f, 2.5f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->collision.bottom, "CollisionBottom", 0.1f, -1.5f, 0.5f, 1);
    AvatarConfig__RegisterStringSetting(self, self->CollisionSurface, "CollisionSurface", "", sizeof(self->CollisionSurface), 1);
    self->collisionSurfaceId = -1;
    AvatarConfig__RegisterFloatSetting(self, &self->Mass, "Mass", 1000.0f, 0.0f, 5000.0f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->Gravity, "Gravity", 9.81f, 0.0f, 40.0f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->BlendRatio, "BlendRatio", 0.5f, 0.0f, 1.0f, 1);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuJumpCost, "jujuJumpCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuDoubleJumpCost, "jujuDoubleJumpCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuMidAirDashCost, "jujuMidAirDashCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuMoveCostPerSecond, "jujuMoveCostPerSecond", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuReplenishAmountPerSecond, "jujuReplenishAmountPerSecond", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuAnimalGuiseCost, "jujuAnimalGuiseCost", 10.0f, 1.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuChargeThwarkSwingCost, "jujuChargeThwarkSwingCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuThwarkSwingCost, "jujuThwarkSwingCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuChargeThwarkThrowCost, "jujuChargeThwarkThrowCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuKungLaoCost, "jujuKungLaoCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuBolaThrowCost, "jujuBolaThrowCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuRollUppercutCost, "jujuRollUppercutCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuJumpRollCost, "jujuJumpRollCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuLightningCost, "jujuLightningCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->jujuGroundPoundCost, "jujuGroundPoundCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->SpiritJaguarAttackCost, "SpiritJaguarAttackCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->SpiritPiranhaAttackCost, "SpiritPiranhaAttackCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->SpiritDragonAttackCost, "SpiritDragonAttackCost", 2.0f, 0.0f, 1000.0f, 0);
    AvatarConfig__RegisterFloatSetting(self, &self->SpiritEagleAttackCost, "SpiritEagleAttackCost", 2.0f, 0.0f, 1000.0f, 0);
    float blend = 0.0f;
    self->collisionNow.halfWidth = self->collision.halfWidth;
    self->collisionNow.front = self->collision.front;
    self->collisionNow.back = self->collision.back;
    self->collisionNow.top = self->collision.top;
    self->collisionNow.bottom = self->collision.bottom;
    self->collisionBlend = blend;
    self->avatar = avatar;
    if (avatar) {
        self->onSurfacesLoaded.Set(self, (FunctorOf<AvatarTuning>::Method)&AvatarTuningMethods::UpdateCollision);
        AvatarRegisterScriptMethod(avatar, &self->onSurfacesLoaded, "UpdateCollision", 0);
    }
}

// Reads the variable file and starts with the boxes from it.
void AvatarTuning__Load(AvatarTuning* self)
{
    if (self->fileName) {
        CConsole__ExecVarFile(gConsole, self->fileName);
        CmdCon__RemoveContext(gConsole, self->fileName);
    }
    self->minCollisionNow = self->minCollision;
    self->minExtents = &self->minCollision;
    if (self->UseCollision) self->extents = &self->collision;
    else self->extents = &self->collisionNow;
    self->surfaceId = &self->collisionSurfaceId;
}

// The Register functions set the default and, if there is a variable file, add the setting to it.
void AvatarConfig__RegisterFloatSetting(AvatarTuning* self, F32* target, const char* name, float value, float min, float max, int notify)
{
    *target = value;
    if (self->fileName) AddFloat(gConsole, self->fileName, name, target, 0, 0, notify ? kSettingChanged : -1, 0, value, min, max);
}

// The minimum and the maximum are not used.
void AvatarConfig__RegisterIntSetting(AvatarTuning* self, S32* target, const char* name, int value, int min, int max, int notify)
{
    *target = value;
    if (self->fileName) AddInt(gConsole, self->fileName, name, target, 0, 0, notify ? kSettingChanged : -1, 0);
}

void AvatarConfig__RegisterStringSetting(AvatarTuning* self, char* target, const char* name, const char* value, int size, int notify)
{
    strncpy(target, value, size);
    if (self->fileName) AddString(gConsole, self->fileName, name, target, size, 0, notify ? kSettingChanged : -1, 0);
}

// The callers also pass the maximum of z, as a ninth float.
void TunableVec3(AvatarTuning* self, Vec3f* target, const char* name, int notify, float x, float y, float z, float minX, float minY,
    float minZ, float maxX, float maxY)
{
    target->x = x;
    target->y = y;
    target->z = z;
    if (self->fileName)
        AddVector(gConsole, self->fileName, name, target, 0, 0, notify ? kSettingChanged : -1, 0, x, y, z, minX, minY, minZ, maxX, maxY);
}

// After a change of the settings: chooses the box again and looks up the surface of the body.
void AvatarTuning__Changed(AvatarTuning* self)
{
    if (self->UseCollision) self->extents = &self->collision;
    else self->extents = &self->collisionNow;
    self->collisionSurfaceId = SurfaceType__ResolveKineticName((char*)gSurfaces, self->CollisionSurface, self->collisionSurfaceId, sizeof(self->CollisionSurface));
}
}
