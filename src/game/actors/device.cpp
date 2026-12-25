// CDevice: the shrines, totems and other fixed devices that the player uses.
#define OWNS_80086B0C
#include "game/functions.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/script.h"
#include "game/world.h"

// Values of an entry "warp" of the persistent data.
enum {
    kWarpKnown = 0,
    kWarpUsed = 4               // the player used the shrine
};
enum { kWarpMatch = MATCH_NAME | MATCH_KEY | MATCH_LEVEL };

enum { kDeviceHovers = 4 };     // DeviceType::flags

extern "C" {
extern char gAttrReader[];              // reader of the level settings
extern S32 lbl_803D6A94[];              // number of the frame that is drawn, compare InstanceInfo::drawnFrame
extern S32 lbl_80405F88;                // random seed

void fn_80086FA8(CDevice* self, CAvatar* user);
int fn_80087078(CDevice* self);
void fn_800872A0(CDevice* self);
int fn_80087388(CDevice* self);
}

CDevice::CDevice() : CFloater(*kClass_Device)
{
    deviceType = 0;
    emitter = 0;
}

CDevice::~CDevice() {}

// Reads the settings of the section device_info. The kind of the device follows from its name.
int CDevice::Simple_v45()
{
    int i = 0;
    kind = DEVICE_NONE;
    deviceType = 0;
    used = 0;
    if (!CFloater::Simple_v45()) return 0;
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, "device_info");
    const char* deviceName = name;
    if (deviceName) {
        int n = 0;
        while (strlen(lbl_803A0198[n].name) && strcasecmp(deviceName, lbl_803A0198[n].name)) n++;
        if (strlen(lbl_803A0198[n].name)) kind = lbl_803A0198[n].kind;
    }
    for (; lbl_803A01D8[i].kind; i++)
        if (lbl_803A01D8[i].kind == kind) {
            deviceType = &lbl_803A01D8[i];
            break;
        }
    if (!deviceType) deviceType = &lbl_803A01D8[i];
    id = 0;
    unsigned number = Attr_ReadInt(gAttrReader, "device_ID", "ID");
    if (number <= 31) id = 1 << number;
    extraInfo = 0;
    strcpy(linkedInstance, "");
    switch (kind) {
    case DEVICE_ANIMAL_TOTEM: {
        S32 totemIds[4] = { 9, 10, 11, 12 };
        id = totemIds[number];
        extraInfo = Attr_ReadInt(gAttrReader, "device_extraInfo", "extraInfo");
        enemiesLeft = 0;
        int level = gWorld->setup->level;
        int waits = 0;
        if (level == LEVEL_ST2RAA || level == LEVEL_ST2RAB) waits = 1;
        needsSaveValue = waits;
        if (waits) {
            strcpy(saveValueName, CWorld_GetLevelDir(gWorld));
            strcat(saveValueName, "TotemsActivated");
        }
        category |= kLayer00000004;
        fn_80205134((char*)this, 0.0f, 0.0f, 0.0f);
        break;
    }
    case DEVICE_TELESCOPE: {
        char* linked = Attr_ReadString(gAttrReader, "device_linked_instance", "linked_instance");
        if (linked) {
            strncpy(linkedInstance, linked, sizeof(linkedInstance));
            linkedInstance[sizeof(linkedInstance) - 1] = 0;
        }
        break;
    }
    }
    if (deviceType->flags & kDeviceHovers) {
        hoverTime = 0.0f;
        home = CActor::pos;
        spinTimeLeft = 0.0f;
        spinSpeed = 0.0f;
    }
    return 1;
}

// A warp shrine that is not hidden gets an entry in the persistent data.
void CDevice::Simple_v46()
{
    switch (kind) {
    case DEVICE_WARP_SHRINE: {
        bool hidden = ts_GetVarInt(ts, TS_THREAD_AI, "bHidden");
        if (!hidden) {
            if (!fn_80055060(&gGame->persistentData, "warp", ts->info->name, gWorld->setup->level, 0, kWarpMatch))
                PersistentData__SetValue(&gGame->persistentData, "warp", ts->info->name, gWorld->setup->level, kWarpKnown);
        }
        break;
    }
    case DEVICE_SHRINE:
        category |= kLayer00000004.Plus(kLayer02000000);
        break;
    }
}

extern "C" {
// The player uses the device.
void fn_80086FA8(CDevice* self, CAvatar*)
{
    switch (self->kind) {
    case DEVICE_ANIMAL_TOTEM:
        fn_800872A0(self);
        self->used = 1;
        break;
    case DEVICE_SHRINE:
        self->used = 1;
        break;
    case DEVICE_WARP_SHRINE:
        PersistentData__SetValue(&gGame->persistentData, "warp", self->ts->info->name, gWorld->setup->level, kWarpUsed);
        fn_8005EA18(gWorld->hud, (char*)self);
        break;
    case DEVICE_CHOOSE_ANIMAL:
        fn_80055000(&gGame->persistentData, "takanimal", self->id);
        fn_80252418(self);
        break;
    case DEVICE_HEALTH_SHRINE:
    case DEVICE_TELESCOPE:
        break;
    }
}

// Whether the device is active: a shrine after its use, a totem when its enemies are gone and its saved value is set (it
// is used at once then), any other device always.
int fn_80087078(CDevice* self)
{
    int active = 1;
    int kind = self->kind;
    switch (kind) {
    case DEVICE_ANIMAL_TOTEM:
        active = 0;
        if (self->enemiesLeft == 0 &&
            (self->needsSaveValue == 0 || CPersistentData_GetInt((char*)&gGame->persistentData, self->saveValueName)))
            active = 1;
        if (active && !self->used) fn_80086FA8(self, 0);
        break;
    case DEVICE_SHRINE:
        active = self->used;
        break;
    }
    return active;
}
}

// A hovering device moves up and down and turns to the left or right for 1 to 3 seconds at a time. A totem counts its
// enemies and gets less transparent the fewer are left.
void CDevice::Actor_v14()
{
    CSimple::Actor_v14();
    if (deviceType->flags & kDeviceHovers) {
        float dt = gTime.dt;
        float time = hoverTime + dt;
        hoverTime = time;
        spinTimeLeft = spinTimeLeft - dt;
        if (ts->info->drawnFrame == lbl_803D6A94[0]) {
            float slow = sinf(time + time);
            float three = 3.0f;         // for the time, the longest turn and the speed: one register in the original
            float fast = sinf(hoverTime * three);
            fn_801E2320((char*)this, (slow + fast) * 0.15f + home.y);
            if (!(spinTimeLeft > 0.0f)) {
                spinTimeLeft = RandRange(&lbl_80405F88, 1.0f, three);
                if (Rand__RangeInt(&lbl_80405F88, 0, 10) <= 4) spinSpeed = three;
                else spinSpeed = -3.0f;
            }
            fn_802066D8(this, spinSpeed);
        }
    }
    if (kind == DEVICE_ANIMAL_TOTEM && extraInfo) {
        int left = fn_800B653C(extraInfo);
        enemiesLeft = left;
        ts->alpha = 1.0f / ((float)left + 1.0f);
    }
}

extern "C" {
// Starts the particles that show the animal of a totem.
void fn_800872A0(CDevice* self)
{
    if (self->emitter == 0) {
        int animal;
        switch (self->id) {
        case 9: animal = 0; break;
        case 10: animal = 1; break;
        case 11: animal = 2; break;
        case 12: animal = 3; break;
        }
        const char* effects[4] = { "TotemIndicatorBear", "TotemIndicatorSquirrel", "TotemIndicatorFrog", "TotemIndicatorBoar" };
        self->emitter = (U32)ParticleEmitter_Create(effects[animal], &self->CActor::pos, 0, 0, 0, 0, 1, 0, -1);
    }
}
}

const char* CDevice::GetTypeName() { return "Device"; }

extern "C" {
// Size of the part of the save record that belongs to CDevice.
int fn_80087388(CDevice*) { return 16; }
}

int CDevice::Actor_v22() { return fn_80087388(this) + CFloater::Actor_v22(); }

int CDevice::Actor_v23(void* record, int save)
{
    if (save) *(S32*)record = used;
    else used = *(S32*)record;
    CFloater::Actor_v23((char*)record + fn_80087388(this), save);
    return CDevice::Actor_v22();
}
