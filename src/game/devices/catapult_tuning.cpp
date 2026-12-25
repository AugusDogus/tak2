// The settings of the catapult: default values, the settings file, and the surface types they name.
#define OWNS_800E84FC
#include "game/functions.h"
#include "game/variables.h"
#include "game/vehicle.h"

extern "C" {
void AddRecord(SurfacePairTable* table, SurfaceRecord* record) asm("TableSet__AddRecord");
int SetTypes(WheelSurfaceTable* table, NameTable* rows, NameTable* columns) asm("WheelSurfaceTable__SetTypes");
void AllocateRecords(SurfacePairTable* table) asm("TableSet__NotifyBeginLoad");
int ReadTable(SurfacePairTable* table, const char* path) asm("TableSet__ReadFile");
// Finds the type called `name`. If there is none it returns `type`, or the first kinetic type, and puts the name of that into `name`.
int ResolveSurface(CSurfaceTable* types, char* name, int type, int size) asm("SurfaceType__ResolveKineticName");
int ResolveName(NameTable* types, const char* name, int type, int size) asm("EnumTable__ResolveName");

void OpenSection(CConsole* console, const char* section) asm("CmdCon__RemoveContext");
void SetSectionFile(CConsole* console, const char* section, const char* file) asm("CmdCon__SetContextScriptPath");
void ReadSection(CConsole* console, const char* section) asm("CConsole__ExecVarFile");
int BindString(CConsole* console, const char* section, const char* name, char* value, int size, int, int, int) asm("VarString__Create");
int BindVector(CConsole* console, const char* section, const char* name, Vec3f* value, int, int, int, int) asm("VarVector__Create");

void WheelSurfaceRecord__CopyNames(WheelSurfaceRecord* self);
void WheelParticleRecord__CopyNames(WheelParticleRecord* self);

// Constructor. The first catapult loads the tyre tables.
CatapultTuning* CatapultTuning__ctor(CatapultTuning* self)
{
    if (!lbl_804050D8) {
        lbl_80406430 = (NameTable*)NameList__Construct(operator new(sizeof(SurfaceTypeTable)));
        lbl_80406434 = new WheelSurfaceTable;
        lbl_804050DC = lbl_80406438 = new WheelSurfaceRecord;
        lbl_804050E0 = lbl_8040643C = new WheelParticleRecord;
        NameList__Load((char*)lbl_80406430, "tables\\WhlType.tbl");
        AddRecord(lbl_80406434, lbl_80406438);
        AddRecord(lbl_80406434, lbl_8040643C);
        SetTypes(lbl_80406434, lbl_80406430, gSurfaces);
        AllocateRecords(lbl_80406434);
        ReadTable(lbl_80406434, "tables\\WhlSurf.tbd");
        WheelSurfaceRecord__CopyNames(lbl_80406438);
        WheelParticleRecord__CopyNames(lbl_8040643C);
    }
    lbl_804050D8++;
    return self;
}

// Destructor. The last catapult frees the tyre tables.
void CatapultTuning__dtor(CatapultTuning* self, int flags)
{
    if (lbl_804050D8 == 1) {
        if (lbl_80406430) NameList__Destroy((char*)lbl_80406430, 3);
        delete lbl_80406434;
        delete lbl_80406438;
        delete lbl_8040643C;
    }
    if (--lbl_804050D8 < 0) lbl_804050D8 = 0;
    if (flags & 1) operator delete(self);
}

// Sets the default values.
void CatapultTuning__SetDefaults(CatapultTuning* self)
{
    self->collisionWidth = 2.8f;
    self->collisionFrontLength = 1.8f;
    self->collisionRearLength = 1.8f;
    self->collisionGroundClearance = 0.3f;
    self->collisionHeight = 1.3f;
    self->maxExtension = 1.0f;
    self->bodySurface[0] = 0;
    self->bodySurfaceId = -1;
    self->undercarriageSurfaceId = -1;
    self->undercarriageCOS = 0.5f;
    self->cg.Set(0.0f, 0.8f, 0.0f);
    self->mass = 350.0f;
    self->momentOfInertiaXX = 1200.0f;
    self->momentOfInertiaYY = 740.0f;
    self->momentOfInertiaZZ = 1730.0f;
    self->maxSteerAngle = 0.4f;
    self->maxEngineTorque = 300.0f;
    self->maxJujuEngineTorque = 600.0f;
    self->reverseSpeedThreshold = 0.5f;
    self->reverseInputThreshold = -0.1f;
    self->dragCoeff = 0.0f;
    self->aeroControlDelay = 0.1f;
    self->aeroRollStiffness = 100.0f;
    self->aeroRollDamping = 50.0f;
    self->aeroYawDamping = 50.0f;
    self->aeroPitchDamping = 50.0f;
    self->maxAeroYawTorque = 100.0f;
    self->maxAeroPitchTorque = 100.0f;
    self->axle[0].suspStiffness = 1500.0f;
    self->axle[0].suspDamping = 1200.0f;
    self->axle[0].sliderStiffness = 1500.0f;
    self->axle[0].sliderDamping = 1200.0f;
    self->axle[0].spinSlideClamp = -1.0f;
    self->axle[0].wheelsInertia = 1000.0f;
    self->axle[0].internalDamping = 0.0f;
    self->axle[0].tread[0] = 0;
    self->axle[0].treadId = -1;
    self->axle[0].minStaticBrakeTorque = 10.0f;
    self->axle[0].maxStaticBrakeTorque = 1500.0f;
    self->axle[0].maxDynamicBrakeTorque = 1200.0f;
    self->axle[1].suspStiffness = 1500.0f;
    self->axle[1].suspDamping = 1200.0f;
    self->axle[1].sliderStiffness = 1500.0f;
    self->axle[1].sliderDamping = 1200.0f;
    self->axle[1].spinSlideClamp = -1.0f;
    self->axle[1].wheelsInertia = 1000.0f;
    self->axle[1].internalDamping = 0.0f;
    self->axle[1].tread[0] = 0;
    self->axle[1].treadId = -1;
    self->axle[1].minStaticBrakeTorque = 10.0f;
    self->axle[1].maxStaticBrakeTorque = 1500.0f;
    self->axle[1].maxDynamicBrakeTorque = 1200.0f;
    ZeroVec(self->driverSeat);
    strcpy(self->treadTexture, "");
    self->treadWidth = 0.3f;
    self->shadowRadius = 1.3f;
    self->jujuMoveCost = 2.0f;
    self->jujuFireCost = 1000.0f;
    self->jujuFireMultiplier = 1.25f;
}

// Binds the settings to the console section "catapult" and reads them from the file "<prefix>catapult".
void CatapultTuning__Load(CatapultTuning* self, const char* prefix)
{
    char section[] = "catapult";
    char file[128];
    if (prefix && prefix[0]) {
        strcpy(file, prefix);
        strcat(file, section);
    } else {
        strcpy(file, section);
    }
    OpenSection(gConsole, section);
    SetSectionFile(gConsole, section, file);
    VarToggle__Create(gConsole, section, "Set", &self->set, -1, 0);
#define BIND_FLOAT(name, field) CConsole__BindFloat(1.0f, gConsole, section, name, &self->field, 0, 0, -1, 0)
#define BIND_VECTOR(name, field) BindVector(gConsole, section, name, &self->field, 0, 0, -1, 0)
#define BIND_STRING(name, field) BindString(gConsole, section, name, self->field, sizeof(self->field), 0, -1, 0)
    BIND_FLOAT("CollisionWidth", collisionWidth);
    BIND_FLOAT("CollisionFrontLength", collisionFrontLength);
    BIND_FLOAT("CollisionRearLength", collisionRearLength);
    BIND_FLOAT("CollisionGroundClearance", collisionGroundClearance);
    BIND_FLOAT("CollisionHeight", collisionHeight);
    BIND_FLOAT("MaxExtension", maxExtension);
    BIND_STRING("BodySurface", bodySurface);
    BIND_FLOAT("UndercarriageCOS", undercarriageCOS);
    BIND_VECTOR("CG", cg);
    BIND_FLOAT("Mass", mass);
    BIND_FLOAT("MomentOfInertiaXX", momentOfInertiaXX);
    BIND_FLOAT("MomentOfInertiaYY", momentOfInertiaYY);
    BIND_FLOAT("MomentOfInertiaZZ", momentOfInertiaZZ);
    BIND_FLOAT("MaxSteerAngle", maxSteerAngle);
    BIND_FLOAT("MaxEngineTorque", maxEngineTorque);
    BIND_FLOAT("MaxJujuEngineTorque", maxJujuEngineTorque);
    BIND_FLOAT("ReverseSpeedThreshold", reverseSpeedThreshold);
    BIND_FLOAT("ReverseInputThreshold", reverseInputThreshold);
    BIND_FLOAT("DragCoeff", dragCoeff);
    BIND_FLOAT("AeroControlDelay", aeroControlDelay);
    BIND_FLOAT("AeroRollStiffness", aeroRollStiffness);
    BIND_FLOAT("AeroRollDamping", aeroRollDamping);
    BIND_FLOAT("AeroYawDamping", aeroYawDamping);
    BIND_FLOAT("AeroPitchDamping", aeroPitchDamping);
    BIND_FLOAT("MaxAeroYawTorque", maxAeroYawTorque);
    BIND_FLOAT("MaxAeroPitchTorque", maxAeroPitchTorque);
    BIND_FLOAT("FrontSuspStiffness", axle[0].suspStiffness);
    BIND_FLOAT("FrontSuspDamping", axle[0].suspDamping);
    BIND_FLOAT("FrontSliderStiffness", axle[0].sliderStiffness);
    BIND_FLOAT("FrontSliderDamping", axle[0].sliderDamping);
    BIND_FLOAT("FrontSpinSlideClamp", axle[0].spinSlideClamp);
    BIND_FLOAT("Front Wheels Inertia", axle[0].wheelsInertia);
    BIND_FLOAT("FrontInternalDamping", axle[0].internalDamping);
    BIND_STRING("FrontTread", axle[0].tread);
    BIND_FLOAT("FrontMinStaticBrakeTorque", axle[0].minStaticBrakeTorque);
    BIND_FLOAT("FrontMaxStaticBrakeTorque", axle[0].maxStaticBrakeTorque);
    BIND_FLOAT("FrontMaxDynamicBrakeTorque", axle[0].maxDynamicBrakeTorque);
    BIND_FLOAT("RearSuspStiffness", axle[1].suspStiffness);
    BIND_FLOAT("RearSuspDamping", axle[1].suspDamping);
    BIND_FLOAT("RearSliderStiffness", axle[1].sliderStiffness);
    BIND_FLOAT("RearSliderDamping", axle[1].sliderDamping);
    BIND_FLOAT("RearSpinSlideClamp", axle[1].spinSlideClamp);
    BIND_FLOAT("Rear Wheels Inertia", axle[1].wheelsInertia);
    BIND_FLOAT("RearInternalDamping", axle[1].internalDamping);
    BIND_STRING("RearTread", axle[1].tread);
    BIND_FLOAT("RearMinStaticBrakeTorque", axle[1].minStaticBrakeTorque);
    BIND_FLOAT("RearMaxStaticBrakeTorque", axle[1].maxStaticBrakeTorque);
    BIND_FLOAT("RearMaxDynamicBrakeTorque", axle[1].maxDynamicBrakeTorque);
    BIND_VECTOR("DriverSeat", driverSeat);
    BIND_STRING("TreadTexture", treadTexture);
    BIND_FLOAT("TreadWidth", treadWidth);
    BIND_FLOAT("ShadowRadius", shadowRadius);
    BIND_FLOAT("JujuMoveCost", jujuMoveCost);
    BIND_FLOAT("JujuFireCost", jujuFireCost);
    BIND_FLOAT("JujuFireMultiplier", jujuFireMultiplier);
#undef BIND_FLOAT
#undef BIND_VECTOR
#undef BIND_STRING
    ReadSection(gConsole, section);
}

// Called after the settings are read.
void fn_800E930C(CatapultTuning* self) {}

// Looks up the surface type of the body.
int CatapultTuning__ResolveBodySurface(CatapultTuning* self)
{
    int type = ResolveSurface(gSurfaces, self->bodySurface, self->bodySurfaceId, sizeof(self->bodySurface));
    self->bodySurfaceId = type;
    return type;
}

// Looks up the surface type of the undercarriage, which always has the name "Undercarriage".
int CatapultTuning__ResolveUndercarriageSurface(CatapultTuning* self)
{
    char name[20] = "Undercarriage";
    return self->undercarriageSurfaceId = ResolveSurface(gSurfaces, name, self->undercarriageSurfaceId, sizeof(name));
}

// Looks up the tread of an axle in the tyre table.
int CatapultTuning__ResolveTread(CatapultTuning* self, int axle)
{
    int tread = ResolveName(lbl_80406430, self->axle[axle].Tread(), self->axle[axle].treadId, sizeof(self->axle[axle].tread));
    self->axle[axle].treadId = tread;
    return tread;
}
}
